#pragma once

#include "MldMotionListProjection.h"
#include "Model/MldGroundModel.h"

namespace spice::mld {

// All vectors of source words, cells, references, nodes and triangles use
// zero-based physical ordinals. A short vector is a prefix, never zero-fill.
using MldFieldListStatus = MldMotionListStatus;

struct MldFieldListEvidence {
    MldFieldListStatus status{ MldFieldListStatus::Unqualified };
    std::optional<std::uint32_t> pointer{}, declaredCount{};
    std::vector<std::uint32_t> words{};
    bool stale{};
    [[nodiscard]] std::optional<bool> present() const noexcept {
        if (!pointer) return std::nullopt;
        return *pointer != 0;
    }
    [[nodiscard]] std::size_t decodedCount() const noexcept { return words.size(); }
};

template<class Id>
struct MldFieldSlotEvidence : MldFieldListEvidence {
    // Imported IDs parallel to words. Null with a nonzero word is unresolved.
    std::vector<std::optional<Id>> sourceSlots{};
};

struct MldFieldEntryEvidence {
    MldEntryId id{};
    std::size_t currentOrdinal{};
    std::optional<std::size_t> sourceOrdinal{};
    std::optional<std::uint32_t> sourceEntryId{};
    std::optional<std::int32_t> sourceTableId{};
    bool moved{}, contentChanged{};
    MldFieldSlotEvidence<MldGroundId> groundSlots{};
    MldFieldSlotEvidence<MldObjectId> objectSlots{};
    MldFieldSlotEvidence<MldMotionId> motionSlots{};
    MldFieldListEvidence groundLinks{}, functionParameters{}, parameterList2{};
};

struct MldGobjNodeEvidence {
    std::uint32_t nodeOffset{}, attachOffset{}; // Relative to the resource.
    std::optional<std::size_t> parent{};
    model::GobjNodeCoverage coverage{};
    std::vector<model::GobjTriangleSource> triangles{};
};

struct MldGroundEvidence {
    MldGroundId id{};
    std::optional<std::uint64_t> sourceOffset{};
    MldGroundKind sourceKind{ MldGroundKind::Unknown };
    model::GroundCoverage coverage{ model::GroundCoverage::Unqualified };
    bool stale{};
    model::GrndGridCoverage grid{};
    std::vector<model::GrndCell> cells{};
    std::vector<model::GrndTriangleSource> triangles{};
    std::vector<MldGobjNodeEvidence> nodes{};

    [[nodiscard]] model::GrndCellStatus cellStatus(std::size_t ordinal) const noexcept {
        return ordinal < cells.size() ? cells[ordinal].status : model::GrndCellStatus::Missing;
    }
};

struct MldFieldEvidenceProjection {
    MldSourceBindingStatus bindingStatus{ MldSourceBindingStatus::ReceiptRequired };
    // Parallel to the current document. Matched qualifies the receipt only.
    std::vector<MldFieldEntryEvidence> entries{};
    std::vector<MldGroundEvidence> grounds{};
};

class MldFieldEvidenceProjector {
public:
    [[nodiscard]] static MldFieldEvidenceProjection project(
        const MldDocument& document, const MldImportReceipt& receipt = {});
};

} // namespace spice::mld
