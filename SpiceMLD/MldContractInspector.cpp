#include "MldContractInspector.h"

#include <algorithm>
#include <bit>
#include <limits>

namespace spice::mld {
namespace {
using Outcome = MldContractOutcome;
using Values = std::map<std::string, std::int64_t>;
using Endian = spice::root::Endian;

bool add(std::uint64_t a, std::uint64_t b, std::uint64_t& out) {
    if (b > std::numeric_limits<std::uint64_t>::max() - a) return false;
    out = a + b; return true;
}
bool mul(std::uint64_t a, std::uint64_t b, std::uint64_t& out) {
    if (a && b > std::numeric_limits<std::uint64_t>::max() / a) return false;
    out = a * b; return true;
}
bool fits(std::span<const std::uint8_t> bytes, std::uint64_t offset, std::uint64_t size) {
    return offset <= bytes.size() && size <= bytes.size() - offset;
}
std::uint32_t read(std::span<const std::uint8_t> bytes, std::uint64_t offset, std::uint64_t width, Endian endian) {
    std::uint32_t v{};
    for (std::uint64_t i = 0; i < width; ++i) {
        const auto shift = 8U * static_cast<unsigned>(endian == Endian::Big ? width - i - 1 : i);
        v |= static_cast<std::uint32_t>(bytes[static_cast<std::size_t>(offset + i)]) << shift;
    }
    return v;
}
std::optional<std::int64_t> integer(const MldContractField& f, std::span<const std::uint8_t> bytes, Endian endian) {
    const auto width = mldContractStorageWidth(f.storage);
    if (f.count != 1 || f.storage == MldContractStorage::Bytes || f.storage == MldContractStorage::F32 || !fits(bytes, f.offset, width)) return {};
    const auto v = read(bytes, f.offset, width, endian);
    if (f.storage == MldContractStorage::I8) return std::bit_cast<std::int8_t>(static_cast<std::uint8_t>(v));
    if (f.storage == MldContractStorage::I16) return std::bit_cast<std::int16_t>(static_cast<std::uint16_t>(v));
    if (f.storage == MldContractStorage::I32) return std::bit_cast<std::int32_t>(v);
    return v;
}
std::optional<std::int64_t> value(const MldContractValue& expression, const Values& fields, const Values& context) {
    std::int64_t n{};
    switch (expression.kind) {
    case MldContractValueKind::Constant: n = expression.constant; break;
    case MldContractValueKind::Field: {
        const auto i = fields.find(expression.reference); if (i == fields.end()) return {}; n = i->second; break;
    }
    case MldContractValueKind::Context: {
        const auto i = context.find(expression.reference); if (i == context.end()) return {}; n = i->second; break;
    }
    case MldContractValueKind::Unresolved: return {};
    }
    constexpr auto min = std::numeric_limits<std::int64_t>::min();
    constexpr auto max = std::numeric_limits<std::int64_t>::max();
    const auto b = expression.multiplier;
    if ((n > 0 && ((b > 0 && n > max / b) || (b < 0 && b < min / n))) ||
        (n < 0 && ((b > 0 && n < min / b) || (b < 0 && n < max / b)))) return {};
    n *= b;
    if ((expression.addend > 0 && n > max - expression.addend) || (expression.addend < 0 && n < min - expression.addend)) return {};
    return n + expression.addend;
}
std::optional<bool> condition(const MldContractCondition& c, const Values& fields, const MldContractInspectionContext& context) {
    switch (c.kind) {
    case MldContractConditionKind::Always: return true;
    case MldContractConditionKind::Unresolved: return {};
    case MldContractConditionKind::Fact: {
        const auto i = context.paths.find(c.fact); if (i == context.paths.end()) return {}; return i->second;
    }
    case MldContractConditionKind::Compare: {
        const auto a = value(c.left, fields, context.values), b = value(c.right, fields, context.values);
        if (!a || !b) return {};
        switch (c.comparison) {
        case MldContractComparison::Equal: return *a == *b;
        case MldContractComparison::NotEqual: return *a != *b;
        case MldContractComparison::Less: return *a < *b;
        case MldContractComparison::LessEqual: return *a <= *b;
        case MldContractComparison::Greater: return *a > *b;
        case MldContractComparison::GreaterEqual: return *a >= *b;
        }
        return {};
    }
    case MldContractConditionKind::Not: {
        if (c.children.size() != 1) return {};
        const auto v = condition(c.children.front(), fields, context); if (v) return !*v; return {};
    }
    case MldContractConditionKind::All: case MldContractConditionKind::Any: {
        const bool all = c.kind == MldContractConditionKind::All;
        bool unknown = c.children.empty();
        for (const auto& child : c.children) {
            const auto v = condition(child, fields, context);
            if (!v) unknown = true;
            else if (*v != all) return !all;
        }
        return unknown ? std::nullopt : std::optional(all);
    }
    }
    return {};
}

Values applicableIntegers(const std::vector<MldContractField>& fields, std::span<const std::uint8_t> bytes,
    const MldContractInspectionContext& context, Values outer = {}) {
    auto candidates = outer;
    for (const auto& f : fields) if (const auto v = integer(f, bytes, *context.storageEndian)) candidates[f.id] = *v;
    for (const auto& f : fields) {
        outer.erase(f.id); // A local unresolved field must not inherit a same-named outer value.
        const auto applies = condition(f.condition, candidates, context);
        if (!applies || !*applies || f.basis == MldContractBasis::Unresolved || f.basis == MldContractBasis::CopyLayoutUnresolved) continue;
        if (const auto v = integer(f, bytes, *context.storageEndian)) outer[f.id] = *v;
    }
    return outer;
}
void diagnostic(MldContractInspectionResult& out, std::string code, std::string message,
    std::string block = {}, std::optional<MldContractRange> range = {}, std::string rule = {},
    MldDiagnosticSeverity severity = MldDiagnosticSeverity::Info, std::optional<std::uint64_t> slot = {}) {
    out.diagnostics.push_back({ std::move(code), severity, std::move(message), out.profileId,
        out.contractName, std::move(rule), std::move(block), out.entryId, range, slot });
}

// Coverage is derived from established, applicable physical fields, never zero fill.
void unresolvedRanges(MldContractInspectionResult& out, const std::string& block, std::uint64_t bytes) {
    std::vector<MldContractRange> known;
    for (const auto& f : out.fields) if (f.block == block && f.storageUnderstood && f.applicability == Outcome::Satisfied)
        known.push_back(f.range);
    std::sort(known.begin(), known.end(), [](const auto& a, const auto& b) { return a.offset < b.offset; });
    std::uint64_t cursor{};
    for (const auto& r : known) {
        if (r.offset > cursor) out.unresolvedRanges.push_back({ block, { cursor, r.offset - cursor } });
        cursor = std::max(cursor, r.offset + r.size);
    }
    if (cursor < bytes) out.unresolvedRanges.push_back({ block, { cursor, bytes - cursor } });
}

void inspectFields(MldContractInspectionResult& out, const MldContractLayout& layout,
    const std::vector<MldContractField>& fields, std::span<const std::uint8_t> bytes,
    const MldContractInspectionContext& context, Values scope, const std::string& block,
    std::uint64_t blockOffset, std::string prefix = {}) {
    for (const auto& f : fields) if (const auto v = integer(f, bytes, *context.storageEndian)) scope[f.id] = *v;
    for (const auto& f : fields) {
        const auto applies = condition(f.condition, scope, context);
        if (applies && !*applies) continue;
        std::uint64_t size{};
        if (!mul(f.count, mldContractStorageWidth(f.storage), size) || !fits(bytes, f.offset, size)) {
            diagnostic(out, applies ? "field.bounds" : "field.unresolved", "Field storage is unavailable: " + f.id,
                block, {}, {}, applies ? MldDiagnosticSeverity::Warning : MldDiagnosticSeverity::Info);
            continue;
        }
        MldLocatedContractField located;
        located.block = block; located.layoutId = layout.id; located.fieldId = prefix + f.id;
        located.range = { blockOffset + f.offset, size }; located.storage = f.storage;
        located.applicability = applies ? Outcome::Satisfied : Outcome::Unresolved;
        located.storageUnderstood = f.basis != MldContractBasis::CopyLayoutUnresolved && f.basis != MldContractBasis::Unresolved;
        if (f.storage != MldContractStorage::Bytes) {
            const auto width = mldContractStorageWidth(f.storage);
            for (std::uint64_t i = 0; i < f.count; ++i) located.rawBits.push_back(read(bytes, f.offset + i * width, width, *context.storageEndian));
        }
        if (!applies) diagnostic(out, "field.applicability", f.condition.description.empty() ? "Field applicability requires context." : f.condition.description,
            block, located.range);
        out.fields.push_back(std::move(located));
    }
}

void inspectBlock(MldContractInspectionResult& out, const MldContractLayout& layout,
    std::span<const std::uint8_t> bytes, const MldContractInspectionContext& context,
    const std::string& block, std::uint64_t blockOffset = 0) {
    const auto fields = applicableIntegers(layout.fields, bytes, context);
    std::optional<std::uint64_t> expected;
    switch (layout.extent.kind) {
    case MldContractExtentKind::Fixed: expected = layout.extent.bytes; break;
    case MldContractExtentKind::Affine: {
        const auto count = value(layout.extent.count, fields, context.values);
        std::uint64_t tail{}, total{};
        if (count && *count >= 0 && mul(static_cast<std::uint64_t>(*count), layout.extent.strideBytes, tail) && add(layout.extent.baseBytes, tail, total)) expected = total;
        else diagnostic(out, "extent.unresolved", "Extent count is unavailable, negative or overflows.", block);
        break;
    }
    case MldContractExtentKind::ParameterCount:
        if (fits(bytes, 0, 4)) expected = 4ULL + 4ULL * read(bytes, 0, 4, *context.storageEndian);
        else diagnostic(out, "extent.bounds", "Parameter count word is truncated.", block, {}, {}, MldDiagnosticSeverity::Warning);
        break;
    case MldContractExtentKind::BoundedRecord: case MldContractExtentKind::Unresolved: break;
    }
    if (expected && *expected != bytes.size()) diagnostic(out, "extent.mismatch", "Owning block length differs from its declared extent.",
        block, MldContractRange{ blockOffset, bytes.size() }, {}, MldDiagnosticSeverity::Warning);
    // Never interpret fields beyond the declared owner, even when extra input was supplied.
    const auto owner = expected ? bytes.first(static_cast<std::size_t>(std::min<std::uint64_t>(*expected, bytes.size()))) : bytes;
    inspectFields(out, layout, layout.fields, owner, context, {}, block, blockOffset);
    for (const auto& repeat : layout.repeats) {
        const auto count = value(repeat.count, fields, context.values);
        std::uint64_t tail{}, end{};
        if (!count || *count < 0) {
            diagnostic(out, "repeat.unresolved", "Repeat count is unresolved or negative: " + repeat.countDescription, block);
            continue;
        }
        if (!mul(static_cast<std::uint64_t>(*count), repeat.strideBytes, tail) || !add(repeat.offset, tail, end) || end > owner.size()) {
            diagnostic(out, "repeat.bounds", "Repeated fields exceed the owning block.", block, {}, {}, MldDiagnosticSeverity::Warning);
            continue;
        }
        for (std::uint64_t i = 0; i < static_cast<std::uint64_t>(*count); ++i) {
            const auto at = repeat.offset + i * repeat.strideBytes;
            inspectFields(out, layout, repeat.fields, owner.subspan(static_cast<std::size_t>(at), static_cast<std::size_t>(repeat.strideBytes)),
                context, fields, block, blockOffset + at, repeat.id + "[" + std::to_string(i) + "].");
        }
    }
}

const MldContractProfile* profileFor(const MldContractRegistry& registry, const MldContractInspectionContext& context, MldContractInspectionResult& out, bool requireEndian) {
    const auto* profile = registry.profile(context.profileId);
    if (!profile) { diagnostic(out, "profile.unavailable", "Select an available explicit contract profile."); return nullptr; }
    if (requireEndian && !context.storageEndian) { diagnostic(out, "endian.required", "Native storage inspection requires an explicit storage endian."); return nullptr; }
    if (context.storageEndian && *context.storageEndian != profile->endian) {
        diagnostic(out, "profile.endian", "Storage endian is incompatible with the selected profile."); return nullptr;
    }
    return profile;
}

std::optional<std::uint64_t> countOf(const MldDocument& doc, const MldEntry& entry, std::string_view list) {
    if (list == "parameters") return entry.functionParameters.size();
    if (list == "parameterList2") return entry.parameterList2.size();
    if (list == "groundLinks") return entry.groundLinks.size();
    if (list == "objectSlots") return entry.objectSlots.size();
    if (list == "groundSlots") return entry.groundSlots.size();
    if (list == "motionSlots") return entry.motionSlots.size();
    if (list == "entryTextures") {
        if (!entry.textureList) return 0;
        const auto i = std::find_if(doc.textureLists.begin(), doc.textureLists.end(), [&](const auto& l) { return l.id == *entry.textureList; });
        if (i != doc.textureLists.end() && i->complete) return i->names.size();
    }
    return {};
}
std::optional<bool> present(const MldDocument& doc, const MldEntry& entry, std::string_view list) {
    const auto n = countOf(doc, entry, list); if (!n) return {};
    if (*n) return true;
    if (list == "parameters") return entry.presentEmptyLists.functionParameters;
    if (list == "parameterList2") return entry.presentEmptyLists.parameterList2;
    if (list == "groundLinks") return entry.presentEmptyLists.groundLinks;
    if (list == "objectSlots") return entry.presentEmptyLists.objectSlots;
    if (list == "groundSlots") return entry.presentEmptyLists.groundSlots;
    if (list == "motionSlots") return entry.presentEmptyLists.motionSlots;
    if (list == "entryTextures") return entry.textureList.has_value();
    return {};
}
void inspectRules(MldContractInspectionResult& out, const std::vector<MldContractRule>& rules,
    const MldDocument& doc, const MldEntry& entry, const MldContractInspectionContext& context, std::string prefix) {
    for (const auto& rule : rules) {
        const auto id = prefix + rule.id;
        const auto applies = condition(rule.condition, {}, context);
        auto outcome = Outcome::Unresolved;
        if (applies && !*applies) outcome = Outcome::NotApplicable;
        else if (applies) {
            switch (rule.check) {
            case MldContractCheck::Description: break;
            case MldContractCheck::Presence: {
                const auto p = present(doc, entry, rule.list);
                if (p) outcome = *p ? Outcome::Satisfied : Outcome::Violated;
                break;
            }
            case MldContractCheck::MinimumCount: {
                const auto n = countOf(doc, entry, rule.list);
                if (n) outcome = *n >= rule.minimumSlots ? Outcome::Satisfied : Outcome::Violated;
                break;
            }
            case MldContractCheck::Equality: {
                const auto a = value(rule.left, {}, context.values), b = value(rule.right, {}, context.values);
                if (a && b) outcome = *a == *b ? Outcome::Satisfied : Outcome::Violated;
                break;
            }
            case MldContractCheck::Binding: {
                bool missing = false, inherited = false, unknown = false;
                if (rule.objectSlot) {
                    const auto i = *rule.objectSlot;
                    if (i >= entry.objectSlots.size() || !entry.objectSlots[static_cast<std::size_t>(i)]) missing = true;
                    else if (std::none_of(doc.objects.begin(), doc.objects.end(), [&](const auto& o) { return o.id == *entry.objectSlots[static_cast<std::size_t>(i)]; })) missing = true;
                    if (missing) diagnostic(out, "binding.object-slot", "Selected object slot is absent, null or refers to a missing resource.",
                        "objectSlots", {}, id, MldDiagnosticSeverity::Warning, i);
                }
                auto motion = [&](std::uint64_t i, std::optional<bool> nullable) {
                    if (i < entry.motionSlots.size() && !entry.motionSlots[static_cast<std::size_t>(i)] && !nullable) {
                        unknown = true;
                        diagnostic(out, "binding.nullability-unresolved", "Selected null secondary motion has unqualified nullability.", "motionSlots", {}, id, MldDiagnosticSeverity::Info, i);
                    } else if (i >= entry.motionSlots.size() || (!nullable.value_or(false) && !entry.motionSlots[static_cast<std::size_t>(i)])) {
                        if (rule.parentAware) inherited = true; else missing = true;
                        diagnostic(out, rule.parentAware ? "binding.parent-unresolved" : "binding.motion-slot",
                            rule.parentAware ? "Selected local motion needs unavailable parent lookup context." : "Selected motion slot is absent or null.",
                            "motionSlots", {}, id, rule.parentAware ? MldDiagnosticSeverity::Info : MldDiagnosticSeverity::Warning, i);
                    } else if (i < entry.motionSlots.size() && entry.motionSlots[static_cast<std::size_t>(i)] &&
                        std::none_of(doc.motions.begin(), doc.motions.end(), [&](const auto& m) { return m.id == *entry.motionSlots[static_cast<std::size_t>(i)]; })) {
                        missing = true;
                        diagnostic(out, "binding.motion-resource", "Selected motion ID refers to a missing resource.",
                            "motionSlots", {}, id, MldDiagnosticSeverity::Warning, i);
                    }
                };
                if (rule.primarySelectionContext.empty()) {
                    for (const auto slot : rule.primaryMotionSlots) motion(slot, false);
                } else {
                    const auto selected = context.values.find(rule.primarySelectionContext);
                    if (selected == context.values.end()) unknown = true;
                    else if (selected->second < 0 || std::find(rule.primaryMotionSlots.begin(), rule.primaryMotionSlots.end(),
                        static_cast<std::uint64_t>(selected->second)) == rule.primaryMotionSlots.end()) {
                        unknown = true;
                        diagnostic(out, "binding.selection-unresolved", "Selected motion is outside the established candidate set.", "motionSlots", {}, id);
                    } else motion(static_cast<std::uint64_t>(selected->second), false);
                }
                for (const auto slot : rule.secondaryMotionSlots) motion(slot, rule.secondaryMayBeNull);
                outcome = missing ? Outcome::Violated : inherited || unknown ? Outcome::Unresolved : Outcome::Satisfied;
                break;
            }
            }
        }
        out.rules.push_back({ id, outcome });
        if (outcome == Outcome::Violated || outcome == Outcome::Unresolved)
            diagnostic(out, outcome == Outcome::Violated ? "rule.violated" : "rule.unresolved", rule.description,
                rule.list, {}, id, outcome == Outcome::Violated ? MldDiagnosticSeverity::Warning : MldDiagnosticSeverity::Info);
    }
}

void inspectStream(MldContractInspectionResult& out, const MldEntryContract& contract,
    const MldContractProfile& profile, std::span<const std::uint8_t> bytes, const MldContractInspectionContext& context) {
    const auto header = std::find_if(profile.commonLayouts.begin(), profile.commonLayouts.end(), [](const auto& l) { return l.id == "shared-packed-record-header"; });
    std::uint64_t cursor = 36; // parameter[8], relative to the count word.
    if (cursor > bytes.size()) { diagnostic(out, "stream.bounds", "Packed stream prefix is truncated.", "parameters"); return; }
    while (cursor < bytes.size()) {
        if (!fits(bytes, cursor, 4)) { diagnostic(out, "stream.bounds", "Packed header is truncated.", "parameters", MldContractRange{cursor, bytes.size() - cursor}); break; }
        const auto length = std::bit_cast<std::int16_t>(static_cast<std::uint16_t>(read(bytes, cursor, 2, *context.storageEndian)));
        const auto type = std::bit_cast<std::int16_t>(static_cast<std::uint16_t>(read(bytes, cursor + 2, 2, *context.storageEndian)));
        if (length < 0) { diagnostic(out, "stream.termination-unresolved", "Negative length/termination behavior is not established.", "parameters", MldContractRange{ cursor, bytes.size() - cursor }); break; }
        const std::uint64_t payloadBytes = static_cast<std::uint64_t>(length) * 4;
        if (!fits(bytes, cursor + 4, payloadBytes)) { diagnostic(out, "stream.bounds", "Packed payload exceeds the parameter block.", "parameters", MldContractRange{ cursor, bytes.size() - cursor }, {}, MldDiagnosticSeverity::Warning); break; }
        const auto id = "record-type-" + std::to_string(type);
        const auto layout = std::find_if(contract.layouts.begin(), contract.layouts.end(), [&](const auto& l) { return l.id == id; });
        if (layout == contract.layouts.end()) { diagnostic(out, "stream.unknown-record", "Record type has no established body layout.", "parameters", MldContractRange{ cursor, bytes.size() - cursor }); break; }
        if (header != profile.commonLayouts.end()) inspectBlock(out, *header, bytes.subspan(static_cast<std::size_t>(cursor), 4), context, "parameters", cursor);
        out.records.push_back({ cursor, payloadBytes, type });
        inspectBlock(out, *layout, bytes.subspan(static_cast<std::size_t>(cursor + 4), static_cast<std::size_t>(payloadBytes)), context, "parameters", cursor + 4);
        const auto& extent = layout->extent;
        if (extent.kind == MldContractExtentKind::BoundedRecord || extent.kind == MldContractExtentKind::Unresolved) {
            diagnostic(out, "stream.body-unresolved", "Record body behavior is unresolved; traversal stops here.", "parameters", MldContractRange{ cursor + 4, bytes.size() - cursor - 4 }); break;
        }
        // A malformed body must not establish the next record boundary or ordering.
        const auto payload = bytes.subspan(static_cast<std::size_t>(cursor + 4), static_cast<std::size_t>(payloadBytes));
        const auto fields = applicableIntegers(layout->fields, payload, context);
        if (extent.kind == MldContractExtentKind::Fixed && extent.bytes != payloadBytes) break;
        if (extent.kind == MldContractExtentKind::Affine) {
            const auto n = value(extent.count, fields, context.values); std::uint64_t tail{}, expected{};
            if (!n || *n < 0 || !mul(static_cast<std::uint64_t>(*n), extent.strideBytes, tail) || !add(extent.baseBytes, tail, expected) || expected != payloadBytes) break;
        }
        cursor += 4 + payloadBytes;
        if (contract.stream == MldContractStreamKind::LinePutGc && type == 6) break;
    }
    diagnostic(out, "stream.grammar-unresolved", "Record ordering, conditional presence and remaining termination rules are not completely established.", "parameters");
}
} // namespace

MldContractInspectionResult MldContractInspector::inspectLayout(const MldContractRegistry& registry,
    std::string_view contractName, std::string_view layoutId, std::span<const std::uint8_t> bytes,
    const MldContractInspectionContext& context) {
    MldContractInspectionResult out; out.profileId = context.profileId; out.contractName = contractName;
    if (const auto* contract = registry.find(context.profileId, contractName)) out.route = contract->route;
    const auto* profile = profileFor(registry, context, out, true);
    if (profile) {
        const auto* layout = registry.layout(context.profileId, contractName, layoutId);
        if (layout) {
            out.declaredStorageComplete = layout->storageComplete;
            inspectBlock(out, *layout, bytes, context, std::string(layoutId));
        } else diagnostic(out, "layout.unavailable", "No layout with the selected exact identity is available.", std::string(layoutId));
    }
    unresolvedRanges(out, std::string(layoutId), bytes.size());
    return out;
}

MldContractInspectionResult MldContractInspector::inspectEntry(const MldContractRegistry& registry,
    const MldDocument& document, MldEntryId entryId, const MldContractInspectionContext& supplied) {
    MldContractInspectionResult out; out.profileId = supplied.profileId; out.entryId = entryId;
    const auto entryIt = std::find_if(document.entries.begin(), document.entries.end(), [&](const auto& e) { return e.id == entryId; });
    if (entryIt == document.entries.end()) { diagnostic(out, "entry.unavailable", "Entry ID is absent from the document."); return out; }
    const auto& entry = *entryIt; out.contractName = entry.functionName;
    const auto* profile = profileFor(registry, supplied, out, false);
    if (!profile) return out;
    const auto* contract = registry.find(supplied.profileId, entry.functionName);
    if (contract) out.route = contract->route;
    else if (entry.functionName.starts_with("comm")) out.route = MldContractRoute::CommSpecial;
    else diagnostic(out, "contract.unavailable", "No exact contract is available; no fallback handler is inferred.");

    auto context = supplied;
    for (const auto* name : { "parameters", "parameterList2", "groundLinks", "objectSlots", "groundSlots", "motionSlots", "entryTextures" }) {
        context.values.erase(std::string(name) + ".count");
        if (const auto n = countOf(document, entry, name); n && *n <= static_cast<std::uint64_t>(std::numeric_limits<std::int64_t>::max()))
            context.values[std::string(name) + ".count"] = static_cast<std::int64_t>(*n);
    }
    // Reserve parameter.* facts for the actual document; caller facts cannot spoof missing words.
    for (auto i = context.values.begin(); i != context.values.end();) {
        if (i->first.starts_with("parameter.")) i = context.values.erase(i); else ++i;
    }
    for (std::size_t i = 0; i < entry.functionParameters.size(); ++i)
        context.values["parameter." + std::to_string(i)] = entry.functionParameters[i];
    inspectRules(out, profile->commonRules, document, entry, context, "common/");
    if (contract) {
        inspectRules(out, contract->rules, document, entry, context, "handler/");
        for (const auto& gap : contract->unresolved) diagnostic(out, "contract.coverage", gap);
    }
    if (!entry.sourceListsComplete) diagnostic(out, "entry.source-incomplete", "Source lists were not completely imported; document inspection cannot establish source completeness.");
    const bool parametersPresent = !entry.functionParameters.empty() || entry.presentEmptyLists.functionParameters;
    if (!parametersPresent) return out;
    if (!context.storageEndian) {
        diagnostic(out, "endian.required", "Supply storage endian to inspect parameter fields and records.", "parameters");
        out.unresolvedRanges.push_back({ "parameters", { 0, 4ULL + 4ULL * entry.functionParameters.size() } });
        return out;
    }
    if (entry.functionParameters.size() > std::numeric_limits<std::uint32_t>::max() ||
        entry.functionParameters.size() > (std::numeric_limits<std::size_t>::max() - 4) / 4) {
        diagnostic(out, "parameters.representability", "Parameter count is not natively representable."); return out;
    }
    std::vector<std::uint8_t> bytes(4 + 4 * entry.functionParameters.size());
    auto put = [&](std::size_t at, std::uint32_t word) {
        for (unsigned lane = 0; lane < 4; ++lane) bytes[at + lane] = static_cast<std::uint8_t>(word >> (8U * (*context.storageEndian == Endian::Big ? 3 - lane : lane)));
    };
    put(0, static_cast<std::uint32_t>(entry.functionParameters.size()));
    for (std::size_t i = 0; i < entry.functionParameters.size(); ++i) put(4 + 4 * i, entry.functionParameters[i]);
    // Container count storage is established independently of a handler's unknown prefix.
    MldContractLayout countLayout; countLayout.id = "parameter-count";
    countLayout.fields.push_back({ "count", 0, MldContractStorage::U32 });
    inspectBlock(out, countLayout, bytes, context, "parameters");
    // Common binder fields require explicit path context, including on special routes.
    const auto normal = context.paths.find("common.binder");
    if (normal != context.paths.end() && normal->second) {
        const auto common = std::find_if(profile->commonLayouts.begin(), profile->commonLayouts.end(), [](const auto& l) { return l.id == "common-setup-parameters"; });
        if (common != profile->commonLayouts.end()) inspectBlock(out, *common, bytes, context, "parameters");
    }
    if (contract) {
        for (const auto& layout : contract->layouts) if (layout.base == "parameter-count-word") inspectBlock(out, layout, bytes, context, "parameters");
        if (contract->stream != MldContractStreamKind::None) inspectStream(out, *contract, *profile, bytes, context);
    }
    unresolvedRanges(out, "parameters", bytes.size());
    return out;
}
} // namespace spice::mld
