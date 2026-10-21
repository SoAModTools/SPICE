#include "SpiceGvm/SpiceGvm.h"
#include "SpiceMLD/Parsing/MldParser.h"
#include "SpiceMLD/SpiceMLD.h"
#include "SpicePvm/SpicePvm.h"
#include <algorithm>
#include <array>
#include <gtest/gtest.h>
#include <sstream>

namespace {
namespace gm = spice::gvm;
namespace pv = spice::pvm;
using namespace spice::mld;
using Image = gm::model::RgbaImage;
using Color = std::array<std::uint8_t, 4>;
constexpr Color red{255, 0, 0, 255}, blue{0, 0, 255, 255}, green{0, 255, 0, 255}, yellow{255, 255, 0, 255};
Image solid(unsigned w, unsigned h, Color color) {
    Image image{w, h, {}};
    for (std::size_t i = 0; i < std::size_t(w) * h; ++i)
        image.rgba8.insert(image.rgba8.end(), color.begin(), color.end());
    return image;
}
std::vector<Image> authored() { return {solid(8, 8, red), solid(4, 4, blue), solid(2, 2, green), solid(1, 1, yellow)}; }
void setSize(std::vector<std::uint8_t> &bytes) {
    for (unsigned i = 0; i < 4; ++i)
        bytes[4 + i] = static_cast<std::uint8_t>((bytes.size() - 8U) >> (8U * i));
}
// Independent RGB565 fixture, including GX block padding at tiny levels.
std::vector<std::uint8_t> nativeGvr(const std::vector<Image> &levels, bool mips = true) {
    const auto &b = levels.front();
    std::vector<std::uint8_t> out{'G',
                                  'V',
                                  'R',
                                  'T',
                                  0,
                                  0,
                                  0,
                                  0,
                                  0,
                                  0,
                                  std::uint8_t(mips),
                                  4,
                                  std::uint8_t(b.width >> 8),
                                  std::uint8_t(b.width),
                                  std::uint8_t(b.height >> 8),
                                  std::uint8_t(b.height)};
    for (const auto &image : levels)
        for (unsigned by = 0; by < image.height; by += 4)
            for (unsigned bx = 0; bx < image.width; bx += 4)
                for (unsigned y = 0; y < 4; ++y)
                    for (unsigned x = 0; x < 4; ++x) {
                        unsigned word = 0;
                        if (bx + x < image.width && by + y < image.height) {
                            const auto i = (std::size_t(by + y) * image.width + bx + x) * 4;
                            word = (image.rgba8[i] >> 3) << 11 | (image.rgba8[i + 1] >> 2) << 5 |
                                   (image.rgba8[i + 2] >> 3);
                        }
                        out.push_back(std::uint8_t(word >> 8));
                        out.push_back(std::uint8_t(word));
                    }
    setSize(out);
    return out;
}
MldTexture sourceTexture(const std::vector<std::uint8_t> &bytes) {
    return {.id = MldTextureId{1},
            .encoding = spice::mld::model::MldTextureEncoding::Gvr,
            .name = "authored",
            .encodedBytes = bytes};
}
MldDocument textureDocument(const MldTexture &t) {
    MldDocument d;
    d.entries.push_back(
        {.id = MldEntryId{1}, .entryId = 1, .functionName = "example", .textureList = MldTextureListId{1}});
    d.textureLists.push_back({MldTextureListId{1}, {t.name, t.name}});
    d.textureArchives.push_back({MldTextureArchiveId{1}, {t}});
    d.layout = {MldEntryId{1}, MldTextureListId{1}, MldTextureArchiveId{1}};
    return d;
}
template <class T> std::string diagnostics(const T &v) {
    std::ostringstream out;
    for (const auto &d : v.diagnostics)
        out << d.message << '\n';
    return out.str();
}
bool hasCode(const MldTexturePreparationResult &r, const std::string &code) {
    return std::any_of(r.diagnostics.begin(), r.diagnostics.end(), [&](const auto &d) { return d.code == code; });
}
pv::encoding::PvrEncodeOptions pvrOptions(pv::model::DataLayout layout) {
    pv::encoding::PvrEncodeOptions o;
    o.pixelFormat = pv::model::PixelFormat::Rgb565;
    o.dataLayout = layout;
    return o;
}
} // namespace

