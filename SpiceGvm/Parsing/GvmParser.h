#pragma once

#include "../Model/GvmTextureModel.h"

#include <cstddef>
#include <cstdint>
#include <span>

namespace spice::gvm::parsing {

struct ParseOptions {
    bool decodeBaseLevel = true;
    bool keepRawEncodedPayload = false;
};

struct GvrMipOptions {
    // Explicit override for a separately supplied palette. Never guessed from
    // unrelated bytes following a texture. Default uses the internal palette.
    bool useExternalPalette = false;
    std::span<const std::uint8_t> externalPalette{};
    model::PaletteFormat externalPaletteFormat = model::PaletteFormat::None;
};

// Exactly one bounded GVRT, optionally preceded by GCIX/GBIX. Canonical GVR
// header; offsets in results are relative to this input. No preview fallback.
[[nodiscard]] model::GvrMipResult decodeGvrMipChain(std::span<const std::uint8_t> bytes,
    const GvrMipOptions& options = {});

// Header/ownership check only, including unknown pixel formats. No dimension
// policy or pixel decoding is imposed on verbatim preservation.
[[nodiscard]] bool isBoundedGvrTexture(std::span<const std::uint8_t> bytes);

[[nodiscard]] model::GvmArchive parseGvmArchive(std::span<const std::uint8_t> bytes,
    std::size_t startOffset,
    const ParseOptions& options = {});

[[nodiscard]] model::GvrTexture parseGvrTexture(std::span<const std::uint8_t> bytes,
    std::size_t sourceOffset,
    const ParseOptions& options = {});

} // namespace spice::gvm::parsing
