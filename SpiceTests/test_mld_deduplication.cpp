#include "SpiceMLD/SpiceMLD.h"
#include "SpiceMLD/Parsing/MldParser.h"
#include "SpiceGvm/SpiceGvm.h"
#include "SpiceRoot/Binary/EndianWriter.h"

#include <algorithm>
#include <gtest/gtest.h>

namespace {
using namespace spice::mld;
using spice::root::Endian;

std::string messages(const auto& result) {
    std::string text;
    for (const auto& diagnostic : result.diagnostics) text += diagnostic.message + "\n";
    return text;
}

std::vector<std::uint8_t> nativeModel(Endian endian, std::uint32_t position = 0x3f812345U) {
    std::vector<std::uint8_t> bytes(60U, 0U);
    std::copy_n("NJCM", 4U, bytes.begin());
    spice::root::EndianSpanWriter writer(bytes, endian);
    writer.write_u32_at(4U, 52U);
    for (unsigned i = 0; i < 9U; ++i) writer.write_u32_at(16U + i * 4U, position + i);
    return bytes;
}

std::shared_ptr<const spice::modeling::MotionDocument> nativeMotion(Endian endian,
    std::uint32_t node = 0U, bool shortEuler = false) {
    std::vector<std::uint8_t> bytes(64U, 0U);
    std::copy_n("NMDM", 4U, bytes.begin());
    spice::root::EndianSpanWriter writer(bytes, endian);
    writer.write_u32_at(4U, 56U);
    writer.write_u32_at(8U, 16U);
    writer.write_u32_at(12U, 67U);
    writer.write_u16_at(16U, 1U);
    writer.write_u16_at(18U, 0x81U);
    writer.write_u32_at(20U, 0x12345678U);
    writer.write_u32_at(24U, 24U);
    writer.write_u32_at(28U, 2U);
    for (unsigned key = 0; key < 2U; ++key) {
        writer.write_u32_at(32U + key * 16U, key ? 61U : 3U);
        for (unsigned i = 0; i < 3U; ++i) writer.write_u32_at(36U + key * 16U + i * 4U, 0x3f123456U + i);
    }
    spice::modeling::MotionDecodeContext context{.targetLayout = {{{node, {}, {}}}},
        .eulerWidth = shortEuler ? spice::modeling::Animation::EulerRecordWidth::Short16
                                : spice::modeling::Animation::EulerRecordWidth::Full32};
    const auto decoded = spice::modeling::MotionDocumentCodec::decode(bytes, context);
    EXPECT_TRUE(decoded.ok());
    return decoded.document;
}

MldTexture image(std::uint64_t id, const char* name, std::uint8_t lastBlue = 255U) {
    std::vector<spice::gvm::model::RgbaImage> levels;
    for (unsigned size : {8U, 4U, 2U, 1U}) {
        spice::gvm::model::RgbaImage level{size, size, {}};
        for (unsigned i = 0; i < size * size; ++i)
            level.rgba8.insert(level.rgba8.end(), {std::uint8_t(size * 21U), 85U,
                size == 1U ? lastBlue : std::uint8_t(17U), 255U});
        levels.push_back(std::move(level));
    }
    return {.id = MldTextureId{id}, .encoding = model::MldTextureEncoding::Gvr, .name = name,
        .encodedBytes = spice::gvm::encoding::encodeGvr(levels)};
}

MldDocument duplicates(bool textures = true) {
    MldDocument document;
    for (std::uint64_t i = 1U; i <= 2U; ++i) {
        const auto model = spice::modeling::ModelDocumentCodec::decode(nativeModel(Endian::Big));
        EXPECT_TRUE(model.ok());
        document.objects.push_back({MldObjectId{i}, model.document,
            textures ? std::optional{MldTextureListId{i + 2U}} : std::nullopt});
        document.motions.push_back({MldMotionId{i}, MldDecodedMotion{spice::modeling::MotionKind::Node,
            {{MldMotionVariantId{i}, nativeMotion(Endian::Big)}}}});
        document.entries.push_back({.id = MldEntryId{i}, .entryId = static_cast<std::uint32_t>(i),
            .functionName = "example", .objectSlots = {MldObjectId{i}, {}, MldObjectId{i}},
            .motionSlots = {MldMotionId{i}, {}, MldMotionId{i}},
            .textureList = textures ? std::optional{MldTextureListId{i}} : std::nullopt});
        document.layout.insert(document.layout.end(), {MldEntryId{i}, MldObjectId{i}, MldMotionId{i}});
    }
    if (textures) {
        document.textureLists = {{MldTextureListId{1}, {"first", "first", ""}},
            {MldTextureListId{2}, {"second", "second", ""}},
            {MldTextureListId{3}, {"first"}}, {MldTextureListId{4}, {"second"}}};
        document.textureArchives = {{MldTextureArchiveId{1}, {image(1, "first"), image(2, "second")}}};
        for (const auto& list : document.textureLists) document.layout.push_back(list.id);
        document.layout.push_back(MldTextureArchiveId{1});
    }
    return document;
}

MldWriteTarget target(bool optimize = true, MldPlatform platform = MldPlatform::GameCube) {
    MldWriteTarget result{platform, MldWrapper::Raw, MldContainerLayout::Rebuild};
    if (optimize) result.deduplication = {true, true, true, true};
    return result;
}

auto parse(const MldDocumentWriteResult& result) {
    return parsing::MldParser{}.parseBytes(result.bytes);
}
} // namespace

