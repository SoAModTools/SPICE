#pragma once

#include "../Model/MldFile.h"
#include "../MldFieldEvidenceProjection.h"

#include <map>

namespace spice::mld::detail {

struct MldPreservedFragment {
    std::size_t decodedOffset{ 0U };
    std::vector<std::uint8_t> bytes{};
};

struct ImportedSlots {
    MldEntryListPresence presence{};
    std::vector<std::optional<MldGroundId>> grounds{};
    std::vector<std::optional<MldObjectId>> objects{};
    std::vector<std::optional<MldMotionId>> motions{};
};

struct ImportedGround {
    MldGroundEvidence evidence{};
    std::array<std::uint8_t, 32U> hash{};
};

[[nodiscard]] std::array<std::uint8_t, 32U> groundBindingHash(const MldGroundResource& ground);

struct MldImportState {
    // Structural encoding evidence only. Complete source and decoded byte images,
    // decoded resources, diagnostics, and derived analysis are deliberately not
    // retained by the receipt.
    model::MldFile encodingSkeleton{};
    std::vector<MldPreservedFragment> preservedFragments{};
    std::shared_ptr<const std::uint8_t> token{};
    std::array<std::uint8_t, 32U> sourceHash{};
    std::uint64_t sourceSize{}, decodedSize{};
    MldPlatform platform{};
    MldWrapper wrapper{};
    spice::root::Endian endian{};
    std::vector<MldEntryId> entryOrder{};
    std::vector<ImportedSlots> slotsByRow{};
    std::map<MldGroundId, ImportedGround> grounds{};
    std::vector<std::array<std::uint8_t, 32U>> entryHashes{};
};

[[nodiscard]] std::array<std::uint8_t, 32U> entryBindingHash(const MldEntry& entry);

} // namespace spice::mld::detail
