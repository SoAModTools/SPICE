#include "MldContracts.h"

#include <algorithm>
#include <limits>
#include <set>
#include <stdexcept>

namespace spice::mld {
namespace detail { std::vector<MldContractProfile> builtInContractProfiles(); }
namespace {
using Fields = std::vector<MldContractField>;

bool add(std::uint64_t a, std::uint64_t b, std::uint64_t& out) {
    if (b > std::numeric_limits<std::uint64_t>::max() - a) return false;
    out = a + b; return true;
}
bool multiply(std::uint64_t a, std::uint64_t b, std::uint64_t& out) {
    if (a && b > std::numeric_limits<std::uint64_t>::max() / a) return false;
    out = a * b; return true;
}
bool endOf(const MldContractField& f, std::uint64_t& end) {
    std::uint64_t bytes{};
    return multiply(mldContractStorageWidth(f.storage), f.count, bytes) && add(f.offset, bytes, end);
}
const MldContractField* field(const Fields& fields, std::string_view id) {
    const auto i = std::find_if(fields.begin(), fields.end(), [&](const auto& f) { return f.id == id; });
    return i == fields.end() ? nullptr : &*i;
}
bool sameValue(const MldContractValue& a, const MldContractValue& b) {
    return a.kind == b.kind && a.constant == b.constant && a.reference == b.reference &&
        a.multiplier == b.multiplier && a.addend == b.addend;
}
std::optional<std::int64_t> constantValue(const MldContractValue& v) {
    if (v.kind != MldContractValueKind::Constant) return {};
    constexpr auto min = std::numeric_limits<std::int64_t>::min();
    constexpr auto max = std::numeric_limits<std::int64_t>::max();
    const auto a = v.constant, b = v.multiplier;
    if ((a > 0 && ((b > 0 && a > max / b) || (b < 0 && b < min / a))) ||
        (a < 0 && ((b > 0 && a < min / b) || (b < 0 && a < max / b)))) return {};
    const auto product = a * b;
    if ((v.addend > 0 && product > max - v.addend) || (v.addend < 0 && product < min - v.addend)) return {};
    return product + v.addend;
}
}

MldContractValue MldContractValue::literal(std::int64_t value) {
    MldContractValue v; v.kind = MldContractValueKind::Constant; v.constant = value; return v;
}
MldContractValue MldContractValue::field(std::string name) {
    MldContractValue v; v.kind = MldContractValueKind::Field; v.reference = std::move(name); return v;
}
MldContractValue MldContractValue::context(std::string name) {
    MldContractValue v; v.kind = MldContractValueKind::Context; v.reference = std::move(name); return v;
}
MldContractCondition MldContractCondition::path(std::string id, std::string description) {
    MldContractCondition c; c.kind = MldContractConditionKind::Fact;
    c.fact = std::move(id); c.description = std::move(description); return c;
}
MldContractCondition MldContractCondition::unknown(std::string description) {
    MldContractCondition c; c.kind = MldContractConditionKind::Unresolved;
    c.description = std::move(description); return c;
}

std::uint64_t mldContractStorageWidth(MldContractStorage storage) noexcept {
    switch (storage) {
    case MldContractStorage::U8: case MldContractStorage::I8: case MldContractStorage::Bytes: return 1;
    case MldContractStorage::Raw16: case MldContractStorage::I16: return 2;
    case MldContractStorage::Raw32: case MldContractStorage::U32: case MldContractStorage::I32:
    case MldContractStorage::F32: case MldContractStorage::Pointer32: return 4;
    }
    return 0;
}

std::vector<MldContractDiagnostic> MldContractRegistry::validate(std::span<const MldContractProfile> profiles) {
    std::vector<MldContractDiagnostic> diagnostics;
    std::string profileId, contractName, layoutId;
    auto invalid = [&](std::string code, std::string message) {
        MldContractDiagnostic d; d.code = std::move(code); d.message = std::move(message);
        d.severity = MldDiagnosticSeverity::Error; d.profileId = profileId;
        d.contractName = contractName; d.block = layoutId; diagnostics.push_back(std::move(d));
    };
    std::set<std::string> profileIds;
    for (const auto& p : profiles) {
        profileId = p.id; contractName.clear(); layoutId.clear();
        if (p.id.empty() || !profileIds.insert(p.id).second) invalid("schema.identity", "Empty or duplicate profile ID.");
        std::set<std::string> evidence;
        for (const auto& e : p.evidence) {
            if (e.id.empty() || !evidence.insert(e.id).second) invalid("schema.evidence", "Empty or duplicate evidence ID.");
            if (e.sourceFingerprint.size() != 64 || e.sourceFingerprint.find_first_not_of("0123456789abcdefABCDEF") != std::string::npos)
                invalid("schema.fingerprint", "Evidence requires a SHA-256 snapshot fingerprint.");
        }
        auto checkEvidence = [&](const auto& references) {
            for (const auto& reference : references) if (!evidence.contains(reference))
                invalid("schema.evidence", "Unknown evidence reference: " + reference);
        };
        auto checkValue = [&](const MldContractValue& v, const Fields& fields) {
            if (v.kind == MldContractValueKind::Field) {
                const auto* f = field(fields, v.reference);
                if (!f || f->count != 1 || f->storage == MldContractStorage::F32 || f->storage == MldContractStorage::Bytes)
                    invalid("schema.reference", "Value reference must name an integer scalar: " + v.reference);
            }
            if (v.kind == MldContractValueKind::Context && v.reference.empty())
                invalid("schema.reference", "Empty context reference.");
            if (v.kind == MldContractValueKind::Constant) {
                if (!constantValue(v)) invalid("schema.arithmetic", "Constant arithmetic overflows.");
            }
        };
        auto checkCondition = [&](auto&& self, const MldContractCondition& c, const Fields& fields) -> void {
            if (c.kind == MldContractConditionKind::Fact && c.fact.empty()) invalid("schema.condition", "Empty path fact.");
            if (c.kind == MldContractConditionKind::Compare) { checkValue(c.left, fields); checkValue(c.right, fields); }
            if ((c.kind == MldContractConditionKind::Not && c.children.size() != 1) ||
                ((c.kind == MldContractConditionKind::All || c.kind == MldContractConditionKind::Any) && c.children.empty()))
                invalid("schema.condition", "Invalid boolean condition arity.");
            if (c.kind != MldContractConditionKind::All && c.kind != MldContractConditionKind::Any &&
                c.kind != MldContractConditionKind::Not && !c.children.empty())
                invalid("schema.condition", "Leaf conditions cannot contain ignored child conditions.");
            for (const auto& child : c.children) self(self, child, fields);
        };
        auto checkFields = [&](const Fields& fields, std::optional<std::uint64_t> bound, bool complete, const Fields& outer) {
            std::set<std::string> ids;
            Fields scope = outer; scope.insert(scope.end(), fields.begin(), fields.end());
            for (std::size_t i = 0; i < fields.size(); ++i) {
                const auto& f = fields[i];
                if (f.id.empty() || !ids.insert(f.id).second) invalid("schema.identity", "Empty or duplicate field ID.");
                checkEvidence(f.evidence); checkCondition(checkCondition, f.condition, scope);
                std::uint64_t end{};
                if (!f.count || !mldContractStorageWidth(f.storage) || !endOf(f, end) || (bound && end > *bound))
                    invalid("schema.bounds", "Field exceeds its owning extent: " + f.id);
                if (complete && (f.basis == MldContractBasis::Unresolved || f.basis == MldContractBasis::CopyLayoutUnresolved ||
                    f.condition.kind != MldContractConditionKind::Always))
                    invalid("schema.completeness", "Complete layout contains unresolved or conditional storage.");
                if (!f.aliasOf.empty()) {
                    const auto* alias = field(fields, f.aliasOf);
                    if (!alias || alias == &f || !alias->aliasOf.empty() || alias->offset != f.offset || alias->count != f.count ||
                        mldContractStorageWidth(alias->storage) != mldContractStorageWidth(f.storage) ||
                        (alias->storage == MldContractStorage::Bytes) != (f.storage == MldContractStorage::Bytes))
                        invalid("schema.alias", "Alias must describe exactly the same physical scalar elements.");
                }
                for (std::size_t j = 0; j < i; ++j) {
                    std::uint64_t previousEnd{}; if (!endOf(fields[j], previousEnd)) continue;
                    if (f.offset < previousEnd && fields[j].offset < end && f.aliasOf != fields[j].id &&
                        fields[j].aliasOf != f.id && (f.aliasOf.empty() || f.aliasOf != fields[j].aliasOf))
                        invalid("schema.overlap", "Overlapping fields require an explicit physical alias.");
                }
            }
        };
        auto checkLayouts = [&](const std::vector<MldContractLayout>& layouts) {
            std::set<std::string> layoutIds;
            for (const auto& l : layouts) {
                layoutId = l.id;
                if (l.id.empty() || !layoutIds.insert(l.id).second) invalid("schema.identity", "Empty or duplicate layout ID.");
                const auto fixed = l.extent.kind == MldContractExtentKind::Fixed;
                const auto fieldBound = fixed ? std::optional(l.extent.bytes) :
                    l.extent.kind == MldContractExtentKind::Affine ? std::optional(l.extent.baseBytes) : std::nullopt;
                checkFields(l.fields, fieldBound, l.storageComplete, {});
                if (l.extent.kind == MldContractExtentKind::Affine) {
                    checkValue(l.extent.count, l.fields);
                    if (!l.extent.strideBytes || l.extent.count.kind == MldContractValueKind::Unresolved)
                        invalid("schema.extent", "Affine extent requires a stride and resolvable expression.");
                    if (const auto n = constantValue(l.extent.count)) {
                        std::uint64_t bytes{}, end{};
                        if (*n < 0 || !multiply(static_cast<std::uint64_t>(*n), l.extent.strideBytes, bytes) || !add(l.extent.baseBytes, bytes, end))
                            invalid("schema.extent", "Constant affine extent is negative or overflows.");
                    }
                }
                std::set<std::string> repeatIds;
                std::vector<std::pair<std::uint64_t, std::uint64_t>> repeatRanges;
                for (const auto& r : l.repeats) {
                    if (r.id.empty() || !repeatIds.insert(r.id).second) invalid("schema.identity", "Empty or duplicate repeat ID.");
                    checkValue(r.count, l.fields);
                    if (!r.strideBytes) invalid("schema.extent", "Repeated storage requires a nonzero stride.");
                    checkFields(r.fields, r.strideBytes, l.storageComplete, l.fields);
                    const auto n = constantValue(r.count);
                    auto repeatEnd = std::numeric_limits<std::uint64_t>::max();
                    if (n) {
                        std::uint64_t bytes{};
                        if (*n < 0 || !multiply(r.strideBytes, static_cast<std::uint64_t>(*n), bytes) || !add(r.offset, bytes, repeatEnd))
                            invalid("schema.extent", "Constant repeated extent is negative or overflows.");
                    }
                    for (const auto& f : l.fields) {
                        std::uint64_t end{};
                        if (repeatEnd > r.offset && endOf(f, end) && r.offset < end && f.offset < repeatEnd)
                            invalid("schema.overlap", "Repeat overlaps fixed fields.");
                    }
                    for (const auto& other : repeatRanges) if (repeatEnd > r.offset && other.second > other.first && r.offset < other.second && other.first < repeatEnd)
                        invalid("schema.overlap", "Repeated regions cannot be proven disjoint.");
                    repeatRanges.emplace_back(r.offset, repeatEnd);
                    if (fixed) {
                        if (!n || *n < 0)
                            invalid("schema.extent", "A fixed owning extent requires a constant repeat count.");
                        else if (repeatEnd > l.extent.bytes) invalid("schema.bounds", "Repeated storage exceeds fixed owning extent.");
                    }
                    if (l.extent.kind == MldContractExtentKind::Affine &&
                        (r.offset != l.extent.baseBytes || r.strideBytes != l.extent.strideBytes || !sameValue(r.count, l.extent.count)))
                        invalid("schema.extent", "Repeat must agree with the owning affine extent.");
                }
                if (l.storageComplete) {
                    if (l.extent.kind != MldContractExtentKind::Fixed && l.extent.kind != MldContractExtentKind::Affine)
                        invalid("schema.completeness", "Complete storage needs a fixed or affine owning extent.");
                    auto covered = [&](const Fields& fields, std::uint64_t size) {
                        std::vector<std::pair<std::uint64_t, std::uint64_t>> ranges;
                        for (const auto& f : fields) { std::uint64_t e{}; if (endOf(f, e)) ranges.emplace_back(f.offset, e); }
                        std::sort(ranges.begin(), ranges.end()); std::uint64_t end{};
                        for (const auto& range : ranges) { if (range.first > end) return false; end = std::max(end, range.second); }
                        return end == size;
                    };
                    if (l.repeats.empty()) {
                        if (!fixed || !covered(l.fields, l.extent.bytes)) invalid("schema.completeness", "Complete layout has uncovered storage.");
                    } else if (l.repeats.size() == 1 && !fixed) {
                        const auto& r = l.repeats.front();
                        if (!covered(l.fields, r.offset) || !covered(r.fields, r.strideBytes) || r.count.kind == MldContractValueKind::Unresolved)
                            invalid("schema.completeness", "Complete repeated layout has uncovered storage.");
                    } else {
                        // For fixed independent regions, coverage follows from their
                        // proven disjoint spans plus every complete repeated element.
                        auto coverage = l.fields;
                        for (const auto& r : l.repeats) {
                            const auto n = constantValue(r.count); std::uint64_t bytes{};
                            if (!n || *n < 0 || !multiply(static_cast<std::uint64_t>(*n), r.strideBytes, bytes) || !covered(r.fields, r.strideBytes)) {
                                invalid("schema.completeness", "Independent repeat coverage is unresolved."); continue;
                            }
                            MldContractField span; span.offset = r.offset; span.storage = MldContractStorage::Bytes; span.count = bytes;
                            coverage.push_back(span);
                        }
                        if (!fixed || !covered(coverage, l.extent.bytes)) invalid("schema.completeness", "Independent regions do not cover the owning extent.");
                    }
                }
            }
            layoutId.clear();
        };
        auto checkRules = [&](const auto& rules) {
            std::set<std::string> ids;
            for (const auto& r : rules) {
                if (r.id.empty() || !ids.insert(r.id).second) invalid("schema.identity", "Empty or duplicate rule ID.");
                checkEvidence(r.evidence); checkCondition(checkCondition, r.condition, {});
                checkValue(r.left, {}); checkValue(r.right, {});
                if ((r.check == MldContractCheck::Presence || r.check == MldContractCheck::MinimumCount) &&
                    r.list != "parameters" && r.list != "parameterList2" && r.list != "groundLinks" &&
                    r.list != "objectSlots" && r.list != "groundSlots" && r.list != "motionSlots" && r.list != "entryTextures")
                    invalid("schema.list", "Unknown resource/list namespace: " + r.list);
                if (r.basis == MldContractBasis::CorpusObserved && r.check != MldContractCheck::Description)
                    invalid("schema.observation", "Corpus observations cannot become executable requirements.");
                if ((r.basis == MldContractBasis::Unresolved || r.basis == MldContractBasis::CopyLayoutUnresolved) && r.check != MldContractCheck::Description)
                    invalid("schema.check", "Unresolved evidence cannot become an executable requirement.");
                if (r.check == MldContractCheck::Binding && !r.objectSlot && r.primaryMotionSlots.empty() && r.secondaryMotionSlots.empty())
                    invalid("schema.check", "An executable binding needs a resource selector.");
                if (!r.primarySelectionContext.empty() && (r.check != MldContractCheck::Binding || r.primaryMotionSlots.empty()))
                    invalid("schema.check", "A primary selection context needs candidate motion slots.");
            }
        };
        checkLayouts(p.commonLayouts); checkRules(p.commonRules);
        std::set<std::string> names;
        for (const auto& c : p.contracts) {
            contractName = c.name;
            if (c.name.empty() || !names.insert(c.name).second) invalid("schema.identity", "Empty or duplicate exact contract name.");
            if (c.storageComplete) invalid("schema.completeness", "Whole-handler storage completeness is not supported in this schema edition.");
            if (c.normalization == MldContractNormalization::EvidenceOnly && (!c.layouts.empty() || !c.rules.empty()))
                invalid("schema.normalization", "Evidence-only contracts cannot contain promoted definitions.");
            checkLayouts(c.layouts); checkRules(c.rules);
        }
    }
    return diagnostics;
}

MldContractRegistry::MldContractRegistry(std::vector<MldContractProfile> profiles) : profiles_(std::move(profiles)) {
    const auto diagnostics = validate(profiles_);
    if (!diagnostics.empty()) throw std::invalid_argument(diagnostics.front().code + ": " + diagnostics.front().message);
}
const MldContractRegistry& MldContractRegistry::builtIn() {
    static const MldContractRegistry registry(detail::builtInContractProfiles()); return registry;
}
const MldContractProfile* MldContractRegistry::profile(std::string_view id) const noexcept {
    const auto i = std::find_if(profiles_.begin(), profiles_.end(), [&](const auto& p) { return p.id == id; });
    return i == profiles_.end() ? nullptr : &*i;
}
const MldEntryContract* MldContractRegistry::find(std::string_view profileId, std::string_view exactName) const noexcept {
    const auto* p = profile(profileId); if (!p) return nullptr;
    const auto i = std::find_if(p->contracts.begin(), p->contracts.end(), [&](const auto& c) { return c.name == exactName; });
    return i == p->contracts.end() ? nullptr : &*i;
}
const MldContractLayout* MldContractRegistry::layout(std::string_view profileId, std::string_view contractName, std::string_view layoutId) const noexcept {
    const auto* p = profile(profileId); if (!p) return nullptr;
    const auto* c = contractName.empty() ? nullptr : find(profileId, contractName);
    if (!contractName.empty() && !c) return nullptr;
    const auto& layouts = c ? c->layouts : p->commonLayouts;
    const auto i = std::find_if(layouts.begin(), layouts.end(), [&](const auto& l) { return l.id == layoutId; });
    return i == layouts.end() ? nullptr : &*i;
}
} // namespace spice::mld
