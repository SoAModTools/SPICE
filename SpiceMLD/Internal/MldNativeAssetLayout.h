#pragma once

#include "../Model/MldNativeAsset.h"

#include <cstdint>
#include <optional>
#include <span>

namespace spice::mld::detail {

[[nodiscard]] model::MldNativeAssetSource describeNativeAsset(
    std::span<const std::uint8_t> decoded,
    model::MldByteRange backing,
    bool motion,
    std::optional<std::uint32_t> modelBlockOffset,
    std::optional<std::uint32_t> textureListAddress,
    bool wrapper,
    spice::root::Endian containerEndian);

} // namespace spice::mld::detail
