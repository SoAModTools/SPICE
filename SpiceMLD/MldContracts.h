#pragma once

#include "MldDocumentImporter.h"

#include <map>
#include <span>
#include <string_view>

namespace spice::mld {

enum class MldContractStorage { U8, I8, Raw16, I16, Raw32, U32, I32, F32, Pointer32, Bytes };
enum class MldContractBasis { FormatStructure, CodeRequired, CodeGuarded, CodeSupported, CorpusObserved, Unresolved, CopyLayoutUnresolved };
enum class MldContractRoute { NamedTable, CommSpecial, Fallback, UnresolvedExactName };
enum class MldContractNormalization { ReviewedPartial, EvidenceOnly };
enum class MldContractOutcome { Satisfied, Violated, NotApplicable, Unresolved };

struct MldContractEvidence {
    std::string id;
    std::string sourceFingerprint; // SHA-256 of the reviewed research snapshot; no local path.
};

enum class MldContractValueKind { Constant, Field, Context, Unresolved };
// multiplier * source + addend, evaluated with checked signed 64-bit arithmetic.
// Field references address a scalar in the current layout. Context references
// address named facts such as parameters.count or parameter.10, never prose.
struct MldContractValue {
    MldContractValueKind kind{ MldContractValueKind::Unresolved };
    std::int64_t constant{};
    std::string reference;
    std::int64_t multiplier{ 1 };
    std::int64_t addend{};
    static MldContractValue literal(std::int64_t value);
    static MldContractValue field(std::string name);
    static MldContractValue context(std::string name);
};

enum class MldContractComparison { Equal, NotEqual, Less, LessEqual, Greater, GreaterEqual };
enum class MldContractConditionKind { Always, Fact, Compare, All, Any, Not, Unresolved };
struct MldContractCondition {
    MldContractConditionKind kind{ MldContractConditionKind::Always };
    std::string description;
    std::string fact; // Explicit caller affirmation of a path, not inferred runtime state.
    MldContractValue left, right;
    MldContractComparison comparison{ MldContractComparison::Equal };
    std::vector<MldContractCondition> children;
    static MldContractCondition path(std::string id, std::string description = {});
    static MldContractCondition unknown(std::string description);
};

struct MldContractField {
    std::string id;
    std::uint64_t offset{};
    MldContractStorage storage{ MldContractStorage::Raw32 };
    std::uint64_t count{ 1 };
    MldContractBasis basis{ MldContractBasis::CodeSupported };
    MldContractCondition condition;
    std::vector<std::string> evidence;
    std::string aliasOf; // Exact physical alias in the same field group, if any.
};

struct MldContractRepeat {
    std::string id;
    std::uint64_t offset{}, strideBytes{};
    MldContractValue count;
    std::string countDescription;
    std::vector<MldContractField> fields;
};

enum class MldContractExtentKind { Fixed, Affine, ParameterCount, BoundedRecord, Unresolved };
struct MldContractExtent {
    MldContractExtentKind kind{ MldContractExtentKind::Unresolved };
    std::uint64_t bytes{}, baseBytes{}, strideBytes{};
    MldContractValue count;
};

struct MldContractLayout {
    std::string id, base;
    MldContractExtent extent;
    std::vector<MldContractField> fields;
    std::vector<MldContractRepeat> repeats;
    bool storageComplete{};
    std::vector<std::string> notes;
};

enum class MldContractRuleKind { Presence, Minimum, Binding, Selection, Extent, Dispatch, Preservation, Namespace, Unresolved };
enum class MldContractCheck { Description, Presence, MinimumCount, Equality, Binding };
struct MldContractRule {
    std::string id;
    MldContractRuleKind kind{ MldContractRuleKind::Unresolved };
    MldContractBasis basis{ MldContractBasis::Unresolved };
    std::string description;
    std::vector<std::string> evidence;
    MldContractCondition condition;
    MldContractCheck check{ MldContractCheck::Description };
    std::string list;
    std::uint64_t minimumSlots{};
    std::optional<std::uint64_t> objectSlot;
    std::vector<std::uint64_t> primaryMotionSlots, secondaryMotionSlots;
    // Nonempty means primaryMotionSlots are alternatives selected by this context
    // value (the actual slot number). Missing selection remains unresolved.
    std::string primarySelectionContext;
    bool parentAware{};
    std::optional<bool> secondaryMayBeNull; // Missing means nullability is unqualified.
    MldContractValue left, right;
};

enum class MldContractStreamKind { None, SharedGc, LinePutGc };
struct MldEntryContract {
    std::string name;
    MldContractRoute route{ MldContractRoute::UnresolvedExactName };
    std::string functionAddress;
    MldContractNormalization normalization{ MldContractNormalization::EvidenceOnly };
    bool storageComplete{};
    std::vector<MldContractLayout> layouts;
    std::vector<MldContractRule> rules;
    std::vector<std::string> unresolved;
    MldContractStreamKind stream{ MldContractStreamKind::None };
};

struct MldContractProfile {
    std::string id;
    MldPlatform platform{ MldPlatform::GameCube };
    std::string region;
    spice::root::Endian endian{ spice::root::Endian::Big };
    std::string qualification;
    std::vector<MldContractEvidence> evidence;
    std::vector<MldContractLayout> commonLayouts;
    std::vector<MldContractRule> commonRules;
    std::vector<MldEntryContract> contracts;
};

struct MldContractRange {
    std::uint64_t offset{}, size{};
    bool operator==(const MldContractRange&) const = default;
};

struct MldContractDiagnostic {
    std::string code;
    MldDiagnosticSeverity severity{ MldDiagnosticSeverity::Info };
    std::string message;
    std::string profileId, contractName, ruleId, block;
    std::optional<MldEntryId> entryId;
    std::optional<MldContractRange> range;
    std::optional<std::uint64_t> slot;
};

// Owns validated definitions. Access is const; construction fails atomically via
// std::invalid_argument. validate() provides detailed diagnostics without throwing.
class MldContractRegistry {
public:
    explicit MldContractRegistry(std::vector<MldContractProfile> profiles);
    static const MldContractRegistry& builtIn();
    static std::vector<MldContractDiagnostic> validate(std::span<const MldContractProfile> profiles);
    std::span<const MldContractProfile> profiles() const noexcept { return profiles_; }
    const MldContractProfile* profile(std::string_view id) const noexcept;
    const MldEntryContract* find(std::string_view profileId, std::string_view exactName) const noexcept;
    // Empty contractName selects common layouts. No route or profile fallback.
    const MldContractLayout* layout(std::string_view profileId, std::string_view contractName,
        std::string_view layoutId) const noexcept;
private:
    std::vector<MldContractProfile> profiles_;
};

[[nodiscard]] std::uint64_t mldContractStorageWidth(MldContractStorage storage) noexcept;

} // namespace spice::mld