TEST(GvrMipChain, IndependentAuthoredLevelsHaveExactTinyBlockRanges) {
    const auto images = authored();
    const auto decoded = gm::parsing::decodeGvrMipChain(nativeGvr(images));
    ASSERT_TRUE(decoded.valid);
    ASSERT_TRUE(decoded.completeChain);
    ASSERT_EQ(decoded.levels.size(), 4U);
    const std::array<std::size_t, 4> offsets{16, 144, 176, 208}, sizes{128, 32, 32, 32};
    for (std::size_t i = 0; i < 4; ++i) {
        EXPECT_EQ(decoded.levels[i].sourceRange.offset, offsets[i]);
        EXPECT_EQ(decoded.levels[i].sourceRange.size, sizes[i]);
        EXPECT_EQ(decoded.levels[i].image.rgba8, images[i].rgba8);
    }
}

TEST(GvrMipChain, SuppliedLevelsCoverAllFormatsAndSharePaletteAcrossLevels) {
    using F = gm::model::TextureFormat;
    for (const auto f :
         {F::I4, F::I8, F::IA4, F::IA8, F::RGB565, F::RGB5A3, F::RGBA8, F::CI4, F::CI8, F::CI14X2, F::CMPR}) {
        auto levels = authored();
        if (f == F::I4 || f == F::I8 || f == F::IA4 || f == F::IA8)
            for (std::size_t i = 0; i < levels.size(); ++i)
                levels[i] = solid(levels[i].width, levels[i].height,
                                  {std::uint8_t(i * 68), std::uint8_t(i * 68), std::uint8_t(i * 68), 255});
        gm::encoding::EncodeOptions o;
        o.textureFormat = f;
        o.paletteFormat = gm::model::PaletteFormat::RGB565;
        const auto result = gm::parsing::decodeGvrMipChain(gm::encoding::encodeGvr(levels, o));
        ASSERT_TRUE(result.valid) << int(f);
        ASSERT_EQ(result.levels.size(), levels.size());
        for (std::size_t i = 0; i < levels.size(); ++i)
            EXPECT_EQ(result.levels[i].image.rgba8, levels[i].rgba8) << int(f) << '/' << i;
    }
    for (const auto p :
         {gm::model::PaletteFormat::IA8, gm::model::PaletteFormat::RGB565, gm::model::PaletteFormat::RGB5A3}) {
        const std::vector<Image> levels{solid(8, 8, {0, 0, 0, 255}), solid(4, 4, {255, 255, 255, 255})};
        gm::encoding::EncodeOptions o;
        o.textureFormat = F::CI4;
        o.paletteFormat = p;
        const auto r = gm::parsing::decodeGvrMipChain(gm::encoding::encodeGvr(levels, o));
        ASSERT_TRUE(r.valid);
        EXPECT_EQ(r.levels[1].image.rgba8, levels[1].rgba8);
    }
}

