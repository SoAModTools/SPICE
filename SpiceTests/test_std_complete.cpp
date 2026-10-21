#include "../SpiceRoot/Binary/EndianReader.h"
#include "../SpiceRoot/Binary/EndianWriter.h"
#include "../SpiceStd/SpiceStd.h"
#include <algorithm>
#include <gtest/gtest.h>
#include <set>

namespace
{
using namespace spice::stdfile;
using spice::root::Endian;
using spice::root::EndianReader;
using spice::root::EndianSpanWriter;

// Native envelope and source bytes are authored independently of the codecs.
std::vector<std::uint8_t> fixture(std::uint32_t key, std::size_t size, Endian order)
{
    std::vector<std::uint8_t> bytes(0x30U + size);
    EndianSpanWriter w(bytes, order);
    w.write_u16_at(0, 2);
    w.write_u16_at(2, 4);
    w.write_u32_at(12, static_cast<std::uint32_t>(bytes.size() - 16));
    w.write_u16_at(16, static_cast<std::uint16_t>(key));
    w.write_u16_at(18, static_cast<std::uint16_t>(key >> 16));
    w.write_u32_at(24, static_cast<std::uint32_t>(size));
    w.write_u32_at(28, size ? 32 : 0);
    w.write_i16_at(32, -1);
    for (std::size_t i = 0; i < size; ++i)
        bytes[0x30 + i] = static_cast<std::uint8_t>(i * 37 + 19);
    // Only legacy codecs impose these independently established bounds.
    if (key == 0x30003)
    {
        w.write_i16_at(0x30 + 0x138, 0);
        w.write_i16_at(0x30 + 0x13a, 0);
    }
    if (key == 0x3000c)
    {
        w.write_i16_at(0x30 + 0x13c, 0);
        w.write_i16_at(0x30 + 0x13e, 0);
    }
    if (key == 0x3000d)
    {
        w.write_i16_at(0x30 + 0x148, 0);
        w.write_i16_at(0x30 + 0x14a, 0);
    }
    if (key == 0x3001d)
        w.write_i16_at(0x30 + 0x2c, -7);
    return bytes;
}
StdWriteTarget target(Endian order)
{
    return {order == Endian::Big ? StdPlatform::GameCube : StdPlatform::Dreamcast, StdCompression::None};
}
StdEntryPayloadContent &payload(StdDocument &doc)
{
    return std::get<StdEntryTableContent>(doc.content).payloads.front().content;
}
} // namespace

TEST(SpiceStdComplete, CatalogHasEveryDescriptorAndExplicitAliasesNullsAndMarkers)
{
    std::set<std::uint32_t> keys, shapes;
    unsigned fixed = 0, typed = 0;
    for (const auto &d : stdCommandCatalog())
    {
        EXPECT_TRUE(keys.insert(d.combinedType).second);
        fixed += d.hasFixedPayloadSize();
        typed += d.hasTypedPayloadCodec;
        if (d.hasTypedPayloadCodec)
            shapes.insert(d.canonicalKey);
        EXPECT_EQ(findStdCommandDescriptor(d.combinedType), &d);
    }
    EXPECT_EQ(keys.size(), 112U);
    EXPECT_EQ(fixed, 110U);
    EXPECT_EQ(typed, 106U);
    EXPECT_EQ(shapes.size(), 104U);
    EXPECT_EQ(findStdCommandDescriptor(0x30046)->canonicalKey, 0x30002U);
    EXPECT_EQ(findStdCommandDescriptor(0x50000)->canonicalKey, 0x3002aU);
    for (auto key : {0x30007U, 0x30015U, 0x30041U, 0x3004eU})
    {
        const auto *d = findStdCommandDescriptor(key);
        ASSERT_NE(d, nullptr);
        EXPECT_TRUE(d->hasFixedPayloadSize());
        EXPECT_FALSE(d->hasTypedPayloadCodec);
    }
    for (auto key : {0x3005bU, 0x50013U})
        EXPECT_FALSE(findStdCommandDescriptor(key)->hasFixedPayloadSize());
}