TEST(MldDeduplication, DisabledOutputRetainsSeparateResourcesAndExistingAliases) {
    const auto document = duplicates();
    const auto result = MldDocumentWriter::write(document, target(false));
    ASSERT_TRUE(result.ok()) << messages(result);
    const auto parsed = parse(result);
    ASSERT_EQ(parsed.entries.size(), 2U);
    EXPECT_EQ(parsed.objectResources.size(), 2U);
    EXPECT_EQ(parsed.motionResources.size(), 2U);
    ASSERT_TRUE(parsed.textureArchive);
    EXPECT_EQ(parsed.textureArchive->entries.size(), 2U);
    const auto& slots = parsed.entries[0].entry.objectAddresses->values;
    EXPECT_EQ(slots, (std::vector<std::uint32_t>{slots[0], 0U, slots[0]}));
    EXPECT_NE(slots[0], parsed.entries[1].entry.objectAddresses->values[0]);
    EXPECT_TRUE(result.deduplication.objects.empty());
    EXPECT_TRUE(result.deduplication.textures.empty());
}

TEST(MldDeduplication, ConsolidatesPreparedPackagesAndBothNameNamespacesWithoutEditingSource) {
    const auto document = duplicates();
    for (const auto platform : {MldPlatform::GameCube, MldPlatform::Dreamcast}) {
        const auto optimized = MldDocumentWriter::write(document, target(true, platform));
        ASSERT_TRUE(optimized.ok()) << messages(optimized);
        const auto separate = MldDocumentWriter::write(document, target(false, platform));
        ASSERT_TRUE(separate.ok()) << messages(separate);
        EXPECT_LT(optimized.bytes.size(), separate.bytes.size());
        ASSERT_EQ(optimized.deduplication.objects.size(), 1U);
        EXPECT_EQ(optimized.deduplication.objects[0].resource, MldObjectId{2});
        EXPECT_EQ(optimized.deduplication.objects[0].representative, MldObjectId{1});
        ASSERT_EQ(optimized.deduplication.motions.size(), 1U);
        EXPECT_EQ(optimized.deduplication.motions[0].payloadBytes, 64U);
        ASSERT_EQ(optimized.deduplication.textureLists.size(), 1U);
        ASSERT_EQ(optimized.deduplication.textures.size(), 1U);
        EXPECT_EQ(optimized.textures.size(), 2U);
        const auto parsed = parse(optimized);
        EXPECT_EQ(parsed.objectResources.size(), 1U);
        EXPECT_EQ(parsed.motionResources.size(), 1U);
        EXPECT_EQ(parsed.entries[0].entry.texturesPointer, parsed.entries[1].entry.texturesPointer);
        EXPECT_EQ(parsed.entries[0].entry.objectAddresses->values, parsed.entries[1].entry.objectAddresses->values);
        EXPECT_EQ(parsed.entries[0].entry.motionAddresses->values, parsed.entries[1].entry.motionAddresses->values);
        const auto imported = MldDocumentImporter::importBytes(optimized.bytes);
        ASSERT_TRUE(imported.ok()) << messages(imported);
        EXPECT_TRUE(MldTextureResolver::resolveEntryTexture(*imported.document, imported.document->entries[1].id, 1U).resolved());
        EXPECT_TRUE(MldTextureResolver::resolveObjectTexture(*imported.document, imported.document->objects[0].id, 0U).resolved());
        ASSERT_EQ(imported.document->textureArchives[0].textures.size(), 1U);
        const auto& texture = imported.document->textureArchives[0].textures[0];
        if (platform == MldPlatform::GameCube) {
            EXPECT_EQ(texture.encodedBytes, document.textureArchives[0].textures[0].encodedBytes);
            EXPECT_EQ(spice::gvm::parsing::decodeGvrMipChain(texture.encodedBytes).levels.size(), 4U);
        }
        EXPECT_EQ(MldDocumentWriter::write(document, target(true, platform)).bytes, optimized.bytes);
    }
    EXPECT_EQ(document.objects.size(), 2U);
    EXPECT_EQ(document.motions.size(), 2U);
    EXPECT_EQ(document.textureLists[1].names[0], "second");
    EXPECT_EQ(document.textureLists[3].names[0], "second");
    EXPECT_EQ(document.textureArchives[0].textures.size(), 2U);
    EXPECT_NE(document.entries[0].objectSlots, document.entries[1].objectSlots);
}