TEST(GvrMipChain, MalformedStorageNeverProducesFallbackPixels) {
    const auto original = nativeGvr(authored());
    auto bytes = original;
    bytes.pop_back();
    setSize(bytes);
    auto r = gm::parsing::decodeGvrMipChain(bytes);
    EXPECT_FALSE(r.valid);
    EXPECT_TRUE(r.levels.empty());
    bytes = original;
    bytes[0] = 'X';
    EXPECT_FALSE(gm::parsing::decodeGvrMipChain(bytes).valid);
    bytes = original;
    bytes[11] = 255;
    EXPECT_FALSE(gm::parsing::decodeGvrMipChain(bytes).valid);
    bytes = original;
    bytes.push_back(0);
    setSize(bytes);
    EXPECT_FALSE(gm::parsing::decodeGvrMipChain(bytes).valid);
    bytes = original;
    bytes[12] = bytes[13] = 0;
    EXPECT_FALSE(gm::parsing::decodeGvrMipChain(bytes).valid);
    gm::model::GvrTexture shortPalette;
    shortPalette.width = shortPalette.height = 8;
    shortPalette.textureFormat = gm::model::TextureFormat::CI8;
    shortPalette.paletteFormat = gm::model::PaletteFormat::RGB565;
    shortPalette.paletteData = {0, 0};
    shortPalette.imageData.resize(64, 255);
    std::vector<std::string> messages;
    EXPECT_TRUE(gm::decoding::decodeBaseLevel(shortPalette, messages).rgba8.empty());
}

TEST(GvrMipChain, ExternalPaletteRequiresExplicitCompleteContext) {
    gm::encoding::EncodeOptions o;
    o.textureFormat = gm::model::TextureFormat::CI4;
    o.paletteFormat = gm::model::PaletteFormat::RGB565;
    auto bytes = gm::encoding::encodeGvr(solid(8, 8, red), o);
    std::vector<std::uint8_t> palette(bytes.begin() + 16, bytes.begin() + 48);
    bytes.erase(bytes.begin() + 16, bytes.begin() + 48);
    setSize(bytes);
    EXPECT_FALSE(gm::parsing::decodeGvrMipChain(bytes).valid);
    const auto r = gm::parsing::decodeGvrMipChain(bytes, {true, palette, gm::model::PaletteFormat::RGB565});
    ASSERT_TRUE(r.valid);
    EXPECT_EQ(r.levels[0].image.rgba8, solid(8, 8, red).rgba8);
    palette.pop_back();
    EXPECT_FALSE(gm::parsing::decodeGvrMipChain(bytes, {true, palette, gm::model::PaletteFormat::RGB565}).valid);
}

TEST(GvrMipChain, ValidatesSuppliedPartialRectangularChains) {
    std::vector<Image> levels{solid(8, 4, red), solid(4, 2, blue)};
    const auto r = gm::parsing::decodeGvrMipChain(gm::encoding::encodeGvr(levels));
    ASSERT_TRUE(r.valid);
    EXPECT_FALSE(r.completeChain);
    EXPECT_EQ(r.levels[1].image.rgba8, levels[1].rgba8);
    levels[1] = solid(3, 2, blue);
    EXPECT_THROW((void)gm::encoding::encodeGvr(levels), std::runtime_error);
    levels = {solid(1, 1, red), solid(1, 1, blue)};
    EXPECT_THROW((void)gm::encoding::encodeGvr(levels), std::runtime_error);
    gm::encoding::EncodeOptions o;
    o.generateMipmaps = true;
    EXPECT_THROW((void)gm::encoding::encodeGvr(authored(), o), std::runtime_error);
}

TEST(MldTextureTranscoding, IndependentExpectedPvrBytesRetainAuthoredChainAndPrefixes) {
    const auto source = sourceTexture(nativeGvr(authored()));
    for (const auto layout : {pv::model::DataLayout::TwiddledMipmaps, pv::model::DataLayout::TwiddledMipmapsDma}) {
        MldTexturePreparationOptions o;
        o.pvr = pvrOptions(layout);
        const auto r = MldTexturePreparer::prepare(source, MldPlatform::Dreamcast, o);
        ASSERT_TRUE(r.ok()) << diagnostics(r);
        std::vector<std::uint8_t> expected{'P', 'V', 'R', 'T', 0, 0, 0, 0, 1, std::uint8_t(layout), 0, 0, 8, 0, 8, 0};
        expected.resize(16 + (layout == pv::model::DataLayout::TwiddledMipmaps ? 2 : 6));
        const std::array<unsigned, 4> counts{1, 4, 16, 64}, words{0xffe0, 0x07e0, 0x001f, 0xf800};
        for (unsigned i = 0; i < 4; ++i)
            for (unsigned n = 0; n < counts[i]; ++n) {
                expected.push_back(std::uint8_t(words[i]));
                expected.push_back(std::uint8_t(words[i] >> 8));
            }
        setSize(expected);
        EXPECT_EQ(r.texture->encodedBytes, expected);
        ASSERT_EQ(r.report.levels.size(), 4U);
        for (const auto &level : r.report.levels)
            EXPECT_EQ(level.changedPixels, 0U);
        const auto reverse = MldTexturePreparer::prepare(*r.texture, MldPlatform::GameCube);
        ASSERT_TRUE(reverse.ok());
        const auto decoded = gm::parsing::decodeGvrMipChain(reverse.texture->encodedBytes);
        ASSERT_TRUE(decoded.valid);
        for (std::size_t i = 0; i < 4; ++i)
            EXPECT_EQ(decoded.levels[i].image.rgba8, authored()[i].rgba8);
    }
    EXPECT_EQ(source.encodedBytes, nativeGvr(authored()));
}

