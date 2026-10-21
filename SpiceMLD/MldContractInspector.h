#pragma once

#include "MldContracts.h"

namespace spice::mld {

struct MldContractInspectionContext {
    std::string profileId; // Required; never inferred from an MLD filename.
    std::optional<spice::root::Endian> storageEndian; // Required for native storage inspection.
    std::map<std::string, bool> paths;
    std::map<std::string, std::int64_t> values;
};

struct MldLocatedContractField {
    std::string block, layoutId, fieldId;
    MldContractRange range;
    MldContractStorage storage{ MldContractStorage::Raw32 };
    MldContractOutcome applicability{ MldContractOutcome::Unresolved };
    bool storageUnderstood{};
    std::vector<std::uint32_t> rawBits; // Scalar bit patterns, including F32; empty for Bytes.
};

struct MldContractRuleResult {
    std::string id;
    MldContractOutcome outcome{ MldContractOutcome::Unresolved };
};

struct MldContractUnresolvedRange {
    std::string block;
    MldContractRange range;
};

struct MldContractRecord {
    std::uint64_t offset{}, payloadBytes{};
    std::int16_t type{};
};

struct MldContractInspectionResult {
    std::string profileId, contractName;
    std::optional<MldEntryId> entryId;
    std::optional<MldContractRoute> route;
    bool declaredStorageComplete{}; // Selected definition's claim, not runtime validity.
    std::vector<MldLocatedContractField> fields;
    std::vector<MldContractUnresolvedRange> unresolvedRanges;
    std::vector<MldContractRecord> records;
    std::vector<MldContractRuleResult> rules;
    std::vector<MldContractDiagnostic> diagnostics;
};

class MldContractInspector {
public:
    static MldContractInspectionResult inspectEntry(const MldContractRegistry& registry,
        const MldDocument& document, MldEntryId entry, const MldContractInspectionContext& context);
    // bytes must be exactly the owning layout/block, starting at its declared base.
    // Pointer fields are described, not dereferenced outside this bounded span.
    static MldContractInspectionResult inspectLayout(const MldContractRegistry& registry,
        std::string_view contractName, std::string_view layoutId, std::span<const std::uint8_t> bytes,
        const MldContractInspectionContext& context);
};

} // namespace spice::mld