TEST(MldDeduplication, IndividualOptionsDoNotImplicitlyOptimizeOtherCategories) {
    auto document = duplicates();
    // Equal names bind equal images; remove the extra image to make only the packages redundant.
    document.textureArchives[0].textures.pop_back();
    document.textureLists[1].names = document.textureLists[0].names;
    document.textureLists[3].names = document.textureLists[2].names;
    for (unsigned category = 0; category < 3U; ++category) {
        auto options = target(false);
        options.deduplication.objects = category == 0U;
        options.deduplication.motions = category == 1U;
        options.deduplication.textureLists = category == 2U;
        const auto result = MldDocumentWriter::write(document, options);
        ASSERT_TRUE(result.ok()) << messages(result);
        EXPECT_EQ(result.deduplication.objects.size(), category == 0U ? 1U : 0U);
        EXPECT_EQ(result.deduplication.motions.size(), category == 1U ? 1U : 0U);
        EXPECT_EQ(result.deduplication.textureLists.size(), category == 2U ? 1U : 0U);
        EXPECT_TRUE(result.deduplication.textures.empty());
    }
}

TEST(MldDeduplication, DifferentBindingsSlotOrderAndNativeRecordWordsKeepPackagesSeparate) {
    auto document = duplicates();
    auto options = target();
    options.deduplication.textures = false;
    auto result = MldDocumentWriter::write(document, options);
    ASSERT_TRUE(result.ok()) << messages(result);
    EXPECT_TRUE(result.deduplication.objects.empty());
    EXPECT_TRUE(result.deduplication.textureLists.empty());
    document.textureLists[1].names = {"first", "", "first"};
    document.textureLists[3].names = {"first"};
    document.textureLists[3].nativeRecordWords = {{{0x12345678U, 0x90ABCDEFU}}};
    result = MldDocumentWriter::write(document, options);
    ASSERT_TRUE(result.ok()) << messages(result);
    EXPECT_TRUE(result.deduplication.objects.empty());
    EXPECT_TRUE(result.deduplication.textureLists.empty());
}