TEST(MldTextureTranscoding, PartialChainsNeedExplicitTailCompletionOrRegeneration) {
    const auto source = sourceTexture(nativeGvr({solid(8, 8, red), solid(4, 4, blue)}));
    const auto failed = MldTexturePreparer::prepare(source, MldPlatform::Dreamcast);
    EXPECT_FALSE(failed.ok());
    EXPECT_TRUE(hasCode(failed, "texture.incomplete_chain"));
    MldTexturePreparationOptions o;
    o.mipPolicy = MldTextureMipPolicy::CompleteMissingTail;
    auto r = MldTexturePreparer::prepare(source, MldPlatform::Dreamcast, o);
    ASSERT_TRUE(r.ok()) << diagnostics(r);
    EXPECT_EQ(r.report.generatedLevels, 2U);
    auto decoded = pv::decoding::decodePvrTexture(pv::parsing::parsePvrTexture(r.texture->encodedBytes));
    ASSERT_EQ(decoded.mipLevels.size(), 4U);
    EXPECT_EQ(decoded.mipLevels[1].image.pixels, solid(4, 4, blue).rgba8);
    EXPECT_EQ(decoded.mipLevels[3].image.pixels, solid(1, 1, blue).rgba8);
    o.mipPolicy = MldTextureMipPolicy::Regenerate;
    r = MldTexturePreparer::prepare(source, MldPlatform::Dreamcast, o);
    ASSERT_TRUE(r.ok());
    decoded = pv::decoding::decodePvrTexture(pv::parsing::parsePvrTexture(r.texture->encodedBytes));
    EXPECT_EQ(decoded.mipLevels[3].image.pixels, solid(1, 1, red).rgba8);
    EXPECT_EQ(r.report.droppedLevels, 1U);
    o = {};
    o.forceReencode = true;
    r = MldTexturePreparer::prepare(source, MldPlatform::GameCube, o);
    ASSERT_TRUE(r.ok());
    const auto partial = gm::parsing::decodeGvrMipChain(r.texture->encodedBytes);
    EXPECT_TRUE(partial.valid);
    EXPECT_FALSE(partial.completeChain);
    EXPECT_EQ(partial.levels.size(), 2U);
}

