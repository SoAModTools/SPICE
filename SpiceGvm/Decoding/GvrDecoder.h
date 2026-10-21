#pragma once

#include "../Model/GvmTextureModel.h"

namespace spice::gvm::decoding {

[[nodiscard]] std::optional<std::size_t> encodedLevelSize(model::TextureFormat format,
    std::uint32_t width, std::uint32_t height);

[[nodiscard]] model::RgbaImage decodeBaseLevel(const model::GvrTexture& texture,
    std::vector<std::string>& diagnostics);

[[nodiscard]] model::RgbaImage makeErrorTexture(std::uint32_t width = 64, std::uint32_t height = 64);

} // namespace spice::gvm::decoding