TEST(MldDeduplication, ComparesEveryAuthoredMipAndTextureMetadataRatherThanBasePixels) {
    for (unsigned difference = 0; difference < 3U; ++difference) {
        auto document = duplicates();
        auto& second = document.textureArchives[0].textures[1];
        if (difference == 0U) second = image(2U, "second", 0U);
        if (difference == 1U) second.nativeRecordWords[0] = 7U;
        if (difference == 2U) second.globalIndex = 19U;
        const auto result = MldDocumentWriter::write(document, target());
        ASSERT_TRUE(result.ok()) << messages(result);
        EXPECT_TRUE(result.deduplication.textures.empty());
        EXPECT_TRUE(result.deduplication.objects.empty());
    }
}

TEST(MldDeduplication, AmbiguousNamesUnknownCodecsAndOpaqueTextureAttachmentsRemainSeparate) {
    for (unsigned difference = 0; difference < 5U; ++difference) {
        auto document = duplicates();
        auto& textures = document.textureArchives[0].textures;
        if (difference == 0U) textures[1].name = textures[0].name;
        if (difference == 1U) for (auto& texture : textures) texture.trailingBlockBytes = {0xDEU, 0xADU};
        if (difference == 2U) for (auto& texture : textures) texture.nativeRecordWords[1] = 9U;
        if (difference == 3U) for (auto& texture : textures) texture.alignmentPrefixBytes = {0U, 1U};
        if (difference == 4U) for (auto& texture : textures) texture.encodedBytes[11U] = 0xFEU;
        const auto result = MldDocumentWriter::write(document, target());
        ASSERT_TRUE(result.ok()) << messages(result);
        EXPECT_TRUE(result.deduplication.textures.empty());
        ASSERT_TRUE(parse(result).textureArchive);
        EXPECT_EQ(parse(result).textureArchive->entries.size(), 2U);
    }
}

TEST(MldDeduplication, MotionInterpretationSetsMustAgreeRegardlessOfVariantOrderOrDuplicates) {
    auto document = duplicates(false);
    auto& first = std::get<MldDecodedMotion>(document.motions[0].payload);
    auto& second = std::get<MldDecodedMotion>(document.motions[1].payload);
    second.variants[0].document = nativeMotion(Endian::Big, 1U);
    auto result = MldDocumentWriter::write(document, target());
    ASSERT_TRUE(result.ok()) << messages(result);
    EXPECT_TRUE(result.deduplication.motions.empty());
    first.variants.push_back({MldMotionVariantId{3}, second.variants[0].document});
    second.variants.push_back({MldMotionVariantId{4}, first.variants[0].document});
    first.variants.push_back({MldMotionVariantId{5}, first.variants[0].document});
    result = MldDocumentWriter::write(document, target());
    ASSERT_TRUE(result.ok()) << messages(result);
    EXPECT_EQ(result.deduplication.motions.size(), 1U);
    second.variants[0].document = nativeMotion(Endian::Big, 1U, true);
    result = MldDocumentWriter::write(document, target());
    ASSERT_TRUE(result.ok()) << messages(result);
    EXPECT_TRUE(result.deduplication.motions.empty());
}

TEST(MldDeduplication, TargetPreparationCanMergeDifferentSourceEndianWithoutChangingNativeBits) {
    auto document = duplicates(false);
    document.objects[1].payload = spice::modeling::ModelDocumentCodec::decode(nativeModel(Endian::Little)).document;
    std::get<MldDecodedMotion>(document.motions[1].payload).variants[0].document = nativeMotion(Endian::Little);
    const auto result = MldDocumentWriter::write(document, target(true, MldPlatform::Dreamcast));
    ASSERT_TRUE(result.ok()) << messages(result);
    EXPECT_EQ(result.deduplication.objects.size(), 1U);
    EXPECT_EQ(result.deduplication.motions.size(), 1U);
    EXPECT_EQ(parse(result).objectResources.begin()->second.rawBytes, nativeModel(Endian::Little));
}