TEST(MldTextureTranscoding, RectangleChangesRequireExplicitBaseOnlyResizeOrPadding) {
    const auto source =
        sourceTexture(nativeGvr({solid(8, 4, red), solid(4, 2, blue), solid(2, 1, green), solid(1, 1, yellow)}));
    EXPECT_TRUE(hasCode(MldTexturePreparer::prepare(source, MldPlatform::Dreamcast), "texture.square_mips"));
    MldTexturePreparationOptions o;
    o.mipPolicy = MldTextureMipPolicy::BaseOnly;
    auto r = MldTexturePreparer::prepare(source, MldPlatform::Dreamcast, o);
    ASSERT_TRUE(r.ok());
    EXPECT_EQ(r.texture->dataFormat, 9);
    EXPECT_EQ(r.report.droppedLevels, 3U);
    o.mipPolicy = MldTextureMipPolicy::PreserveAuthored;
    o.width = o.height = 8;
    o.dimensionPolicy = MldTextureDimensionPolicy::ResizeNearest;
    r = MldTexturePreparer::prepare(source, MldPlatform::Dreamcast, o);
    ASSERT_TRUE(r.ok()) << diagnostics(r);
    EXPECT_EQ(r.report.levels[0].height, 8U);
    o.dimensionPolicy = MldTextureDimensionPolicy::PadTransparent;
    r = MldTexturePreparer::prepare(source, MldPlatform::Dreamcast, o);
    ASSERT_TRUE(r.ok());
    EXPECT_EQ(r.texture->rgba8[(7 * 8 + 7) * 4 + 3], 0);
    o.width = o.height = 2;
    EXPECT_FALSE(MldTexturePreparer::prepare(source, MldPlatform::Dreamcast, o).ok());
}

TEST(MldTextureTranscoding, ReportsAlphaQuantizationDitherAndSourcePaletteExpansion) {
    auto source = sourceTexture(gm::encoding::encodeGvr(solid(8, 8, {121, 87, 163, 73})));
    MldTexturePreparationOptions o;
    o.pvr = pvrOptions(pv::model::DataLayout::Twiddled);
    o.alphaPolicy = MldTextureAlphaPolicy::Binary;
    o.alphaThreshold = 100;
    o.dither = MldTextureDither::Ordered4x4;
    auto r = MldTexturePreparer::prepare(source, MldPlatform::Dreamcast, o);
    ASSERT_TRUE(r.ok());
    EXPECT_TRUE(hasCode(r, "texture.alpha_changed"));
    EXPECT_TRUE(hasCode(r, "texture.pixels_changed"));
    EXPECT_GT(r.report.levels[0].changedPixels, 0U);
    o.alphaPolicy = MldTextureAlphaPolicy::Opaque;
    o.pvr->pixelFormat = pv::model::PixelFormat::Argb4444;
    r = MldTexturePreparer::prepare(source, MldPlatform::Dreamcast, o);
    ASSERT_TRUE(r.ok());
    EXPECT_EQ(r.texture->rgba8[3], 255);
    gm::encoding::EncodeOptions indexed;
    indexed.textureFormat = gm::model::TextureFormat::CI4;
    indexed.paletteFormat = gm::model::PaletteFormat::RGB565;
    source = sourceTexture(gm::encoding::encodeGvr(authored(), indexed));
    r = MldTexturePreparer::prepare(source, MldPlatform::Dreamcast);
    ASSERT_TRUE(r.ok());
    EXPECT_FALSE(r.texture->hasInternalPalette);
    EXPECT_TRUE(hasCode(r, "texture.palette_expanded"));
}

TEST(MldTextureTranscoding, VqDummyIsZeroAndSmallestColorIsInCodebookZero) {
    for (const auto quality : {pv::encoding::VqQuality::MedianCut, pv::encoding::VqQuality::MostFrequent}) {
        auto o = pvrOptions(pv::model::DataLayout::VqMipmaps);
        o.vqQuality = quality;
        o.alignVqMipmapsTo32Bytes = false;
        std::vector<pv::model::RgbaImage> levels;
        for (const auto &i : authored())
            levels.push_back({i.width, i.height, i.rgba8});
        auto encoded = pv::encoding::encodePvrTexture(levels, o);
        ASSERT_TRUE(encoded.ok());
        const auto at = encoded.textureDataRange.offset;
        EXPECT_EQ(encoded.bytes[at], 0xe0);
        EXPECT_EQ(encoded.bytes[at + 1], 0xff);
        EXPECT_EQ(encoded.bytes[at + 2048], 0);
        EXPECT_EQ(encoded.mipSourceRanges.back().offset, at);
        encoded.bytes[at + 2048] = 255;
        const auto decoded = pv::decoding::decodePvrTexture(pv::parsing::parsePvrTexture(encoded.bytes));
        ASSERT_EQ(decoded.status, pv::model::ParseStatus::Complete);
        EXPECT_TRUE(decoded.mipLevels.back().codebookDerived);
        EXPECT_EQ(decoded.mipLevels.back().image.pixels, solid(1, 1, yellow).rgba8);
        EXPECT_FALSE(decoded.diagnostics.empty());
    }
}

