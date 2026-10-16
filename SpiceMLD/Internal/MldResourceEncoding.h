#pragma once

#include "../Model/MldFile.h"

namespace spice::mld::exporting::detail {

[[nodiscard]] std::optional<std::vector<std::uint8_t>> encodeGround(
    const model::MldGroundResource& resource, spice::root::Endian endian, std::string& reason);
[[nodiscard]] std::vector<std::uint8_t> encodeTextureArchive(
    const model::MldTextureArchive& archive, spice::root::Endian endian, std::size_t address);

} // namespace spice::mld::exporting::detail
