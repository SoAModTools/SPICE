#pragma once

#include "../Model/GvmTextureModel.h"

#include <cstdint>
#include <span>
#include <vector>

namespace spice::gvm::encoding {

struct EncodeOptions {
    model::TextureFormat textureFormat = model::TextureFormat::RGBA8;
    model::PaletteFormat paletteFormat = model::PaletteFormat::None;
    bool generateMipmaps = false;
    bool hasGlobalIndex = false;
    std::uint32_t globalIndex = 0;
    // Set for a supplied partial/singleton chain whose source mip flag is set.
    bool mipmapped = false;
};

[[nodiscard]] std::vector<std::uint8_t> encodeGvr(const model::RgbaImage& image,
    const EncodeOptions& options = {});

// Supplied largest-first levels are retained, including valid partial chains.
// generateMipmaps must be false; only the single-image overload generates mips.
[[nodiscard]] std::vector<std::uint8_t> encodeGvr(std::span<const model::RgbaImage> levels,
    const EncodeOptions& options = {});

[[nodiscard]] std::vector<std::uint8_t> encodeRgba8Gvr(const model::RgbaImage& image,
    const EncodeOptions& options = {});

} // namespace spice::gvm::encoding