TEST(MldTextureTranscoding, UnsupportedRequestsReturnNoTextureAndLeaveSourceUnchanged) {
    auto source = sourceTexture(nativeGvr(authored()));
    const auto before = source.encodedBytes;
    MldTexturePreparationOptions o;
    o.pvr = pvrOptions(pv::model::DataLayout::Rectangle);
    EXPECT_FALSE(MldTexturePreparer::prepare(source, MldPlatform::Dreamcast, o).ok());
    o = {};
    o.allowTranscoding = false;
    EXPECT_FALSE(MldTexturePreparer::prepare(source, MldPlatform::Dreamcast, o).ok());
    o = {};
    o.width = 7;
    EXPECT_FALSE(MldTexturePreparer::prepare(source, MldPlatform::Dreamcast, o).ok());
    o = {};
    o.pvr = pvrOptions(static_cast<pv::model::DataLayout>(5));
    o.mipPolicy = MldTextureMipPolicy::BaseOnly;
    EXPECT_FALSE(MldTexturePreparer::prepare(source, MldPlatform::Dreamcast, o).ok());
    EXPECT_EQ(source.encodedBytes, before);
    source.encodedBytes.pop_back();
    EXPECT_FALSE(MldTexturePreparer::prepare(source, MldPlatform::Dreamcast).ok());
}

TEST(MldTextureTranscoding, BothWriterPathsPreserveMipsBindingsAndSourceAndRepeatDeterministically) {
    const auto source = sourceTexture(nativeGvr(authored()));
    const auto doc = textureDocument(source);
    const auto original = MldDocumentWriter::write(doc, {MldPlatform::GameCube, MldWrapper::Raw});
    ASSERT_TRUE(original.ok()) << diagnostics(original);
    const auto imported = MldDocumentImporter::importBytes(original.bytes);
    ASSERT_TRUE(imported.ok()) << diagnostics(imported);
    for (const auto layout : {MldContainerLayout::Automatic, MldContainerLayout::Rebuild}) {
        MldWriteTarget target{MldPlatform::Dreamcast, MldWrapper::Raw, layout};
        const auto result = MldDocumentWriter::write(*imported.document, target, &imported.receipt);
        ASSERT_TRUE(result.ok()) << diagnostics(result);
        ASSERT_EQ(result.textures.size(), 1U);
        const auto checked = MldDocumentImporter::importBytes(result.bytes);
        ASSERT_TRUE(checked.ok()) << diagnostics(checked);
        const auto &t = checked.document->textureArchives.front().textures.front();
        const auto decoded = pv::decoding::decodePvrTexture(pv::parsing::parsePvrTexture(t.encodedBytes));
        ASSERT_EQ(decoded.mipLevels.size(), 4U);
        for (std::size_t i = 0; i < 4; ++i)
            EXPECT_EQ(decoded.mipLevels[i].image.pixels, authored()[i].rgba8);
        EXPECT_EQ(checked.document->textureLists.front().names, std::vector<std::string>({source.name, source.name}));
        EXPECT_EQ(result.bytes, MldDocumentWriter::write(*imported.document, target, &imported.receipt).bytes);
    }
    EXPECT_EQ(imported.document->textureArchives.front().textures.front().encodedBytes, source.encodedBytes);
    const auto preserved =
        MldDocumentWriter::write(*imported.document, {MldPlatform::GameCube, MldWrapper::Raw}, &imported.receipt);
    ASSERT_TRUE(preserved.ok());
    EXPECT_EQ(preserved.bytes, original.bytes);
    EXPECT_TRUE(preserved.textures.front().preservedVerbatim);
}