TEST(MldDeduplication, ReceiptAutomaticModeRebuildsAndDefaultModeStillPreservesSourceBytes) {
    const auto original = MldDocumentWriter::write(duplicates(false), target(false));
    ASSERT_TRUE(original.ok()) << messages(original);
    const auto imported = MldDocumentImporter::importBytes(original.bytes);
    ASSERT_TRUE(imported.ok()) << messages(imported);
    auto options = target(false);
    options.layout = MldContainerLayout::Automatic;
    EXPECT_EQ(MldDocumentWriter::write(*imported.document, options, &imported.receipt).bytes, original.bytes);
    options.deduplication = {true, true, true, true};
    const auto optimized = MldDocumentWriter::write(*imported.document, options, &imported.receipt);
    ASSERT_TRUE(optimized.ok()) << messages(optimized);
    EXPECT_EQ(parse(optimized).objectResources.size(), 1U);
    EXPECT_LT(optimized.bytes.size(), original.bytes.size());
    options.deduplication = {};
    EXPECT_EQ(MldDocumentWriter::write(*imported.document, options, &imported.receipt).bytes, original.bytes);
}

TEST(MldDeduplication, ReplacingOneReimportedSharedAssetLeavesOtherSlotsAndEntriesIndependent) {
    const auto optimized = MldDocumentWriter::write(duplicates(false), target());
    ASSERT_TRUE(optimized.ok()) << messages(optimized);
    auto imported = MldDocumentImporter::importBytes(optimized.bytes);
    ASSERT_TRUE(imported.ok()) << messages(imported);
    auto& document = *imported.document;
    const auto other = document.entries[1].objectSlots;
    const auto changedBytes = nativeModel(Endian::Big, 0x40012345U);
    const auto changed = spice::modeling::ModelDocumentCodec::decode(changedBytes);
    ASSERT_TRUE(changed.ok());
    ASSERT_TRUE(MldContainerEditor::replaceObject(document, document.entries[0].id, 0U,
        {.payload = changed.document}).ok());
    const auto result = MldDocumentWriter::write(document, target(), &imported.receipt);
    ASSERT_TRUE(result.ok()) << messages(result);
    const auto parsed = parse(result);
    EXPECT_EQ(parsed.objectResources.size(), 2U);
    EXPECT_NE(parsed.entries[0].entry.objectAddresses->values[0], parsed.entries[1].entry.objectAddresses->values[0]);
    EXPECT_EQ(parsed.entries[0].entry.objectAddresses->values[2], parsed.entries[1].entry.objectAddresses->values[0]);
    EXPECT_EQ(document.entries[1].objectSlots, other);
    const auto disabled = MldDocumentWriter::write(document, target(false), &imported.receipt);
    ASSERT_TRUE(disabled.ok()) << messages(disabled);
    EXPECT_EQ(parse(disabled).objectResources.size(), 2U);
}

TEST(MldDeduplication, LayoutSelectsFirstRepresentativeAndUnselectedResourcesAreNotCandidates) {
    auto document = duplicates(false);
    std::reverse(document.layout.begin(), document.layout.end());
    auto result = MldDocumentWriter::write(document, target());
    ASSERT_TRUE(result.ok()) << messages(result);
    ASSERT_EQ(result.deduplication.objects.size(), 1U);
    EXPECT_EQ(result.deduplication.objects[0].representative, MldObjectId{2});
    document.entries[0].objectSlots.clear();
    document.entries[0].motionSlots.clear();
    result = MldDocumentWriter::write(document, target());
    ASSERT_TRUE(result.ok()) << messages(result);
    EXPECT_TRUE(result.deduplication.objects.empty());
    EXPECT_TRUE(result.deduplication.motions.empty());
}

TEST(MldDeduplication, PreservationOnlyNativeUnitsAreNotConsolidated) {
    auto options = target();
    options.nativeMode = MldNativeWriteMode::Preserve;
    const auto result = MldDocumentWriter::write(duplicates(false), options);
    ASSERT_TRUE(result.ok()) << messages(result);
    EXPECT_TRUE(result.deduplication.objects.empty());
    EXPECT_TRUE(result.deduplication.motions.empty());
    EXPECT_EQ(parse(result).objectResources.size(), 2U);
}

