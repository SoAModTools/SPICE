#include "MldTexturePreparation.h"
#include "../SpicePvm/Decoding/PvrDecoder.h"
#include "../SpicePvm/Parsing/PvmParser.h"

#include <algorithm>
#include <array>
#include <limits>
#include <stdexcept>

namespace spice::mld {
namespace {
using Image = gvm::model::RgbaImage;

bool powerOfTwo(const std::uint32_t value) { return value && !(value & (value - 1U)); }
bool mipmapped(const pvm::model::DataLayout layout) {
    using L = pvm::model::DataLayout;
    return layout == L::TwiddledMipmaps || layout == L::TwiddledMipmapsDma || layout == L::VqMipmaps ||
           layout == L::SmallVqMipmaps;
}

Image downsample(const Image &source) {
    Image image{std::max(1U, source.width / 2U), std::max(1U, source.height / 2U), {}};
    image.rgba8.resize(static_cast<std::size_t>(image.width) * image.height * 4U);
    for (std::uint32_t y = 0; y < image.height; ++y)
        for (std::uint32_t x = 0; x < image.width; ++x)
            for (std::size_t ch = 0; ch < 4; ++ch) {
                unsigned sum = 0;
                for (unsigned dy = 0; dy < 2; ++dy)
                    for (unsigned dx = 0; dx < 2; ++dx)
                        sum += source.rgba8[(static_cast<std::size_t>(std::min(source.height - 1U, y * 2U + dy)) *
                                                 source.width +
                                             std::min(source.width - 1U, x * 2U + dx)) *
                                                4U +
                                            ch];
                image.rgba8[(static_cast<std::size_t>(y) * image.width + x) * 4U + ch] =
                    static_cast<std::uint8_t>((sum + 2U) / 4U);
            }
    return image;
}

Image resize(const Image &source, const std::uint32_t width, const std::uint32_t height, const bool pad) {
    Image image{width, height, {}};
    image.rgba8.resize(static_cast<std::size_t>(width) * height * 4U);
    for (std::uint32_t y = 0; y < height; ++y)
        for (std::uint32_t x = 0; x < width; ++x) {
            const auto sx = pad ? x : static_cast<std::uint32_t>(static_cast<std::uint64_t>(x) * source.width / width);
            const auto sy =
                pad ? y : static_cast<std::uint32_t>(static_cast<std::uint64_t>(y) * source.height / height);
            if (sx < source.width && sy < source.height)
                std::copy_n(source.rgba8.begin() + (static_cast<std::size_t>(sy) * source.width + sx) * 4U, 4U,
                            image.rgba8.begin() + (static_cast<std::size_t>(y) * width + x) * 4U);
        }
    return image;
}

pvm::model::PixelFormat choosePixelFormat(const std::vector<Image> &images) {
    using F = pvm::model::PixelFormat;
    F best = F::Argb4444;
    std::uint64_t bestScore = std::numeric_limits<std::uint64_t>::max();
    for (const auto f : {F::Argb4444, F::Rgb565, F::Argb1555}) {
        std::uint64_t score = 0;
        bool representableAlpha = true;
        for (const auto &image : images)
            for (std::size_t i = 0; i < image.rgba8.size(); ++i) {
                const auto value = image.rgba8[i];
                const auto channel = i % 4U;
                const unsigned maximum = f == F::Argb4444                  ? 15U
                                         : channel == 3U                   ? (f == F::Rgb565 ? 0U : 1U)
                                         : channel == 1U && f == F::Rgb565 ? 63U
                                                                           : 31U;
                if (channel == 3U &&
                    ((f == F::Rgb565 && value != 255U) || (f == F::Argb1555 && value != 0U && value != 255U)))
                    representableAlpha = false;
                const int decoded = maximum ? ((unsigned(value) * maximum + 127U) / 255U) * 255U / maximum : 255;
                const int delta = decoded - value;
                score += delta * delta;
            }
        if (representableAlpha && score < bestScore) {
            bestScore = score;
            best = f;
        }
    }
    return best;
}

void dither(Image &image, const pvm::model::PixelFormat format) {
    static constexpr int matrix[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};
    for (std::uint32_t y = 0; y < image.height; ++y)
        for (std::uint32_t x = 0; x < image.width; ++x)
            for (unsigned ch = 0; ch < 3; ++ch) {
                const int maximum = format == pvm::model::PixelFormat::Argb4444            ? 15
                                    : ch == 1 && format == pvm::model::PixelFormat::Rgb565 ? 63
                                                                                           : 31;
                auto &value = image.rgba8[(static_cast<std::size_t>(y) * image.width + x) * 4U + ch];
                value = static_cast<std::uint8_t>(
                    std::clamp(int(value) + (matrix[(y % 4U) * 4U + x % 4U] * 2 - 15) * 255 / (maximum * 32), 0, 255));
            }
}
} // namespace

MldTexturePreparationResult MldTexturePreparer::prepare(const MldTexture &source, const MldPlatform target,
                                                        const MldTexturePreparationOptions &options) {
    MldTexturePreparationResult result;
    result.report.textureId = source.id;
    result.report.name = source.name;
    result.report.sourceBytes = source.encodedBytes.size();
    const auto note = [&](const char *code, const MldDiagnosticSeverity severity, std::string text,
                          const std::optional<std::uint64_t> offset = std::nullopt) {
        result.diagnostics.push_back({code, severity, std::move(text), offset});
    };
    const auto fail = [&](const char *code, const std::string &text) {
        note(code, MldDiagnosticSeverity::Error, text);
        result.texture.reset();
        return result;
    };
    if (target != MldPlatform::Dreamcast && target != MldPlatform::GameCube)
        return fail("texture.platform", "Unsupported target platform.");
    if (source.trailingBlockBytes.size() > std::numeric_limits<std::uint32_t>::max() ||
        source.encodedBytes.size() > std::numeric_limits<std::uint32_t>::max() - source.trailingBlockBytes.size())
        return fail("texture.native_length", "Texture block exceeds its native MLD length field.");
    if ((options.dimensionPolicy == MldTextureDimensionPolicy::Preserve && (options.width || options.height)) ||
        (options.dimensionPolicy != MldTextureDimensionPolicy::Preserve && (!options.width || !options.height)))
        return fail("texture.dimensions",
                    "Dimension changes require an explicit resize/pad policy and both dimensions.");
    const auto expected =
        target == MldPlatform::Dreamcast ? model::MldTextureEncoding::Pvr : model::MldTextureEncoding::Gvr;
    const bool requested = options.forceReencode || options.pvr || options.gvr ||
                           options.mipPolicy != MldTextureMipPolicy::PreserveAuthored ||
                           options.alphaPolicy != MldTextureAlphaPolicy::Preserve ||
                           options.dimensionPolicy != MldTextureDimensionPolicy::Preserve ||
                           options.dither != MldTextureDither::None;
    if (source.encoding == expected && !requested) {
        if (source.encodedBytes.empty())
            return fail("texture.empty", "An encoded texture is required.");
        // Validate native ownership without requiring pixel-decoder support.
        // Compatible unknown pixel layouts may still be preserved verbatim.
        if (expected == model::MldTextureEncoding::Pvr) {
            const auto parsed = pvm::parsing::parsePvrTexture(source.encodedBytes);
            if (parsed.status == pvm::model::ParseStatus::Failed ||
                parsed.sourceRange.size != source.encodedBytes.size())
                return fail("texture.pvr_extent", "Compatible preservation requires one bounded PVR unit.");
        } else {
            if (!gvm::parsing::isBoundedGvrTexture(source.encodedBytes))
                return fail("texture.gvr_extent", "Compatible preservation requires one bounded GVR unit.");
        }
        result.texture = source;
        result.report.preservedVerbatim = true;
        result.report.outputBytes = source.encodedBytes.size();
        return result;
    }
    if (!options.allowTranscoding)
        return fail("texture.transcoding_disabled",
                    "Texture encoding differs from the target or a requested edit requires transcoding.");
    if ((target == MldPlatform::Dreamcast && options.gvr) || (target == MldPlatform::GameCube && options.pvr))
        return fail("texture.target_options", "Codec options must match the target platform.");
    if ((options.pvr && options.pvr->generateMipmaps) || (options.gvr && options.gvr->generateMipmaps))
        return fail("texture.mip_policy", "Select generation through the texture mip policy, not a nested codec flag.");
    if (options.mipPolicy != MldTextureMipPolicy::PreserveAuthored &&
        options.mipPolicy != MldTextureMipPolicy::CompleteMissingTail &&
        options.mipPolicy != MldTextureMipPolicy::Regenerate && options.mipPolicy != MldTextureMipPolicy::BaseOnly)
        return fail("texture.mip_policy", "Unknown mip policy.");
    if (options.alphaPolicy != MldTextureAlphaPolicy::Preserve &&
        options.alphaPolicy != MldTextureAlphaPolicy::Binary && options.alphaPolicy != MldTextureAlphaPolicy::Opaque)
        return fail("texture.alpha_policy", "Unknown alpha policy.");
    if (options.dimensionPolicy != MldTextureDimensionPolicy::Preserve &&
        options.dimensionPolicy != MldTextureDimensionPolicy::ResizeNearest &&
        options.dimensionPolicy != MldTextureDimensionPolicy::PadTransparent)
        return fail("texture.dimension_policy", "Unknown dimension policy.");
    if (options.dither != MldTextureDither::None && options.dither != MldTextureDither::Ordered4x4)
        return fail("texture.dither", "Unknown dithering policy.");
    std::vector<Image> images;
    bool sourceMips = false, hasIndex = false;
    std::uint32_t globalIndex = 0;
    if (source.encoding == model::MldTextureEncoding::Gvr) {
        const auto decoded = gvm::parsing::decodeGvrMipChain(source.encodedBytes, options.sourcePalette);
        if (!decoded.valid) {
            for (const auto &d : decoded.diagnostics)
                note(d.code.c_str(), MldDiagnosticSeverity::Error, d.message, d.sourceRange.offset);
            return result;
        }
        for (const auto &level : decoded.levels)
            images.push_back(level.image);
        sourceMips = decoded.hasMipmaps;
        hasIndex = decoded.hasGlobalIndex;
        globalIndex = decoded.globalIndex;
        if (decoded.paletteFormat != gvm::model::PaletteFormat::None)
            note("texture.palette_expanded", MldDiagnosticSeverity::Info,
                 "Source palette colors were decoded; no PVR palette installation is emitted.");
    } else if (source.encoding == model::MldTextureEncoding::Pvr) {
        const auto parsed = pvm::parsing::parsePvrTexture(source.encodedBytes);
        if (parsed.status == pvm::model::ParseStatus::Failed || parsed.sourceRange.size != source.encodedBytes.size())
            return fail("texture.pvr_extent", "Input is not one bounded PVR texture.");
        if (parsed.rawDataLayout >= 5U && parsed.rawDataLayout <= 8U)
            return fail("texture.indexed_pvr_unsupported",
                        "Indexed PVR and its palette dependencies are a separate implementation.");
        const auto decoded = pvm::decoding::decodePvrTexture(parsed);
        if (decoded.status != pvm::model::ParseStatus::Complete) {
            for (const auto &d : decoded.diagnostics)
                note("texture.pvr_decode", MldDiagnosticSeverity::Error, d.message, d.offset);
            return result;
        }
        for (const auto &level : decoded.mipLevels)
            images.push_back({level.width, level.height, level.image.pixels});
        sourceMips = mipmapped(parsed.dataLayout);
        hasIndex = parsed.globalIndex.has_value();
        globalIndex = parsed.globalIndex.value_or(0);
        if (!decoded.mipLevels.empty() && decoded.mipLevels.back().codebookDerived)
            note("texture.vq_smallest", MldDiagnosticSeverity::Info,
                 "The VQ logical 1x1 color is derived from codebook entry zero; the SDK index-stream byte is dummy "
                 "storage.");
        for (const auto &d : decoded.diagnostics)
            note("texture.pvr_source", MldDiagnosticSeverity::Warning, d.message, d.offset);
    } else
        return fail("texture.source_encoding", "Unknown encoded texture type cannot be transcoded.");
    if (images.empty())
        return fail("texture.no_levels", "No complete source image level was decoded.");
    const auto authored = images;
    std::vector<std::optional<std::size_t>> origins;
    for (std::size_t i = 0; i < images.size(); ++i)
        origins.push_back(i);
    if (options.mipPolicy == MldTextureMipPolicy::BaseOnly || options.mipPolicy == MldTextureMipPolicy::Regenerate) {
        result.report.droppedLevels = images.size() - 1U;
        images.resize(1);
        origins.resize(1);
    }
    if (options.dimensionPolicy != MldTextureDimensionPolicy::Preserve) {
        std::uint32_t width = options.width, height = options.height;
        for (std::size_t i = 0; i < images.size(); ++i) {
            if (i && images[i - 1].width == 1U && images[i - 1].height == 1U)
                return fail("texture.resize_chain", "Requested dimensions cannot retain every authored level; select "
                                                    "regeneration or base-only explicitly.");
            if (options.dimensionPolicy == MldTextureDimensionPolicy::PadTransparent &&
                (width < images[i].width || height < images[i].height))
                return fail("texture.pad_dimensions", "Transparent padding cannot shrink an authored level.");
            images[i] =
                resize(images[i], width, height, options.dimensionPolicy == MldTextureDimensionPolicy::PadTransparent);
            width = std::max(1U, width / 2U);
            height = std::max(1U, height / 2U);
        }
        note("texture.dimensions_changed", MldDiagnosticSeverity::Warning,
             options.dimensionPolicy == MldTextureDimensionPolicy::PadTransparent
                 ? "Authored levels were padded at the top-left; existing UVs are not adjusted for the changed content "
                   "area."
                 : "Authored levels were resized with nearest-neighbor sampling.");
    }
    const bool wantMips = options.mipPolicy == MldTextureMipPolicy::BaseOnly
                              ? false
                              : sourceMips || options.mipPolicy == MldTextureMipPolicy::CompleteMissingTail ||
                                    options.mipPolicy == MldTextureMipPolicy::Regenerate;
    if (options.mipPolicy == MldTextureMipPolicy::CompleteMissingTail ||
        options.mipPolicy == MldTextureMipPolicy::Regenerate)
        while (images.back().width != 1U || images.back().height != 1U) {
            images.push_back(downsample(images.back()));
            origins.push_back(std::nullopt);
            ++result.report.generatedLevels;
        }
    if (result.report.generatedLevels)
        note("texture.mips_generated", MldDiagnosticSeverity::Warning,
             std::to_string(result.report.generatedLevels) +
                 " mip levels were generated; retained authored levels were not regenerated.");
    if (result.report.droppedLevels)
        note("texture.mips_dropped", MldDiagnosticSeverity::Warning,
             std::to_string(result.report.droppedLevels) + " authored levels were explicitly dropped/replaced.");
    if (options.alphaPolicy != MldTextureAlphaPolicy::Preserve) {
        for (auto &image : images)
            for (std::size_t i = 3; i < image.rgba8.size(); i += 4)
                image.rgba8[i] =
                    options.alphaPolicy == MldTextureAlphaPolicy::Opaque || image.rgba8[i] >= options.alphaThreshold
                        ? 255U
                        : 0U;
        note("texture.alpha_changed", MldDiagnosticSeverity::Warning,
             "Explicit alpha policy was applied before target encoding.");
    }
    const auto reference = images;
    std::vector<Image> decodedTarget;
    MldTexture output = source;
    output.encoding = expected;
    try {
        if (target == MldPlatform::Dreamcast) {
            auto encoding = options.pvr.value_or(pvm::encoding::PvrEncodeOptions{});
            if (static_cast<unsigned>(encoding.dataLayout) >= 5U && static_cast<unsigned>(encoding.dataLayout) <= 8U)
                return fail("texture.indexed_pvr_unsupported", "Indexed PVR output is a separate implementation.");
            if (!options.pvr) {
                encoding.pixelFormat = choosePixelFormat(images);
                encoding.dataLayout =
                    wantMips ? pvm::model::DataLayout::TwiddledMipmaps
                    : images.front().width == images.front().height && powerOfTwo(images.front().width)
                        ? pvm::model::DataLayout::Twiddled
                        : pvm::model::DataLayout::Rectangle;
            }
            if (mipmapped(encoding.dataLayout) != wantMips)
                return fail("texture.layout_mips", "Selected PVR layout conflicts with the explicit mip policy; select "
                                                   "base-only or a mipmapped layout.");
            if (encoding.pixelFormat == pvm::model::PixelFormat::Rgb565 &&
                std::any_of(images.begin(), images.end(), [](const auto &image) {
                    for (std::size_t i = 3; i < image.rgba8.size(); i += 4U)
                        if (image.rgba8[i] != 255U)
                            return true;
                    return false;
                }))
                note("texture.alpha_unrepresentable", MldDiagnosticSeverity::Warning,
                     "Selected RGB565 output cannot retain source transparency.");
            if (wantMips && (images.front().width != images.front().height || !powerOfTwo(images.front().width)))
                return fail("texture.square_mips", "PVR mip layouts require square power-of-two dimensions; select "
                                                   "explicit resize/pad or base-only output.");
            if (wantMips && (images.back().width != 1U || images.back().height != 1U))
                return fail(
                    "texture.incomplete_chain",
                    "PVR requires the missing mip tail; select CompleteMissingTail or another explicit policy.");
            if (options.dither != MldTextureDither::None)
                for (auto &image : images)
                    dither(image, encoding.pixelFormat);
            encoding.includeGlobalIndex = hasIndex;
            encoding.globalIndex = globalIndex;
            const std::vector<pvm::model::RgbaImage> input = [&] {
                std::vector<pvm::model::RgbaImage> values;
                for (const auto &image : images)
                    values.push_back({image.width, image.height, image.rgba8});
                return values;
            }();
            const auto encoded = pvm::encoding::encodePvrTexture(input, encoding);
            if (!encoded.ok()) {
                for (const auto &d : encoded.diagnostics)
                    note("texture.pvr_encode", MldDiagnosticSeverity::Error, d.message, d.offset);
                return result;
            }
            output.encodedBytes = encoded.bytes;
            const auto parsed = pvm::parsing::parsePvrTexture(encoded.bytes);
            const auto verified = pvm::decoding::decodePvrTexture(parsed);
            if (verified.status != pvm::model::ParseStatus::Complete)
                return fail("texture.verify", "Target PVR failed decoding.");
            for (const auto &level : verified.mipLevels)
                decodedTarget.push_back({level.width, level.height, level.image.pixels});
            output.pixelFormat = parsed.rawPixelFormat;
            output.dataFormat = parsed.rawDataLayout;
            output.format = parsed.pixelFormat == pvm::model::PixelFormat::Rgb565     ? "RGB565"
                            : parsed.pixelFormat == pvm::model::PixelFormat::Argb1555 ? "ARGB1555"
                                                                                      : "ARGB4444";
            output.paletteFormat = "None";
            output.hasInternalPalette = false;
            if (!powerOfTwo(images.front().width) || !powerOfTwo(images.front().height) || images.front().width < 8U ||
                images.front().height < 8U || images.front().width > 1024U || images.front().height > 1024U)
                note("texture.stock_dimensions", MldDiagnosticSeverity::Warning,
                     "Encoded dimensions are outside the inspected stock Skies texture-constructor choices; no library "
                     "size budget is imposed.");
        } else {
            auto encoding = options.gvr.value_or(gvm::encoding::EncodeOptions{});
            if (options.dither != MldTextureDither::None)
                return fail("texture.gvr_dither", "Ordered dithering is currently a direct-PVR option.");
            encoding.hasGlobalIndex = hasIndex;
            encoding.globalIndex = globalIndex;
            encoding.mipmapped = wantMips;
            output.encodedBytes = gvm::encoding::encodeGvr(images, encoding);
            const auto verified = gvm::parsing::decodeGvrMipChain(output.encodedBytes);
            if (!verified.valid)
                return fail("texture.verify", "Target GVR failed strict mip decoding.");
            for (const auto &level : verified.levels)
                decodedTarget.push_back(level.image);
            output.pixelFormat = output.encodedBytes[(hasIndex ? 16U : 0U) + 10U];
            output.dataFormat = output.encodedBytes[(hasIndex ? 16U : 0U) + 11U];
            output.format = gvm::model::to_string(verified.textureFormat);
            output.paletteFormat = gvm::model::to_string(verified.paletteFormat);
            output.hasInternalPalette = verified.paletteFormat != gvm::model::PaletteFormat::None;
        }
    } catch (const std::exception &error) {
        return fail("texture.encode", error.what());
    }
    if (decodedTarget.size() != reference.size())
        return fail("texture.verify", "Target level count differs from the prepared chain.");
    for (std::size_t level = 0; level < reference.size(); ++level) {
        const auto &actual = decodedTarget[level];
        if (actual.width != reference[level].width || actual.height != reference[level].height ||
            actual.rgba8.size() != reference[level].rgba8.size())
            return fail("texture.verify", "Target level dimensions differ from the prepared chain.");
        MldTextureLevelReport report{actual.width, actual.height, origins[level]};
        const Image *comparison = &reference[level];
        if (origins[level] && authored[*origins[level]].width == actual.width &&
            authored[*origins[level]].height == actual.height) {
            report.comparedToAuthoredPixels = true;
            comparison = &authored[*origins[level]];
        }
        for (std::size_t i = 0; i < actual.rgba8.size(); i += 4U) {
            bool changed = false;
            for (std::size_t ch = 0; ch < 4; ++ch) {
                const auto delta =
                    static_cast<std::uint8_t>(std::abs(int(actual.rgba8[i + ch]) - comparison->rgba8[i + ch]));
                report.maximumChannelError = std::max(report.maximumChannelError, delta);
                changed |= delta != 0;
            }
            report.changedPixels += changed;
        }
        result.report.levels.push_back(report);
    }
    if (std::any_of(result.report.levels.begin(), result.report.levels.end(),
                    [](const auto &r) { return r.changedPixels != 0; }))
        note("texture.pixels_changed", MldDiagnosticSeverity::Warning,
             "Target decoding differs from source/reference pixels; per-level changes are reported.");
    output.width = static_cast<std::uint16_t>(decodedTarget.front().width);
    output.height = static_cast<std::uint16_t>(decodedTarget.front().height);
    output.rgba8 = decodedTarget.front().rgba8;
    output.decoded = true;
    output.hasMipmaps = wantMips;
    output.hasGlobalIndex = hasIndex;
    output.globalIndex = globalIndex;
    if (source.encoding != expected) {
        // MLD alignment is container state, separate from either image codec.
        if (!source.alignmentPrefixBytes.empty())
            note("texture.alignment_rebuilt", MldDiagnosticSeverity::Warning,
                 "Source archive alignment prefix is replaced by target placement alignment.");
        output.alignmentPrefixBytes.clear();
        if (output.nativeRecordWords[1] == 0U || output.nativeRecordWords[1] == 0x80000000U)
            output.nativeRecordWords[1] = target == MldPlatform::Dreamcast ? 0x80000000U : 0U;
        else
            note("texture.opaque_control", MldDiagnosticSeverity::Warning,
                 "Uninterpreted archive control word is retained across texture conversion.");
    }
    if (!output.trailingBlockBytes.empty())
        note("texture.opaque_tail", MldDiagnosticSeverity::Warning,
             "Archive-owned trailing bytes are retained without interpretation.");
    if (output.encodedBytes.size() > std::numeric_limits<std::uint32_t>::max() - output.trailingBlockBytes.size())
        return fail("texture.native_length", "Prepared texture block exceeds its native MLD length field.");
    result.report.outputBytes = output.encodedBytes.size();
    note("texture.encoding_changed", MldDiagnosticSeverity::Info,
         "Prepared " + output.format + " layout " + std::to_string(output.dataFormat) + ": " +
             std::to_string(result.report.sourceBytes) + " -> " + std::to_string(result.report.outputBytes) +
             " encoded bytes.");
    result.texture = std::move(output);
    return result;
}
} // namespace spice::mld