TEST(SpiceStdComplete, EveryFixedPayloadRetainsAllSourceBytesInBothOrders)
{
    for (const auto &d : stdCommandCatalog())
    {
        if (!d.hasFixedPayloadSize())
            continue;
        for (auto order : {Endian::Big, Endian::Little})
        {
            SCOPED_TRACE(d.binaryName);
            SCOPED_TRACE(static_cast<int>(order));
            const auto bytes = fixture(d.combinedType, d.loaderPayloadSize, order);
            auto imported = StdDocumentImporter::importBytes(bytes);
            ASSERT_TRUE(imported.ok());
            EXPECT_EQ(std::holds_alternative<StdOpaquePayload>(payload(*imported.document)), !d.hasTypedPayloadCodec);
            const auto written = StdDocumentWriter::write(*imported.document, target(order), &imported.receipt);
            ASSERT_TRUE(written.ok());
            EXPECT_EQ(written.bytes, bytes);
            const auto &sourcePayload = std::get<StdEntryTableContent>(imported.document->content).payloads.front();
            if (sourcePayload.hasPreservationOnlySpans())
            {
                EXPECT_FALSE(StdDocumentWriter::write(*imported.document, target(order)).ok());
                const auto independent = StdDocumentImporter::importBytes(bytes);
                ASSERT_TRUE(independent.ok());
                EXPECT_FALSE(StdDocumentWriter::write(*imported.document, target(order), &independent.receipt).ok());
                auto other = target(order == Endian::Big ? Endian::Little : Endian::Big);
                EXPECT_FALSE(StdDocumentWriter::write(*imported.document, other, &imported.receipt).ok());
            }
            const auto json = StdJsonExporter{}.toJson(imported);
            EXPECT_NE(json.find("\"schemaVersion\": 8"), std::string::npos);
            auto wrong = bytes;
            EndianSpanWriter(wrong, order).write_u32_at(24, d.loaderPayloadSize - 1);
            EXPECT_FALSE(StdDocumentImporter::importBytes(wrong).ok());
        }
    }
}

TEST(SpiceStdComplete, ProfileSensitiveFieldsRetainByteTailsAndRejectReinterpretation)
{
    for (auto profile : {StdReleaseProfile::GameCubeUS, StdReleaseProfile::GameCubeEU, StdReleaseProfile::GameCubeJP,
                         StdReleaseProfile::DreamcastUS, StdReleaseProfile::DreamcastEU, StdReleaseProfile::DreamcastJP,
                         StdReleaseProfile::DreamcastEUDebugOriginal})
    {
        const auto order = byteOrderFor(profile);
        auto bytes = fixture(0x30055, 0x3c, order);
        bytes[0x30 + 0x24] = 0x91;
        bytes[0x30 + 0x25] = 0xe3;
        auto imported = StdDocumentImporter::importBytes(bytes, {.releaseProfile = profile});
        ASSERT_TRUE(imported.ok());
        EXPECT_EQ(imported.receipt.releaseProfile, profile);
        // The field's schema name is retained in its command-specific payload.
        const auto json = StdJsonExporter{}.toJson(imported);
        EXPECT_NE(json.find(isGameCube(profile) ? "\"representation\":\"s16\""
                                                : "\"representation\":\"byte-with-preserved-tail\""),
                  std::string::npos);
        const auto written = StdDocumentWriter::write(*imported.document, target(order), &imported.receipt);
        ASSERT_TRUE(written.ok());
        EXPECT_EQ(written.bytes, bytes);
        auto changedTarget = target(order);
        changedTarget.releaseProfile =
            isGameCube(profile) ? StdReleaseProfile::GameCubeJP : StdReleaseProfile::DreamcastUS;
        if (changedTarget.releaseProfile == profile)
            changedTarget.releaseProfile =
                isGameCube(profile) ? StdReleaseProfile::GameCubeEU : StdReleaseProfile::DreamcastEU;
        EXPECT_FALSE(StdDocumentWriter::write(*imported.document, changedTarget, &imported.receipt).ok());
        auto forged = imported.receipt;
        forged.releaseProfile = changedTarget.releaseProfile;
        EXPECT_FALSE(StdDocumentWriter::write(*imported.document, changedTarget, &forged).ok());
        auto unqualified = StdDocumentImporter::importBytes(bytes);
        ASSERT_TRUE(unqualified.ok());
        EXPECT_NE(StdJsonExporter{}.toJson(unqualified).find("\"representation\":\"preserved\""), std::string::npos);
    }
    EXPECT_FALSE(
        StdDocumentImporter::importBytes(fixture(0x30055, 0x3c, Endian::Big),
                                         {.byteOrder = Endian::Little, .releaseProfile = StdReleaseProfile::GameCubeUS})
            .ok());
}

