#pragma once

#include "../SpiceGvm/Encoding/GvrEncoder.h"
#include "../SpiceGvm/Parsing/GvmParser.h"
#include "../SpicePvm/Encoding/PvrEncoder.h"
#include "MldDocumentImporter.h"

namespace spice::mld {

enum class MldTextureMipPolicy { PreserveAuthored, CompleteMissingTail, Regenerate, BaseOnly };
enum class MldTextureAlphaPolicy { Preserve, Binary, Opaque };
enum class MldTextureDimensionPolicy { Preserve, ResizeNearest, PadTransparent };
enum class MldTextureDither { None, Ordered4x4 };

struct MldTexturePreparationOptions {
    bool allowTranscoding = true;
    bool forceReencode = false;
    MldTextureMipPolicy mipPolicy = MldTextureMipPolicy::PreserveAuthored;
    MldTextureAlphaPolicy alphaPolicy = MldTextureAlphaPolicy::Preserve;
    std::uint8_t alphaThreshold = 128;
    MldTextureDimensionPolicy dimensionPolicy = MldTextureDimensionPolicy::Preserve;
    std::uint16_t width = 0, height = 0;
    MldTextureDither dither = MldTextureDither::None;
    // Unspecified: direct 16-bit color selected across all authored levels,
    // with layout chosen to retain source levels;
    // GVR RGBA8 in the reverse direction. Explicit options request re-encoding.
    std::optional<pvm::encoding::PvrEncodeOptions> pvr;
    std::optional<gvm::encoding::EncodeOptions> gvr;
    gvm::parsing::GvrMipOptions sourcePalette;
};

struct MldTexturePreparationDiagnostic {
    std::string code;
    MldDiagnosticSeverity severity = MldDiagnosticSeverity::Info;
    std::string message;
    std::optional<std::uint64_t> sourceOffset;
};

struct MldTextureLevelReport {
    std::uint32_t width = 0, height = 0;
    std::optional<std::size_t> authoredSourceLevel;
    // Comparison is against original authored pixels when dimensions match,
    // otherwise the explicitly transformed/generated reference image.
    bool comparedToAuthoredPixels = false;
    std::size_t changedPixels = 0;
    std::uint8_t maximumChannelError = 0;
};

struct MldTexturePreparationReport {
    MldTextureId textureId{};
    std::string name;
    bool preservedVerbatim = false;
    std::size_t sourceBytes = 0, outputBytes = 0;
    std::size_t generatedLevels = 0, droppedLevels = 0;
    std::vector<MldTextureLevelReport> levels;
};

struct MldTexturePreparationResult {
    std::optional<MldTexture> texture;
    MldTexturePreparationReport report;
    std::vector<MldTexturePreparationDiagnostic> diagnostics;
    [[nodiscard]] bool ok() const noexcept { return texture.has_value(); }
};

// Pure preparation: neither source resources nor archive bindings are mutated.
// Indexed PVR encoding and palette installation are deliberately separate.
class MldTexturePreparer {
  public:
    [[nodiscard]] static MldTexturePreparationResult prepare(const MldTexture &source, MldPlatform target,
                                                             const MldTexturePreparationOptions &options = {});
};

} // namespace spice::mld