TEST(MldTextureTranscoding, WriterFailuresAreAtomicAndOverridesArePerTexture) {
    const auto source = sourceTexture(nativeGvr({solid(8, 8, red), solid(4, 4, blue)}));
    const auto d = textureDocument(source);
    auto failed = MldDocumentWriter::write(d, {MldPlatform::Dreamcast, MldWrapper::Raw});
    EXPECT_FALSE(failed.ok());
    EXPECT_TRUE(failed.bytes.empty());
    MldWriteTarget target{MldPlatform::Dreamcast, MldWrapper::Raw};
    target.textureOverrides[MldTextureId{1}].mipPolicy = MldTextureMipPolicy::CompleteMissingTail;
    const auto r = MldDocumentWriter::write(d, target);
    ASSERT_TRUE(r.ok()) << diagnostics(r);
    EXPECT_EQ(r.textures[0].generatedLevels, 2U);
    EXPECT_EQ(d.textureArchives[0].textures[0].encodedBytes, source.encodedBytes);
    target.textureOverrides[MldTextureId{99}] = {};
    failed = MldDocumentWriter::write(d, target);
    EXPECT_FALSE(failed.ok());
    EXPECT_TRUE(failed.bytes.empty());
}

TEST(MldTextureTranscoding, GlobalIndicesChangeByteOrderAndUnknownCompatibleFormatsRemainExact) {
    auto bytes = nativeGvr(authored());
    const std::vector<std::uint8_t> index{'G', 'C', 'I', 'X', 8, 0, 0, 0, 0x12, 0x34, 0x56, 0x78, 0, 0, 0, 0};
    bytes.insert(bytes.begin(), index.begin(), index.end());
    auto source = sourceTexture(bytes);
    const auto converted = MldTexturePreparer::prepare(source, MldPlatform::Dreamcast);
    ASSERT_TRUE(converted.ok()) << diagnostics(converted);
    EXPECT_EQ(converted.texture->globalIndex, 0x12345678U);
    EXPECT_EQ(converted.texture->encodedBytes[8], 0x78);
    EXPECT_EQ(converted.texture->encodedBytes[11], 0x12);
    const auto reverse = MldTexturePreparer::prepare(*converted.texture, MldPlatform::GameCube);
    ASSERT_TRUE(reverse.ok());
    EXPECT_EQ(reverse.texture->encodedBytes[8], 0x12);
    EXPECT_EQ(reverse.texture->encodedBytes[11], 0x78);
    // Ownership inspection does not inherit the browsing parser's dimension
    // heuristic or require a decoder for a compatible unknown pixel layout.
    bytes = nativeGvr({solid(8, 8, red)}, false);
    bytes[11] = 0xfd;
    bytes[12] = bytes[13] = 0xff;
    source = sourceTexture(bytes);
    auto preserved = MldTexturePreparer::prepare(source, MldPlatform::GameCube);
    ASSERT_TRUE(preserved.ok());
    EXPECT_EQ(preserved.texture->encodedBytes, bytes);
    EXPECT_FALSE(MldTexturePreparer::prepare(source, MldPlatform::Dreamcast).ok());
    source.encodedBytes[0] = 'X';
    EXPECT_FALSE(MldTexturePreparer::prepare(source, MldPlatform::GameCube).ok());
}