TEST(SpiceStdComplete, KnownFieldEditsAreLocalizedAndFloatBitsRemainExact)
{
    for (auto order : {Endian::Big, Endian::Little})
    {
        auto bytes = fixture(0x30019, 0x58, order);
        // Independent contract: PUTCOPYMODEL +0x50 is one f32, not raw or f64.
        EndianSpanWriter(bytes, order).write_u32_at(0x30 + 0x50, 0x7fc12345U);
        auto imported = StdDocumentImporter::importBytes(bytes);
        ASSERT_TRUE(imported.ok());
        auto &v = std::get<StdPutCopyModelPayload>(payload(*imported.document));
        EXPECT_EQ(v.renderEffectOperand.bits, 0x7fc12345U);
        v.renderEffectOperand.bits = 0x80000000U;
        auto expected = bytes;
        EndianSpanWriter(expected, order).write_u32_at(0x30 + 0x50, 0x80000000U);
        auto output = StdDocumentWriter::write(*imported.document, target(order), &imported.receipt);
        ASSERT_TRUE(output.ok());
        EXPECT_EQ(output.bytes, expected);
    }
}

TEST(SpiceStdComplete, DescriptorEndCodesRemainDistinctFromContainerTerminator)
{
    for (auto key : {0x3005bU, 0x50013U})
    {
        const auto bytes = fixture(key, 0, Endian::Big);
        auto imported = StdDocumentImporter::importBytes(bytes);
        ASSERT_TRUE(imported.ok());
        const auto &table = std::get<StdEntryTableContent>(imported.document->content);
        ASSERT_EQ(table.records.size(), 1U);
        EXPECT_EQ(table.records[0].combinedType(), key);
        EXPECT_FALSE(table.records[0].payload);
        EXPECT_EQ(table.terminator.negativeLocation, -1);
        const auto output = StdDocumentWriter::write(*imported.document, target(Endian::Big));
        ASSERT_TRUE(output.ok());
        EXPECT_EQ(output.bytes, bytes);
    }
}

TEST(SpiceStdComplete, ConditionalCleanupFlagsRespectIndependentlyQualifiedReleases)
{
    for (auto profile : {StdReleaseProfile::GameCubeUS, StdReleaseProfile::GameCubeEU, StdReleaseProfile::GameCubeJP,
                         StdReleaseProfile::DreamcastUS, StdReleaseProfile::DreamcastEU, StdReleaseProfile::DreamcastJP,
                         StdReleaseProfile::DreamcastEUDebugOriginal})
    {
        for (auto key : {0x30006U, 0x30025U, 0x5000fU})
        {
            const auto *d = findStdCommandDescriptor(key);
            const auto order = byteOrderFor(profile);
            auto bytes = fixture(key, d->loaderPayloadSize, order);
            EndianSpanWriter(bytes, order).write_u16_at(0x30 + 6, 0x91e3U);
            auto imported = StdDocumentImporter::importBytes(bytes, {.releaseProfile = profile});
            ASSERT_TRUE(imported.ok());
            auto &content = payload(*imported.document);
            const StdProfiledHalfword *flags = nullptr;
            if (key == 0x30006)
                flags = &std::get<StdPutitemPayload>(content).cleanupFlags;
            if (key == 0x30025)
                flags = &std::get<StdDraqmaHandPayload>(content).cleanupFlags;
            if (key == 0x5000f)
                flags = &std::get<StdFadeFpPayload>(content).cleanupFlagsOrPreservedWord;
            const bool numeric =
                key == 0x5000f ? profile == StdReleaseProfile::DreamcastUS || profile == StdReleaseProfile::DreamcastEU
                               : profile != StdReleaseProfile::DreamcastJP;
            ASSERT_NE(flags, nullptr);
            EXPECT_EQ(std::holds_alternative<std::uint16_t>(flags->value), numeric);
            if (numeric)
                EXPECT_EQ(std::get<std::uint16_t>(flags->value), 0x91e3U);
            const auto output = StdDocumentWriter::write(*imported.document, target(order), &imported.receipt);
            ASSERT_TRUE(output.ok());
            EXPECT_EQ(output.bytes, bytes);
        }
    }
}

TEST(SpiceStdComplete, FullShadowMaskAndNewSourceFieldsAreEditable)
{
    for (auto order : {Endian::Big, Endian::Little})
    {
        const auto bytes = fixture(0x30054, 0xa8, order);
        auto imported = StdDocumentImporter::importBytes(bytes);
        ASSERT_TRUE(imported.ok());
        auto &shadow = std::get<StdHighShadowPayload>(payload(*imported.document));
        ASSERT_EQ(shadow.nodeEnableBits.size(), 15U);
        shadow.nodeEnableBits[14] = 0xa1b2c3d4U;
        auto expected = bytes;
        EndianSpanWriter(expected, order).write_u32_at(0x30 + 0xa4, 0xa1b2c3d4U);
        const auto output = StdDocumentWriter::write(*imported.document, target(order), &imported.receipt);
        ASSERT_TRUE(output.ok());
        EXPECT_EQ(output.bytes, expected);
    }
}