TEST(MldDeduplication, FailedPreparationReturnsNeitherBytesNorAnAppliedDeduplicationReport) {
    auto document = duplicates();
    // Textures would consolidate first, but an invalid model must abort the whole write.
    document.objects[1].payload = MldOpaquePayload{{'N', 'J', 'C', 'M', 0xFFU}};
    const auto source = document.textureArchives[0].textures[1].encodedBytes;
    const auto result = MldDocumentWriter::write(document, target());
    EXPECT_FALSE(result.ok());
    EXPECT_TRUE(result.bytes.empty());
    EXPECT_TRUE(result.deduplication.textures.empty());
    EXPECT_TRUE(result.deduplication.objects.empty());
    EXPECT_EQ(document.textureArchives[0].textures[1].encodedBytes, source);
    EXPECT_EQ(document.textureLists[1].names[0], "second");
}

TEST(MldDeduplication, DifferingNativeScalarsRemainSeparateWhileCompleteEqualAttachmentsCanShare) {
    for (bool tail : {false, true}) {
        auto document = duplicates(false);
        if (tail) {
            std::vector<std::uint8_t> wrapped(16U, 0U);
            const auto unit = nativeModel(Endian::Big);
            wrapped.insert(wrapped.end(), unit.begin(), unit.end());
            wrapped.insert(wrapped.end(), {0xDEU, 0xADU, 0xBEU, 0xEFU});
            spice::root::EndianSpanWriter writer(wrapped, Endian::Big);
            writer.write_u32_at(0U, 16U);
            writer.write_u32_at(4U, static_cast<std::uint32_t>(wrapped.size()));
            for (auto& object : document.objects) {
                object.payload = MldOpaquePayload{wrapped};
                object.wrapperEndian = Endian::Big;
            }
        } else document.objects[1].payload = spice::modeling::ModelDocumentCodec::decode(
            nativeModel(Endian::Big, 0x3f812346U)).document;
        const auto result = MldDocumentWriter::write(document, target());
        ASSERT_TRUE(result.ok()) << messages(result);
        EXPECT_EQ(result.deduplication.objects.size(), tail ? 1U : 0U);
        EXPECT_EQ(parse(result).objectResources.size(), tail ? 1U : 2U);
        if (tail) {
            EXPECT_NE(messages(result).find("retained opaque attachments"), std::string::npos);
            const auto parsed = parse(result);
            const auto& output = parsed.objectResources.begin()->second.rawBytes;
            EXPECT_EQ(std::vector<std::uint8_t>(output.end() - 4U, output.end()),
                (std::vector<std::uint8_t>{0xDEU, 0xADU, 0xBEU, 0xEFU}));
            std::get<MldOpaquePayload>(document.objects[1].payload).bytes.back() ^= 1U;
            const auto differentTail = MldDocumentWriter::write(document, target());
            ASSERT_TRUE(differentTail.ok()) << messages(differentTail);
            EXPECT_TRUE(differentTail.deduplication.objects.empty());
        }
    }
}

TEST(MldDeduplication, PerTexturePreparationOverridesAreAppliedBeforeComparison) {
    auto document = duplicates();
    auto options = target();
    options.textureOverrides[MldTextureId{2}].mipPolicy = MldTextureMipPolicy::BaseOnly;
    const auto result = MldDocumentWriter::write(document, options);
    ASSERT_TRUE(result.ok()) << messages(result);
    EXPECT_TRUE(result.deduplication.textures.empty());
    EXPECT_TRUE(result.deduplication.objects.empty());
    ASSERT_EQ(result.textures.size(), 2U);
    EXPECT_EQ(result.textures[1].droppedLevels, 3U);
}

TEST(MldDeduplication, AssemblyFailureDiscardsAlreadyDiscoveredAliases) {
    auto document = duplicates();
    document.grounds.push_back({.id = MldGroundId{1}});
    document.entries[1].groundSlots = {MldGroundId{1}};
    document.layout.push_back(MldGroundId{1});
    const auto result = MldDocumentWriter::write(document, target());
    EXPECT_FALSE(result.ok());
    EXPECT_TRUE(result.bytes.empty());
    EXPECT_TRUE(result.deduplication.objects.empty());
    EXPECT_TRUE(result.deduplication.motions.empty());
    EXPECT_TRUE(result.deduplication.textures.empty());
}