TEST(MldTextureTranscoding, VqQualityChoicesHandleMoreVectorsThanTheCodebook) {
    auto image = solid(64, 64, red);
    for (std::size_t i = 0; i < image.rgba8.size(); i += 4U) {
        image.rgba8[i] = static_cast<std::uint8_t>(i * 13U + i / 256U);
        image.rgba8[i + 1] = static_cast<std::uint8_t>(i * 29U + i / 16U);
        image.rgba8[i + 2] = static_cast<std::uint8_t>(i * 71U + i / 64U);
    }
    for (const auto quality : {pv::encoding::VqQuality::MedianCut, pv::encoding::VqQuality::MostFrequent}) {
        auto options = pvrOptions(pv::model::DataLayout::VqMipmaps);
        options.generateMipmaps = true;
        options.vqQuality = quality;
        const pv::model::RgbaImage input{image.width, image.height, image.rgba8};
        const auto encoded = pv::encoding::encodePvrTexture(input, options);
        ASSERT_TRUE(encoded.ok());
        const auto decoded = pv::decoding::decodePvrTexture(pv::parsing::parsePvrTexture(encoded.bytes));
        ASSERT_EQ(decoded.status, pv::model::ParseStatus::Complete);
        EXPECT_EQ(decoded.mipLevels.size(), 7U);
        EXPECT_EQ(encoded.bytes, pv::encoding::encodePvrTexture(input, options).bytes);
    }
}

TEST(MldTextureTranscoding, BinaryAlphaAlsoAppliesToGeneratedTailLevels) {
    auto image = solid(8, 8, red);
    for (std::size_t i = 3; i < image.rgba8.size(); i += 4U)
        image.rgba8[i] = i % 8U == 3U ? 0U : 200U;
    const auto source = sourceTexture(gm::encoding::encodeGvr(image));
    MldTexturePreparationOptions options;
    options.mipPolicy = MldTextureMipPolicy::CompleteMissingTail;
    options.alphaPolicy = MldTextureAlphaPolicy::Binary;
    const auto result = MldTexturePreparer::prepare(source, MldPlatform::Dreamcast, options);
    ASSERT_TRUE(result.ok()) << diagnostics(result);
    const auto decoded = pv::decoding::decodePvrTexture(pv::parsing::parsePvrTexture(result.texture->encodedBytes));
    ASSERT_EQ(decoded.mipLevels.size(), 4U);
    for (const auto &level : decoded.mipLevels)
        for (std::size_t i = 3; i < level.image.pixels.size(); i += 4U)
            EXPECT_TRUE(level.image.pixels[i] == 0U || level.image.pixels[i] == 255U);
}

TEST(MldTextureTranscoding, BothWriterPathsCountRetainedArchiveTailInTheNewRecord) {
    const auto image = solid(8, 8, red);
    const pv::model::RgbaImage input{8, 8, image.rgba8};
    const auto encoded = pv::encoding::encodePvrTexture(input, pvrOptions(pv::model::DataLayout::Twiddled));
    ASSERT_TRUE(encoded.ok());
    auto source = sourceTexture(encoded.bytes);
    source.encoding = spice::mld::model::MldTextureEncoding::Pvr;
    source.trailingBlockBytes = {0xa1, 0xb2, 0xc3};
    const auto original = MldDocumentWriter::write(textureDocument(source), {MldPlatform::Dreamcast, MldWrapper::Raw});
    ASSERT_TRUE(original.ok()) << diagnostics(original);
    const auto imported = MldDocumentImporter::importBytes(original.bytes);
    ASSERT_TRUE(imported.ok());
    for (const auto layout : {MldContainerLayout::Automatic, MldContainerLayout::Rebuild}) {
        MldWriteTarget target{MldPlatform::GameCube, MldWrapper::Raw, layout};
        target.textureOptions.gvr = gm::encoding::EncodeOptions{};
        target.textureOptions.gvr->textureFormat = gm::model::TextureFormat::RGB565;
        const auto result = MldDocumentWriter::write(*imported.document, target, &imported.receipt);
        ASSERT_TRUE(result.ok()) << diagnostics(result);
        const auto parsed = spice::mld::parsing::MldParser{}.parseBytes(result.bytes);
        ASSERT_TRUE(parsed.textureArchive);
        const auto &entry = parsed.textureArchive->entries.front();
        EXPECT_EQ(entry.declaredBlockSize, entry.encodedData.size() + source.trailingBlockBytes.size());
    }
}
