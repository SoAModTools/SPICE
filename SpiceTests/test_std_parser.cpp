#include "../Compression/Aklz.h"
#include "../SpiceRoot/Binary/EndianReader.h"
#include "../SpiceRoot/Binary/EndianWriter.h"
#include "../SpiceStd/SpiceStd.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cctype>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <string>
#include <type_traits>

namespace {

using spice::root::Endian;
using spice::root::EndianReader;
using spice::root::EndianSpanWriter;
using namespace spice::stdfile;

std::vector<std::uint8_t> makeActionRows(const Endian endian, const std::uint32_t rowCount = 2U) {
    std::vector<std::uint8_t> bytes(0x10U + rowCount * 0x18U, 0U);
    EndianSpanWriter writer(bytes, endian);
    writer.write_u16_at(0x00U, 0x34U);
    writer.write_u16_at(0x02U, 0x12U);
    writer.write_u32_at(0x04U, 0x10203040U);
    writer.write_u32_at(0x08U, rowCount);
    writer.write_u32_at(0x0cU, 0x50607080U);
    for (std::uint32_t index = 0U; index < rowCount; ++index) {
        const auto offset = 0x10U + index * 0x18U;
        writer.write_i16_at(offset + 0x00U, static_cast<std::int16_t>(10 + index));
        writer.write_i16_at(offset + 0x02U, index == 0U ? 0 : 1);
        writer.write_i16_at(offset + 0x04U, static_cast<std::int16_t>(20 + index));
        writer.write_i16_at(offset + 0x06U, static_cast<std::int16_t>(30 + index));
        writer.write_u32_at(offset + 0x08U, 0x80000000U | index);
        writer.write_i16_at(offset + 0x0cU, static_cast<std::int16_t>(40 + index));
        writer.write_i16_at(offset + 0x0eU, static_cast<std::int16_t>(50 + index));
        writer.write_u32_at(offset + 0x10U, 0x3f800000U + index);
        writer.write_u32_at(offset + 0x14U, 0x40000000U + index);
    }
    return bytes;
}
std::vector<std::uint8_t> makeEntryTable(const Endian endian, const bool typed = true,
    const bool includeGap = false) {
    const std::uint32_t payloadSize = typed ? kStdSystemCameraPayloadSize : 3U;
    const std::uint32_t gapSize = includeGap ? 4U : 0U;
    const std::uint32_t relativePayloadOffset = 0x20U + gapSize;
    std::vector<std::uint8_t> bytes(0x30U + gapSize + payloadSize, 0U);
    EndianSpanWriter writer(bytes, endian);
    writer.write_u16_at(0x00U, 2U);
    writer.write_u16_at(0x02U, 4U);
    writer.write_u32_at(0x04U, 0x11223344U);
    writer.write_u32_at(0x08U, 0x55667788U);
    writer.write_u32_at(0x0cU, static_cast<std::uint32_t>(bytes.size() - 0x10U));
    writer.write_i16_at(0x10U, typed ? 0x2a : 1);
    writer.write_i16_at(0x12U, typed ? 3 : 2);
    writer.write_u32_at(0x14U, 0xabcdef01U);
    writer.write_u32_at(0x18U, payloadSize);
    writer.write_u32_at(0x1cU, relativePayloadOffset);
    writer.write_i16_at(0x20U, -1);
    writer.write_i16_at(0x22U, 7);
    writer.write_u32_at(0x24U, 0x01020304U);
    writer.write_u32_at(0x28U, 0x05060708U);
    writer.write_u32_at(0x2cU, 0x090a0b0cU);
    if (includeGap) {
        bytes[0x30U] = 0xdeU; bytes[0x31U] = 0xadU; bytes[0x32U] = 0xbeU; bytes[0x33U] = 0xefU;
    }
    const auto payloadOffset = 0x10U + relativePayloadOffset;
    if (typed) {
        writer.write_i16_at(payloadOffset + 0x00U, 11);
        writer.write_i16_at(payloadOffset + 0x02U, 12);
        writer.write_i16_at(payloadOffset + 0x04U, 13);
        writer.write_u16_at(payloadOffset + 0x06U, 0x14U);
        for (std::size_t index = 0U; index < 8U; ++index) {
            bytes[payloadOffset + 0x08U + index] = static_cast<std::uint8_t>(0x15U + index);
        }
        writer.write_u32_at(payloadOffset + 0x10U, 0x1d1e1f20U);
        writer.write_u32_at(payloadOffset + 0x14U, 0x21222324U);
        writer.write_i16_at(payloadOffset + 0x18U, 25);
        writer.write_u16_at(payloadOffset + 0x1aU, 26U);
        writer.write_i16_at(payloadOffset + 0x1cU, 27);
        writer.write_i16_at(payloadOffset + 0x1eU, 28);
        writer.write_i16_at(payloadOffset + 0x20U, 29);
        writer.write_i16_at(payloadOffset + 0x22U, 30);
    } else {
        bytes[payloadOffset] = 0xaaU; bytes[payloadOffset + 1U] = 0xbbU; bytes[payloadOffset + 2U] = 0xccU;
    }
    return bytes;
}

std::vector<std::uint8_t> makeTerminatorOnly(const Endian endian) {
    std::vector<std::uint8_t> bytes(0x20U, 0U);
    EndianSpanWriter writer(bytes, endian);
    writer.write_u16_at(0x00U, 1U);
    writer.write_u16_at(0x02U, 4U);
    writer.write_u32_at(0x0cU, 0x10U);
    writer.write_i16_at(0x10U, -1);
    return bytes;
}

std::vector<std::uint8_t> compressed(const std::vector<std::uint8_t>& bytes) {
    auto result = spice::compression::aklz::compress(bytes);
    EXPECT_TRUE(result.ok());
    return result.bytes;
}

bool hasCode(const std::vector<StdDocumentDiagnostic>& diagnostics, const StdDiagnosticCode code) {
    return std::any_of(diagnostics.begin(), diagnostics.end(), [&](const auto& item) { return item.code == code; });
}

std::vector<std::uint8_t> readBytes(const std::filesystem::path& path) {
    std::ifstream input(path, std::ios::binary);
    return { std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>() };
}

StdPlatform platformFor(const Endian endian) {
    return endian == Endian::Little ? StdPlatform::Dreamcast : StdPlatform::GameCube;
}

StdHandledPayloadPrefix samplePrefix() {
    return StdHandledPayloadPrefix{ -11, 2, 13, 0xa001U };
}

template <std::size_t Size>
std::array<StdFloat32, Size> sampleFloats(const std::uint32_t base) {
    std::array<StdFloat32, Size> values{};
    for (std::size_t index = 0U; index < Size; ++index) values[index].bits = base + static_cast<std::uint32_t>(index);
    return values;
}

std::array<StdModelTimelineEntry, 64U> sampleTimeline(const std::int16_t base) {
    std::array<StdModelTimelineEntry, 64U> values{};
    for (std::size_t index = 0U; index < values.size(); ++index) {
        values[index] = StdModelTimelineEntry{
            static_cast<std::int16_t>(base + static_cast<std::int16_t>(index)),
            static_cast<std::int16_t>(index < 4U ? index + 1U : 0U),
        };
    }
    return values;
}

StdEntryPayloadContent samplePayload(const std::uint32_t combinedType) {
    if (combinedType == kStdSparcCombinedType) {
        StdSparcPayload value{};
        value.common = samplePrefix();
        value.mldFilenameKey = 5100000U;
        value.preserved0c = {0xf2U,0xffU,0x0fU,0U};
        value.childMetadataRaw = 0x16171819U;
        value.sparcDelayTicks = -17;
        value.effectLifetimeTicks = 19;
        value.anchorParameterRaw = 21;
        value.childParameterS16 = -22;
        value.positionOrOffset = sampleFloats<3U>(0x3f800000U);
        value.velocityVector = sampleFloats<3U>(0x40000000U);
        value.spawnCount = 31;
        value.randomRange = 32;
        value.spawnMode = 33;
        value.raw3a = -34;
        value.childDivisorOrParameter.bits = 0x40400000U;
        value.childParameters40 = sampleFloats<2U>(0x40800000U);
        value.vectorMultipliers = sampleFloats<3U>(0x40a00000U);
        value.secondaryVector = sampleFloats<3U>(0x40c00000U);
        for (std::size_t index = 0U; index < value.selectorSequence.size(); ++index) {
            value.selectorSequence[index] = StdSparcSequenceEntry{
                static_cast<std::int16_t>(static_cast<int>(index) - 8),
                static_cast<std::int16_t>(index < 4U ? index + 1U : 0U),
            };
        }
        value.sequenceFirstRaw = -35;
        value.sequenceLastRaw = 36;
        return value;
    }
    if (combinedType == kStdPutModelCombinedType) {
        StdPutModelPayload value{};
        value.common = samplePrefix();
        value.mldResourceId = 5100000U;
        value.reserved0c.fill(0x91U);
        value.modelFlags = 0x2c8020d4U;
        value.activationFrame = 5;
        value.fadeOutStartFrame = 80;
        value.fadeInStartFrame = 2;
        value.fadeInFrames = 3;
        value.fadeOutFrames = 4;
        value.anchorNodeIndex = 17U;
        value.initialPosition = sampleFloats<3U>(0x3f000000U);
        value.initialEulerDegrees = sampleFloats<3U>(0x40000000U);
        value.modelTimeline = sampleTimeline(10);
        value.timelineRepeatFirst = 1;
        value.timelineRepeatLast = 3;
        value.positionDeltaPerTick = sampleFloats<3U>(0x40400000U);
        value.eulerDeltaDegreesPerTick = sampleFloats<3U>(0x40800000U);
        value.scaleDeltaA = sampleFloats<3U>(0x40a00000U);
        value.scaleDeltaAStartFrame = 8;
        value.scaleDeltaATicks = 9;
        value.initialScale = sampleFloats<3U>(0x40c00000U);
        value.scaleDeltaB = sampleFloats<3U>(0x40e00000U);
        value.scaleDeltaBStartFrame = 10;
        value.scaleDeltaBTicks = 11;
        value.textureStripSelectorA = -12;
        value.textureStripSelectorB = 13;
        value.motionFrameDelta.bits = 0x3f800001U;
        value.eulerDeltaStartFrame = 14;
        value.eulerDeltaEndFrame = 15;
        value.fallbackRenderParam = 3;
        value.positionDeltaStartFrame = 16;
        value.positionDeltaEndFrame = 17;
        value.rawTail192 = { 0x89U, 0x7bU };
        return value;
    }
    if (combinedType == kStdSetCommandCombinedType) {
        StdSetCommandPayload value{};
        value.common = samplePrefix();
        value.reserved08.fill(0x81U);
        value.behaviorFlags = 0x10000400U;
        value.preApplicationCountdown = 12;
        value.pendingTargetCommandOrStateCode = -13;
        value.reserved18.fill(0x82U);
        return value;
    }
    if (combinedType == kStdMotionPauseCombinedType) {
        StdMotionPausePayload value{};
        value.common = samplePrefix();
        value.reserved08.fill(0x92U);
        value.pauseFlags = 0x80000001U;
        value.pauseStartFrame = -4;
        value.pauseEndFrame = 73;
        return value;
    }
    if (combinedType == kStdCollisionBoxCombinedType) {
        StdCollisionBoxPayload value{};
        value.common = samplePrefix();
        value.reserved08.fill(0x83U);
        value.modeFlags = 0x410U;
        value.startFrame = -4;
        value.endFrameOrLifetime = 20;
        value.modelNodeOrdinal = 9U;
        value.reserved1a = 0x8485U;
        value.positionVector = sampleFloats<3U>(0x3f000000U);
        value.velocityVector = sampleFloats<3U>(0x3f400000U);
        value.collisionFlags = 0x0000fc00U;
        return value;
    }
    if (combinedType == kStdMoveModelCombinedType) {
        StdMoveModelPayload value{};
        value.common = samplePrefix();
        value.mldResourceId = 1002105U;
        value.reserved0c.fill(0x93U);
        value.modelFlags = 0x2c802205U;
        value.conditionFlags = 0xb000U;
        value.activationFrame = 14;
        value.fadeOutStartFrame = 50;
        value.fadeInStartFrame = 3;
        value.fadeInFrames = 4;
        value.fadeOutFrames = 5;
        value.anchorNodeIndex = 85U;
        value.reserved22 = { 0x94U, 0x95U };
        value.initialPosition = sampleFloats<3U>(0x41000000U);
        value.initialEulerDegrees = sampleFloats<3U>(0x41200000U);
        value.modelTimeline = sampleTimeline(20);
        value.timelineRepeatFirst = 0;
        value.timelineRepeatLast = 2;
        value.positionDeltaPerTick = sampleFloats<3U>(0x41400000U);
        value.eulerDeltaDegreesPerTick = sampleFloats<3U>(0x41600000U);
        value.scaleDelta = sampleFloats<3U>(0x41800000U);
        value.scaleDeltaStartFrame = 16;
        value.scaleDeltaTicks = 10;
        value.initialScale = sampleFloats<3U>(0x41a00000U);
        value.textureStripSelectorA = -5;
        value.textureStripSelectorB = 5;
        value.motionFrameDelta.bits = 0x3fc00001U;
        value.eulerDeltaStartFrame = 21;
        value.eulerDeltaEndFrame = 42;
        value.fallbackRenderParam = 6;
        value.reserved182 = { 0x96U, 0x97U };
        value.alternateChildVector = sampleFloats<3U>(0x41c00000U);
        value.alternateChildYAcceleration.bits = 0x3ca3d70aU;
        value.alternateChildFadeFrames = 3;
        value.alternateChildFadeStartFrame = 4;
        value.conditionalEffectStartFrame = 25;
        value.conditionalEffectEndFrame = 70;
        value.conditionalEffectInterval = 2;
        value.conditionalChildFadeFrames = 15;
        return value;
    }
    if (combinedType == kStdHitWeaponCombinedType) {
        StdHitWeaponPayload value{};
        value.common = samplePrefix();
        value.raw08 = 9901000U;
        value.reserved0c.fill(0x98U);
        value.modelFlags = 0x08002052U;
        value.activationFrame = 13;
        value.pathStartFrame = 0;
        value.pathDurationFrames = 31;
        value.fadeInStartFrame = 1;
        value.fadeInFrames = 2;
        value.fadeOutFrames = 3;
        value.anchorNodeIndex = 19U;
        value.reserved22 = { 0x99U, 0x9aU };
        value.pathEndpointOffset = sampleFloats<3U>(0x41e00000U);
        value.initialEulerDegrees = sampleFloats<3U>(0x42000000U);
        value.initialScale = sampleFloats<3U>(0x42200000U);
        value.modelTimeline = sampleTimeline(30);
        value.timelineRepeatFirst = 1;
        value.timelineRepeatLast = 3;
        value.pathAngleDeltaDegreesPerTick.bits = 0xc14198e0U;
        value.eulerDeltaDegreesPerTick = sampleFloats<3U>(0x42400000U);
        value.raw15c.bits = 0x3ecccc84U;
        value.textureStripSelectorA = -10;
        value.textureStripSelectorB = 10;
        value.motionFrameDelta.bits = 0x3f000001U;
        value.eulerDeltaStartFrame = 6;
        value.eulerDeltaEndFrame = 7;
        value.childEffectInterval = 1;
        value.childEffectFadeFrames = 20;
        value.fallbackRenderParam = 2;
        value.targetStateFlagMode = 2;
        return value;
    }
    if (combinedType == kStdPointLightCombinedType) {
        StdPointLightPayload value{};
        value.common = samplePrefix();
        value.raw08 = 1500832U;
        value.reserved0c.fill(0x9bU);
        value.lightFlags = 0x0c000004U;
        value.activationFrame = 8;
        value.fadeOutStartFrame = 90;
        value.fadeInFrames = 5;
        value.fadeOutFrames = 10;
        value.anchorNodeIndex = 56U;
        value.reserved1e = { 0x9cU, 0x9dU };
        value.position = sampleFloats<3U>(0x42600000U);
        value.lightSlot = 3;
        value.reserved2e = { 0x9eU, 0x9fU };
        value.rgb = sampleFloats<3U>(0x42800000U);
        value.attenuationParameterA.bits = 0x41f0cc68U;
        value.attenuationParameterB.bits = 0x4258662aU;
        value.rgbWave = StdPointLightWave{ 3, 35, StdFloat32{ 0x3f800001U }, 30, 9 };
        value.attenuationWave = StdPointLightWave{ 5, 40, StdFloat32{ 0x40000001U }, 40, 10 };
        value.enablePulseInterval = 12;
        value.reserved5e = { 0xa0U, 0xa1U };
        value.attenuationARamp = StdPointLightRamp{ StdFloat32{ 0x3f000001U }, 5, 13 };
        value.attenuationBRamp = StdPointLightRamp{ StdFloat32{ 0x3f800001U }, 10, 20 };
        return value;
    }
    if (combinedType == kStdSystemCameraCombinedType) {
        StdSystemCameraPayload value{};
        value.common = samplePrefix();
        value.reserved08.fill(0x86U);
        value.cameraBehaviorFlags = 0x80000001U;
        value.cameraModeParameter.bits = 0x7fc01234U;
        value.startFrame = -7;
        value.reserved1a = 0x8788U;
        value.endFrame = 45;
        value.holdFrameCount = 6;
        value.stepFrameCount = 7;
        value.requestedMode = 8;
        return value;
    }
    if (combinedType == kStdEffectWaitCombinedType) {
        StdEffectWaitPayload value{};
        value.primaryActionKey = -1;
        value.routeOrScopeRaw = 2;
        value.secondaryActionKey = 3;
        value.flagsRaw = 0x8000U;
        value.reserved08.fill(0x89U);
        value.waitValueRaw = 10;
        value.reserved12 = 0x8a8bU;
        return value;
    }
    StdSeRequestPayload value{};
    value.common = samplePrefix();
    value.reserved08.fill(0x8cU);
    value.requestFlags = 0x8001U;
    value.reserved14.fill(0x8dU);
    value.requestMode = 6;
    value.playAtFrameOrDelay = 11;
    value.mode4Timeout = 12;
    value.soundBankGroupRaw = static_cast<std::int16_t>(0x7ff3U);
    value.primaryCueSelector = 14;
    value.outputSlotAgeOrLifetime = 15;
    value.alternateCueSelector1 = 16;
    value.alternateCueSelector2 = 17;
    value.trailingRaw28 = 0x8e8f9091U;
    return value;
}

StdDocument sampleTypedDocument(const std::uint32_t combinedType) {
    StdEntryTableContent table{};
    table.records.push_back(StdEntryRecord{
        .id = StdEntryRecordId{ 1U },
        .locationCode = static_cast<std::int16_t>(combinedType & 0xffffU),
        .opcode = static_cast<std::int16_t>(combinedType >> 16U),
        .raw04 = 0x12345678U,
        .payload = StdEntryPayloadId{ 1U },
    });
    table.terminator = StdEntryTerminator{ .id = StdEntryTerminatorId{ 1U }, .negativeLocation = -1 };
    table.payloads.push_back(StdEntryPayload{ StdEntryPayloadId{ 1U }, samplePayload(combinedType) });
    table.payloadLayout.push_back(StdEntryPayloadId{ 1U });
    return StdDocument{ std::move(table) };
}

std::vector<std::uint8_t> makeKnownPayloadMissing(const Endian endian) {
    std::vector<std::uint8_t> bytes(0x30U, 0U);
    EndianSpanWriter writer(bytes, endian);
    writer.write_u16_at(0x00U, 2U);
    writer.write_u16_at(0x02U, 4U);
    writer.write_u32_at(0x0cU, 0x20U);
    writer.write_i16_at(0x10U, 0x2a);
    writer.write_i16_at(0x12U, 3);
    writer.write_i16_at(0x20U, -1);
    return bytes;
}

std::vector<std::uint8_t> makeKnownOpaquePayload(
    const Endian endian, const std::uint32_t combinedType, const std::uint32_t payloadSize) {
    std::vector<std::uint8_t> bytes(0x30U + payloadSize, 0U);
    EndianSpanWriter writer(bytes, endian);
    writer.write_u16_at(0x00U, 2U);
    writer.write_u16_at(0x02U, 4U);
    writer.write_u32_at(0x0cU, static_cast<std::uint32_t>(bytes.size() - 0x10U));
    writer.write_i16_at(0x10U, static_cast<std::int16_t>(combinedType & 0xffffU));
    writer.write_i16_at(0x12U, static_cast<std::int16_t>(combinedType >> 16U));
    writer.write_u32_at(0x18U, payloadSize);
    writer.write_u32_at(0x1cU, 0x20U);
    writer.write_i16_at(0x20U, -1);
    for (std::size_t index = 0U; index < payloadSize; ++index) {
        bytes[0x30U + index] = static_cast<std::uint8_t>((index * 37U + 11U) & 0xffU);
    }
    return bytes;
}


// Build an independently bounded synthetic native source before exercising
// editable, preservation-bearing payloads. This is fixture setup, not a public
// receipt bypass: negative receipt tests use the production writer directly.
StdDocumentWriteResult writeSyntheticSource(const StdDocument& document, const StdWriteTarget& target) {
    const auto& table=std::get<StdEntryTableContent>(document.content);
    const auto* descriptor=findStdCommandDescriptor(table.records.front().combinedType());
    const auto native=makeKnownOpaquePayload(byteOrderFor(target.platform),descriptor->combinedType,descriptor->loaderPayloadSize);
    auto imported=StdDocumentImporter::importBytes(native);
    EXPECT_TRUE(imported.ok());
    if(!imported.ok()) return {};
    auto editable=document;
    editable.sourceIdentity=imported.document->sourceIdentity;
    return StdDocumentWriter::write(editable,target,&imported.receipt);
}

} // namespace

TEST(SpiceStdDocumentImporter, EquivalentActionRowsAcrossEndianAndCompression) {
    std::optional<StdDocument> expected{};
    for (const auto endian : { Endian::Little, Endian::Big }) {
        const auto raw = makeActionRows(endian);
        for (const auto& bytes : { raw, compressed(raw) }) {
            const auto imported = StdDocumentImporter::importBytes(bytes);
            ASSERT_TRUE(imported.ok());
            EXPECT_EQ(imported.receipt.byteOrder, endian);
            ASSERT_TRUE(std::holds_alternative<StdActionRowsContent>(imported.document->content));
            if (!expected.has_value()) expected = imported.document;
            else EXPECT_EQ(*imported.document, *expected);
        }
    }
}

TEST(SpiceStdDocumentImporter, EquivalentTypedEntryTablesAcrossEndianAndCompression) {
    std::optional<StdDocument> expected{};
    for (const auto endian : { Endian::Little, Endian::Big }) {
        const auto raw = makeEntryTable(endian);
        for (const auto& bytes : { raw, compressed(raw) }) {
            const auto imported = StdDocumentImporter::importBytes(bytes);
            ASSERT_TRUE(imported.ok());
            const auto& table = std::get<StdEntryTableContent>(imported.document->content);
            ASSERT_EQ(table.records.size(), 1U);
            ASSERT_EQ(table.payloads.size(), 1U);
            EXPECT_TRUE(std::holds_alternative<StdSystemCameraPayload>(table.payloads[0].content));
            if (!expected.has_value()) expected = imported.document;
            else EXPECT_EQ(*imported.document, *expected);
        }
    }
}

TEST(SpiceStdDocumentImporter, AllResearchBackedPayloadsRoundTripAcrossEncodings) {
    const std::array combinedTypes{
        kStdSparcCombinedType,
        kStdPutModelCombinedType,
        kStdSetCommandCombinedType,
        kStdMotionPauseCombinedType,
        kStdCollisionBoxCombinedType,
        kStdMoveModelCombinedType,
        kStdHitWeaponCombinedType,
        kStdPointLightCombinedType,
        kStdSystemCameraCombinedType,
        kStdEffectWaitCombinedType,
        kStdSeRequestCombinedType,
    };
    for (const auto combinedType : combinedTypes) {
        const auto expected = sampleTypedDocument(combinedType);
        for (const auto endian : { Endian::Little, Endian::Big }) {
            for (const auto compression : { StdCompression::None, StdCompression::Aklz }) {
                const auto written = writeSyntheticSource(expected,
                    { platformFor(endian), compression });
                ASSERT_TRUE(written.ok()) << std::hex << combinedType;
                const auto imported = StdDocumentImporter::importBytes(written.bytes);
                ASSERT_TRUE(imported.ok()) << std::hex << combinedType;
                EXPECT_EQ(*imported.document, expected) << std::hex << combinedType;
            }
        }
    }
}

TEST(SpiceStdDocumentImporter, KnownPayloadContractsRejectMissingAndWrongSize) {
    const auto missing = StdDocumentImporter::importBytes(makeKnownPayloadMissing(Endian::Big));
    ASSERT_FALSE(missing.ok());
    EXPECT_TRUE(hasCode(missing.diagnostics, StdDiagnosticCode::KnownPayloadMissing));

    auto wrongSize = makeEntryTable(Endian::Big);
    EndianSpanWriter(wrongSize, Endian::Big).write_u32_at(0x18U, kStdSystemCameraPayloadSize - 1U);
    const auto rejected = StdDocumentImporter::importBytes(wrongSize);
    EXPECT_FALSE(rejected.ok());
    EXPECT_TRUE(hasCode(rejected.diagnostics, StdDiagnosticCode::KnownPayloadSizeMismatch));

    const auto putModelWrongSize = StdDocumentImporter::importBytes(
        makeKnownOpaquePayload(Endian::Big, kStdPutModelCombinedType, kStdPutModelPayloadSize - 1U));
    EXPECT_FALSE(putModelWrongSize.ok());
    EXPECT_TRUE(hasCode(putModelWrongSize.diagnostics, StdDiagnosticCode::KnownPayloadSizeMismatch));
}

TEST(SpiceStdDocumentImporter, StructuredRawSpansRequireNativeReceiptAndByteOrder) {
    for(const auto key:{kStdPutModelCombinedType,kStdMotionPauseCombinedType,kStdMoveModelCombinedType,
        kStdHitWeaponCombinedType,kStdPointLightCombinedType,kStdSparcCombinedType}) {
        const auto expected=sampleTypedDocument(key);
        EXPECT_TRUE(expected.hasOpaqueContent());
        EXPECT_FALSE(StdDocumentWriter::write(expected,{StdPlatform::Dreamcast,StdCompression::None}).ok());
        const auto source=writeSyntheticSource(expected,{StdPlatform::Dreamcast,StdCompression::None});
        ASSERT_TRUE(source.ok());
        const auto imported=StdDocumentImporter::importBytes(source.bytes);ASSERT_TRUE(imported.ok());
        EXPECT_EQ(*imported.document,expected);
        EXPECT_TRUE(StdDocumentWriter::write(*imported.document,{StdPlatform::Dreamcast,StdCompression::None},&imported.receipt).ok());
        EXPECT_FALSE(StdDocumentWriter::write(*imported.document,{StdPlatform::GameCube,StdCompression::None},&imported.receipt).ok());
    }
}

TEST(SpiceStdDocumentWriter, PreservesPutModelRawTailAcrossByteOrders) {
    const auto document = sampleTypedDocument(kStdPutModelCombinedType);
    for (const auto platform : { StdPlatform::Dreamcast, StdPlatform::GameCube }) {
        const auto written = writeSyntheticSource(
            document, { platform, StdCompression::None });
        ASSERT_TRUE(written.ok());
        ASSERT_GE(written.bytes.size(), 0x30U + kStdPutModelPayloadSize);
        EXPECT_EQ(written.bytes[0x30U + 0x192U], 0x89U);
        EXPECT_EQ(written.bytes[0x30U + 0x193U], 0x7bU);
        const EndianReader reader(written.bytes, byteOrderFor(platform));
        EXPECT_EQ(reader.read_u32(0x30U + 0x08U), 5100000U);
    }
}

TEST(SpiceStdDocumentWriter, DoesNotSerializeMotionPauseRuntimeFlag) {
    auto document = sampleTypedDocument(kStdMotionPauseCombinedType);
    auto& payload = std::get<StdMotionPausePayload>(
        std::get<StdEntryTableContent>(document.content).payloads[0].content);
    payload.common.commandFlags = 0U;
    const auto written = writeSyntheticSource(
        document, { StdPlatform::Dreamcast, StdCompression::None });
    ASSERT_TRUE(written.ok());
    EXPECT_EQ(EndianReader(written.bytes, Endian::Little).read_u16(0x30U + 0x06U), 0U);
}

TEST(SpiceStdDocumentImporter, UnrecognizedRowsRemainEditableWithWarning) {
    auto bytes = makeActionRows(Endian::Little, 1U);
    EndianSpanWriter(bytes, Endian::Little).write_i16_at(0x12U, 9);
    const auto imported = StdDocumentImporter::importBytes(bytes);
    ASSERT_TRUE(imported.ok());
    EXPECT_TRUE(hasCode(imported.diagnostics, StdDiagnosticCode::UnrecognizedActionRowType));
    const auto& row = std::get<StdActionRowsContent>(imported.document->content).rows[0];
    EXPECT_TRUE(std::holds_alternative<StdUnrecognizedActionRowFields>(row.fields));
    EXPECT_EQ(row.rowType(), 9);
    const auto written = StdDocumentWriter::write(
        *imported.document, { StdPlatform::GameCube, StdCompression::None });
    ASSERT_TRUE(written.ok());
    const auto reparsed = StdDocumentImporter::importBytes(written.bytes);
    ASSERT_TRUE(reparsed.ok());
    EXPECT_EQ(*reparsed.document, *imported.document);
}

TEST(SpiceStdDocumentImporter, RejectsSerializedLoaderGeneratedActionTerminator) {
    auto bytes = makeActionRows(Endian::Little, 1U);
    EndianSpanWriter(bytes, Endian::Little).write_i16_at(0x12U, 3);
    const auto imported = StdDocumentImporter::importBytes(bytes, { .byteOrder = Endian::Little });
    EXPECT_FALSE(imported.ok());
    EXPECT_TRUE(hasCode(imported.diagnostics, StdDiagnosticCode::MalformedActionRows));
}

TEST(SpiceStdDocumentImporter, MisalignedTypedPayloadWarnsWithoutInventingPadding) {
    auto bytes = makeEntryTable(Endian::Little);
    bytes.insert(bytes.begin() + 0x30, 0x7fU);
    EndianSpanWriter writer(bytes, Endian::Little);
    writer.write_u32_at(0x0cU, static_cast<std::uint32_t>(bytes.size() - 0x10U));
    writer.write_u32_at(0x1cU, 0x21U);
    const auto imported = StdDocumentImporter::importBytes(bytes);
    ASSERT_TRUE(imported.ok());
    EXPECT_TRUE(hasCode(imported.diagnostics, StdDiagnosticCode::KnownPayloadMisaligned));
    const auto validated = StdDocumentValidator::validate(*imported.document,
        { StdPlatform::Dreamcast, StdCompression::None }, &imported.receipt);
    EXPECT_TRUE(validated.ok());
    EXPECT_TRUE(hasCode(validated.diagnostics, StdDiagnosticCode::KnownPayloadMisaligned));
    const auto written = StdDocumentWriter::write(*imported.document,
        { StdPlatform::Dreamcast, StdCompression::None }, &imported.receipt);
    ASSERT_TRUE(written.ok());
    EXPECT_EQ(written.bytes, bytes);
}

TEST(SpiceStdDocumentImporter, AuthoritativeByteOrderDoesNotRetry) {
    const auto bytes = makeActionRows(Endian::Little);
    const auto correct = StdDocumentImporter::importBytes(bytes, { .byteOrder = Endian::Little });
    ASSERT_TRUE(correct.ok());
    EXPECT_EQ(correct.receipt.byteOrderSelection, StdByteOrderSelection::CallerSpecified);
    const auto wrong = StdDocumentImporter::importBytes(bytes, { .byteOrder = Endian::Big });
    ASSERT_TRUE(wrong.ok());
    EXPECT_TRUE(std::holds_alternative<StdOpaqueContent>(wrong.document->content));
    EXPECT_EQ(wrong.receipt.byteOrder, Endian::Big);

    std::vector<std::uint8_t> malformedBytes(0x10U, 0U);
    const auto malformed = StdDocumentImporter::importBytes(malformedBytes, { .byteOrder = Endian::Little });
    EXPECT_FALSE(malformed.ok());
    EXPECT_TRUE(hasCode(malformed.diagnostics, StdDiagnosticCode::MalformedActionRows));
}

TEST(SpiceStdDocumentImporter, DistinguishesMalformedUnknownAndAmbiguousInputs) {
    std::vector<std::uint8_t> zeroRows(0x10U, 0U);
    const auto malformed = StdDocumentImporter::importBytes(zeroRows, { .byteOrder = Endian::Little });
    EXPECT_FALSE(malformed.ok());
    EXPECT_TRUE(hasCode(malformed.diagnostics, StdDiagnosticCode::MalformedActionRows));

    const std::vector<std::uint8_t> unknown{ 1U, 2U, 3U, 4U, 5U };
    const auto undetectable = StdDocumentImporter::importBytes(unknown);
    EXPECT_FALSE(undetectable.ok());
    EXPECT_TRUE(hasCode(undetectable.diagnostics, StdDiagnosticCode::ByteOrderUndetectable));
    const auto preserved = StdDocumentImporter::importBytes(unknown, { .byteOrder = Endian::Big });
    ASSERT_TRUE(preserved.ok());
    EXPECT_TRUE(std::holds_alternative<StdOpaqueContent>(preserved.document->content));

    auto ambiguous = makeActionRows(Endian::Little, 1U);
    EndianSpanWriter writer(ambiguous, Endian::Little);
    writer.write_u16_at(0x00U, 1U);
    writer.write_u16_at(0x02U, 4U);
    writer.write_u32_at(0x08U, 1U);
    writer.write_u32_at(0x0cU, 0x18U);
    writer.write_i16_at(0x10U, -1);
    const auto ambiguousResult = StdDocumentImporter::importBytes(ambiguous, { .byteOrder = Endian::Little });
    EXPECT_FALSE(ambiguousResult.ok());
    EXPECT_TRUE(hasCode(ambiguousResult.diagnostics, StdDiagnosticCode::LayoutAmbiguous));
}

TEST(SpiceStdDocumentImporter, AcceptsTerminatorOnlyEntryTable) {
    const auto imported = StdDocumentImporter::importBytes(makeTerminatorOnly(Endian::Big));
    ASSERT_TRUE(imported.ok());
    const auto& table = std::get<StdEntryTableContent>(imported.document->content);
    EXPECT_TRUE(table.records.empty());
    EXPECT_EQ(table.terminator.negativeLocation, -1);
    const auto written = StdDocumentWriter::write(*imported.document,
        { StdPlatform::GameCube, StdCompression::None });
    ASSERT_TRUE(written.ok());
    EXPECT_EQ(written.bytes, makeTerminatorOnly(Endian::Big));
}

TEST(SpiceStdDocumentWriter, ActionRowEditsSurviveAllTargets) {
    auto imported = StdDocumentImporter::importBytes(makeActionRows(Endian::Little));
    ASSERT_TRUE(imported.ok());
    auto& rows = std::get<StdActionRowsContent>(imported.document->content);
    const auto& neutral = std::get<StdType0ActionRowFields>(rows.rows[0].fields);
    EXPECT_EQ(neutral.verticalExtentOverrideCode, 50);
    EXPECT_EQ(neutral.defaultPlanarMovementStep.bits, 0x3f800000U);
    EXPECT_EQ(neutral.turningStepOrThreshold.bits, 0x40000000U);
    std::get<StdType0ActionRowFields>(rows.rows[0].fields).raw08 = 0x89abcdefU;
    std::get<StdMotionActionRowFields>(rows.rows[1].fields).motionFrameIncrement.bits = 0x13572468U;
    const auto expected = *imported.document;
    for (const auto platform : { StdPlatform::Dreamcast, StdPlatform::GameCube }) {
        for (const auto compression : { StdCompression::None, StdCompression::Aklz }) {
            const auto written = StdDocumentWriter::write(expected, { platform, compression });
            ASSERT_TRUE(written.ok());
            const auto reparsed = StdDocumentImporter::importBytes(written.bytes);
            ASSERT_TRUE(reparsed.ok());
            EXPECT_EQ(*reparsed.document, expected);
        }
    }
}

TEST(SpiceStdDocumentWriter, TypedSystemCameraEditsSurviveAllTargetsWithoutReceipt) {
    auto imported = StdDocumentImporter::importBytes(makeEntryTable(Endian::Big));
    ASSERT_TRUE(imported.ok());
    auto& table = std::get<StdEntryTableContent>(imported.document->content);
    auto& payload = std::get<StdSystemCameraPayload>(table.payloads[0].content);
    payload.requestedMode = 99;
    payload.cameraBehaviorFlags ^= 0x80000000U;
    const auto expected = *imported.document;
    for (const auto platform : { StdPlatform::Dreamcast, StdPlatform::GameCube }) {
        for (const auto compression : { StdCompression::None, StdCompression::Aklz }) {
            const auto written = StdDocumentWriter::write(expected, { platform, compression });
            ASSERT_TRUE(written.ok());
            const auto reparsed = StdDocumentImporter::importBytes(written.bytes);
            ASSERT_TRUE(reparsed.ok());
            EXPECT_EQ(*reparsed.document, expected);
        }
    }
}

TEST(SpiceStdDocumentWriter, PreservesFileTrailerOutsideDeclaredSpan) {
    const auto declared = makeEntryTable(Endian::Little);
    auto bytes = declared;
    for (std::uint8_t value = 0U; value < 48U; ++value) bytes.push_back(static_cast<std::uint8_t>(0xa0U + value));
    auto imported = StdDocumentImporter::importBytes(bytes);
    ASSERT_TRUE(imported.ok());
    auto& table = std::get<StdEntryTableContent>(imported.document->content);
    ASSERT_TRUE(table.fileTrailer.has_value());
    EXPECT_EQ(table.fileTrailer->bytes.size(), 48U);
    EXPECT_EQ(imported.receipt.opaqueEvidence.fileTrailerId, table.fileTrailer->id);
    EXPECT_TRUE(imported.receipt.opaqueEvidence.fileTrailerSha256.has_value());
    const auto originalDocument = *imported.document;

    EXPECT_FALSE(StdDocumentWriter::write(*imported.document,
        { StdPlatform::Dreamcast, StdCompression::None }).ok());
    const auto written = StdDocumentWriter::write(originalDocument,
        { StdPlatform::Dreamcast, StdCompression::Aklz }, &imported.receipt);
    ASSERT_TRUE(written.ok());
    const auto decoded = spice::compression::aklz::decompress(written.bytes);
    ASSERT_TRUE(decoded.ok());
    const EndianReader reader(decoded.bytes, Endian::Little);
    EXPECT_EQ(reader.read_u32(0x0cU), declared.size() - 0x10U);
    EXPECT_EQ(decoded.bytes.size(), bytes.size());
    EXPECT_EQ(decoded.bytes[declared.size()], 0xa0U);
    const auto reparsed = StdDocumentImporter::importBytes(written.bytes);
    ASSERT_TRUE(reparsed.ok());
    EXPECT_EQ(*reparsed.document, originalDocument);

    table.fileTrailer->bytes[0] ^= 0xffU;
    const auto modified = StdDocumentWriter::write(*imported.document,
        { StdPlatform::Dreamcast, StdCompression::None }, &imported.receipt);
    EXPECT_FALSE(modified.ok());
    EXPECT_TRUE(hasCode(modified.diagnostics, StdDiagnosticCode::ReceiptMismatch));

    const auto crossEndian = StdDocumentWriter::write(originalDocument,
        { StdPlatform::GameCube, StdCompression::None }, &imported.receipt);
    EXPECT_FALSE(crossEndian.ok());
    EXPECT_TRUE(hasCode(crossEndian.diagnostics, StdDiagnosticCode::OpaqueByteOrderMismatch));
}

// Synthetic, independently positioned bytes: writer/importer agreement alone
// cannot detect a shared four-byte displacement. See Docs/SparcSourceLayout.md.
TEST(SpiceStdDocumentImporter, SparcNativeOffsetsAndSeparateTailAreBitExact) {
    for (const auto endian : { Endian::Big, Endian::Little }) {
        auto bytes = makeEntryTable(endian, false);
        bytes.resize(0x30U + kStdSparcPayloadSize);
        EndianSpanWriter native(bytes, endian);
        native.write_i16_at(0x10U, 2);
        native.write_i16_at(0x12U, 3);
        native.write_u32_at(0x18U, kStdSparcPayloadSize);
        native.write_u32_at(0x0cU, static_cast<std::uint32_t>(bytes.size() - 0x10U));
        for (std::uint32_t offset = 0; offset < kStdSparcPayloadSize; offset += 4U) {
            native.write_u32_at(0x30U + offset, 0x81234000U + offset);
        }
        native.write_i16_at(0x30U + 0x14U, -32768);
        native.write_i16_at(0x30U + 0x16U, 32767);
        native.write_i16_at(0x30U + 0x34U, 23);
        native.write_i16_at(0x30U + 0x36U, -9);
        native.write_i16_at(0x30U + 0x38U, 41);
        native.write_i16_at(0x30U + 0x3aU, -43);
        native.write_u32_at(0x30U + 0x1cU, 0x7fc01234U); // preserve NaN payload
        native.write_u32_at(0x30U + 0x28U, 0x80000000U); // preserve negative zero
        native.write_i16_at(0x30U + 0x160U, -17);
        native.write_i16_at(0x30U + 0x162U, 29);
        const auto imported = StdDocumentImporter::importBytes(bytes);
        ASSERT_TRUE(imported.ok());
        EXPECT_EQ(imported.receipt.byteOrder, endian);
        EXPECT_EQ(imported.receipt.sourceSize, bytes.size());
        EXPECT_EQ(imported.receipt.decodedSize, bytes.size());
        const auto& table = std::get<StdEntryTableContent>(imported.document->content);
        ASSERT_EQ(table.payloads.size(), 1U);
        const auto& sparc = std::get<StdSparcPayload>(table.payloads[0].content);
        const EndianReader reader(bytes, endian);
        EXPECT_EQ(sparc.sparcDelayTicks, -32768);
        EXPECT_EQ(sparc.effectLifetimeTicks, 32767);
        EXPECT_EQ(sparc.spawnCount, 23);
        EXPECT_EQ(sparc.randomRange, -9);
        EXPECT_EQ(sparc.spawnMode, 41);
        EXPECT_EQ(sparc.raw3a, -43);
        const auto checkFloats = [&](const auto& fields, const std::size_t offset) {
            for (std::size_t i = 0; i < fields.size(); ++i) {
                EXPECT_EQ(fields[i].bits, reader.read_u32(0x30U + offset + i * 4U));
            }
        };
        checkFloats(sparc.positionOrOffset, 0x1cU);
        checkFloats(sparc.velocityVector, 0x28U);
        EXPECT_EQ(sparc.childDivisorOrParameter.bits, reader.read_u32(0x30U + 0x3cU));
        checkFloats(sparc.childParameters40, 0x40U);
        checkFloats(sparc.vectorMultipliers, 0x48U);
        checkFloats(sparc.secondaryVector, 0x54U);
        for (std::size_t i = 0; i < sparc.selectorSequence.size(); ++i) {
            EXPECT_EQ(sparc.selectorSequence[i].selectorValue, reader.read_i16(0x30U + 0x60U + i * 4U));
            EXPECT_EQ(sparc.selectorSequence[i].durationTicks, reader.read_i16(0x30U + 0x62U + i * 4U));
        }
        EXPECT_EQ(sparc.sequenceFirstRaw, -17);
        EXPECT_EQ(sparc.sequenceLastRaw, 29);
        const auto output = StdDocumentWriter::write(*imported.document,
            { platformFor(endian), StdCompression::None }, &imported.receipt);
        ASSERT_TRUE(output.ok());
        EXPECT_EQ(output.bytes, bytes);
        auto edited = *imported.document;
        auto& changed = std::get<StdSparcPayload>(std::get<StdEntryTableContent>(edited.content).payloads[0].content);
        changed.sparcDelayTicks = 13;
        changed.effectLifetimeTicks = -15;
        changed.spawnCount = -3;
        changed.randomRange = 0;
        changed.selectorSequence[63] = { 71, -73 };
        changed.sequenceFirstRaw = 79;
        changed.sequenceLastRaw = -83;
        native.write_i16_at(0x30U + 0x14U, 13);
        native.write_i16_at(0x30U + 0x16U, -15);
        native.write_i16_at(0x30U + 0x34U, -3);
        native.write_i16_at(0x30U + 0x36U, 0);
        native.write_i16_at(0x30U + 0x15cU, 71);
        native.write_i16_at(0x30U + 0x15eU, -73);
        native.write_i16_at(0x30U + 0x160U, 79);
        native.write_i16_at(0x30U + 0x162U, -83);
        const auto editedOutput = StdDocumentWriter::write(edited,
            { platformFor(endian), StdCompression::None }, &imported.receipt);
        ASSERT_TRUE(editedOutput.ok());
        EXPECT_EQ(editedOutput.bytes, bytes); // only the named native spans changed
        const auto json = StdJsonExporter{}.toJson(edited);
        EXPECT_NE(json.find("\"sparcDelayTicks\":13"), std::string::npos);
        EXPECT_NE(json.find("\"effectLifetimeTicks\":-15"), std::string::npos);
        EXPECT_NE(json.find("\"sequenceLastRaw\":-83"), std::string::npos);
        EXPECT_EQ(json.find("\"behaviorFlags\""), std::string::npos);
        EXPECT_EQ(json.find("\"raw1c\""), std::string::npos);
    }
}

TEST(SpiceStdDocumentWriter, SparcEditsAndRelocationRetainSourceReceipt) {
    const auto sourceDocument = sampleTypedDocument(kStdSparcCombinedType);
    const auto source = writeSyntheticSource(sourceDocument,
        { StdPlatform::Dreamcast, StdCompression::None });
    ASSERT_TRUE(source.ok());
    auto imported = StdDocumentImporter::importBytes(source.bytes);
    ASSERT_TRUE(imported.ok());
    auto& table = std::get<StdEntryTableContent>(imported.document->content);
    auto& sparc = std::get<StdSparcPayload>(table.payloads[0].content);
    sparc.spawnCount += 1;
    sparc.selectorSequence[0] = StdSparcSequenceEntry{ 44, 5 };
    sparc.selectorSequence[63] = StdSparcSequenceEntry{ -77, 0 };
    EXPECT_EQ(sparc.formattedMldFilename(), std::optional<std::string>{ "E5100000.MLD" });

    EXPECT_FALSE(StdDocumentWriter::write(*imported.document,
        { StdPlatform::Dreamcast, StdCompression::None }).ok());

    table.records.push_back(StdEntryRecord{
        .id = StdEntryRecordId{ 2U },
        .locationCode = 1,
        .opcode = 1,
    });
    const auto expected = *imported.document;
    const auto relocated = StdDocumentWriter::write(expected,
        { StdPlatform::Dreamcast, StdCompression::Aklz }, &imported.receipt);
    ASSERT_TRUE(relocated.ok());
    const auto reparsed = StdDocumentImporter::importBytes(relocated.bytes);
    ASSERT_TRUE(reparsed.ok());
    EXPECT_EQ(*reparsed.document, expected);
}

TEST(SpiceStdDocument, FloatAndCommandMetadataAreBitExact) {
    const StdFloat32 negativeZero{ 0x80000000U };
    EXPECT_EQ(std::bit_cast<std::uint32_t>(negativeZero.value()), 0x80000000U);
    const StdFloat32 nanPayload{ 0x7fc01234U };
    EXPECT_TRUE(std::isnan(nanPayload.value()));
    EXPECT_EQ(std::bit_cast<std::uint32_t>(nanPayload.value()), 0x7fc01234U);
    auto edited = StdFloat32::fromValue(1.5F);
    EXPECT_FLOAT_EQ(edited.value(), 1.5F);
    edited.setValue(-2.25F);
    EXPECT_FLOAT_EQ(edited.value(), -2.25F);

    struct Expected { std::uint32_t type; std::string_view name; std::uint32_t size; bool typed; };
    const std::array expected{
        Expected{ kStdSparcCombinedType, "SPARC", kStdSparcPayloadSize, true },
        Expected{ kStdPutModelCombinedType, "PUTMODEL", kStdPutModelPayloadSize, true },
        Expected{ kStdSetCommandCombinedType, "SET COMMAND", kStdSetCommandPayloadSize, true },
        Expected{ kStdMotionPauseCombinedType, "MOTION PAUSE", kStdMotionPausePayloadSize, true },
        Expected{ kStdCollisionBoxCombinedType, "COLISION BOX", kStdCollisionBoxPayloadSize, true },
        Expected{ kStdMoveModelCombinedType, "MOVE MODEL", kStdMoveModelPayloadSize, true },
        Expected{ kStdHitWeaponCombinedType, "HIT WEAPON", kStdHitWeaponPayloadSize, true },
        Expected{ kStdPointLightCombinedType, "POINT LIGHT", kStdPointLightPayloadSize, true },
        Expected{ kStdSystemCameraCombinedType, "SYSTEM CAMERA", kStdSystemCameraPayloadSize, true },
        Expected{ kStdEffectWaitCombinedType, "EFFECT WAIT", kStdEffectWaitPayloadSize, true },
        Expected{ kStdSeRequestCombinedType, "SE REQUEST", kStdSeRequestPayloadSize, true },
    };
    for (const auto& item : expected) {
        const auto* descriptor = findStdCommandDescriptor(item.type);
        ASSERT_NE(descriptor, nullptr);
        EXPECT_EQ(descriptor->binaryName, item.name);
        EXPECT_EQ(descriptor->loaderPayloadSize, item.size);
        EXPECT_EQ(descriptor->hasTypedPayloadCodec, item.typed);
    }
    EXPECT_EQ(findStdCommandDescriptor(0xdeadbeefU), nullptr);
}

TEST(SpiceStdDocument, ResearchBackedSemanticHelpersPreserveRawValues) {
    StdType0ActionRowFields neutral{};
    EXPECT_FALSE(neutral.verticalExtentOverrideWorldUnits().has_value());
    neutral.verticalExtentOverrideCode = -4;
    ASSERT_TRUE(neutral.verticalExtentOverrideWorldUnits().has_value());
    EXPECT_FLOAT_EQ(*neutral.verticalExtentOverrideWorldUnits(), -15.0F);

    StdHandledPayloadPrefix prefix{};
    prefix.commandFlags = 0xa000U;
    EXPECT_TRUE(prefix.optsIntoGlobalEventCleanupOrAbort());

    StdSparcPayload sparc{};
    sparc.mldFilenameKey = 158U;
    EXPECT_EQ(sparc.formattedMldFilename(), std::optional<std::string>{ "E0000158.MLD" });
    sparc.mldFilenameKey = 10001042U;
    EXPECT_EQ(sparc.formattedMldFilename(), std::optional<std::string>{ "MB042.MLD" });
    sparc.mldFilenameKey = 9999999U;
    EXPECT_FALSE(sparc.formattedMldFilename().has_value());
    sparc.mldFilenameKey = 10003000U;
    EXPECT_FALSE(sparc.formattedMldFilename().has_value());

    StdPutModelPayload putModel{};
    putModel.modelFlags = 0x0c0020d4U;
    EXPECT_EQ(putModel.anchorCoordinateMode(), 4U);
    EXPECT_EQ(putModel.fallbackDrawMode(), std::optional<std::uint8_t>{ 1U });
    EXPECT_TRUE(putModel.usesExtraNinjaRenderOption());
    EXPECT_TRUE(putModel.usesFallbackRenderOrSuppressesMode0Anchor());
    EXPECT_TRUE(putModel.holdsFinalMotionFrame());

    StdMotionPausePayload motionPause{};
    motionPause.pauseFlags = 0x8000U;
    EXPECT_TRUE(motionPause.latchesPauseAndRequestsTargetState());

    StdMoveModelPayload moveModel{};
    moveModel.modelFlags = 0x200U;
    moveModel.conditionFlags = 0xb000U;
    EXPECT_TRUE(moveModel.rotatesAlternateChildFromVelocity());
    EXPECT_TRUE(moveModel.usesInstructionFlagCondition());
    EXPECT_TRUE(moveModel.usesAlternateParticleChildWhenConditionTrue());
    EXPECT_TRUE(moveModel.usesConditionPolarityAndStartupGate());

    StdHitWeaponPayload hitWeapon{};
    hitWeapon.targetStateFlagMode = 2;
    EXPECT_EQ(hitWeapon.targetStateWorksheetFlagMask(), std::optional<std::uint32_t>{ 0x40000000U });

    StdPointLightPayload pointLight{};
    pointLight.lightFlags = 0x04000002U;
    EXPECT_EQ(pointLight.anchorCoordinateMode(), 2U);
    EXPECT_TRUE(pointLight.suppressesMode0AnchorMatrix());

    StdCollisionBoxPayload collision{};
    collision.modeFlags = 2U;
    collision.collisionFlags = 0xfc00U;
    EXPECT_TRUE(collision.registersModelNode());
    EXPECT_TRUE(collision.loadsHitCombatantMotion());
    EXPECT_TRUE(collision.usesFiveHorizontalProbes());
    EXPECT_TRUE(collision.usesThreeHorizontalProbes());
    EXPECT_TRUE(collision.enablesCombatantInteraction());
    EXPECT_TRUE(collision.continuesAfterRegisteredHit());
    EXPECT_TRUE(collision.forcesFinishAfterHit());

    StdSystemCameraPayload camera{};
    camera.cameraBehaviorFlags = 0x7f000800U;
    EXPECT_TRUE(camera.selectsActorOrTarget());
    EXPECT_TRUE(camera.usesAlternatePositionOrLookSource());
    EXPECT_TRUE(camera.continuouslyTracksOrUpdatesAngle());
    EXPECT_TRUE(camera.suppressesOrdinaryCombatantStateCalls());
    EXPECT_TRUE(camera.usesComputedOrRandomYaw());
    EXPECT_TRUE(camera.usesModeParameterAsOrbitStep());
    EXPECT_TRUE(camera.hasCombatantStateTerminationLatch());
    EXPECT_TRUE(camera.selectsAlternateSetupHelper());

    StdSeRequestPayload sound{};
    sound.soundBankGroupRaw = static_cast<std::int16_t>(0xab00U);
    EXPECT_TRUE(sound.usesDefaultSoundBankGroup());
    sound.setSoundBankGroupSelector(-7);
    EXPECT_EQ(sound.soundBankGroupSelector(), -7);
    EXPECT_EQ(static_cast<std::uint16_t>(sound.soundBankGroupRaw) & 0xff00U, 0xab00U);
}

TEST(SpiceStdDocument, AllocatesStableIdsIndependentOfOrder) {
    auto imported = StdDocumentImporter::importBytes(makeActionRows(Endian::Little));
    ASSERT_TRUE(imported.ok());
    auto& rows = std::get<StdActionRowsContent>(imported.document->content).rows;
    const auto firstId = rows[0].id;
    const auto secondId = rows[1].id;
    std::swap(rows[0], rows[1]);
    EXPECT_EQ(rows[0].id, secondId);
    EXPECT_EQ(rows[1].id, firstId);
    const auto newId = imported.document->allocateActionRowId();
    EXPECT_GT(newId.value, std::max(firstId.value, secondId.value));
    rows.push_back(StdActionRow{ .id = newId });
    rows.erase(rows.begin() + 1);
    EXPECT_EQ(rows[0].id, secondId);
    EXPECT_EQ(rows[1].id, newId);
}

TEST(SpiceStdDocumentValidator, RejectsDuplicateDanglingAndDuplicateLayoutOwnership) {
    auto imported = StdDocumentImporter::importBytes(makeEntryTable(Endian::Big));
    ASSERT_TRUE(imported.ok());
    auto duplicate = *imported.document;
    auto& duplicateTable = std::get<StdEntryTableContent>(duplicate.content);
    duplicateTable.payloads.push_back(duplicateTable.payloads.front());
    EXPECT_TRUE(hasCode(StdDocumentValidator::validate(duplicate,
        { StdPlatform::GameCube, StdCompression::None }).diagnostics, StdDiagnosticCode::DuplicateId));

    auto dangling = *imported.document;
    std::get<StdEntryTableContent>(dangling.content).records[0].payload = StdEntryPayloadId{ 999U };
    EXPECT_TRUE(hasCode(StdDocumentValidator::validate(dangling,
        { StdPlatform::GameCube, StdCompression::None }).diagnostics, StdDiagnosticCode::DanglingReference));

    auto repeated = *imported.document;
    auto& repeatedTable = std::get<StdEntryTableContent>(repeated.content);
    repeatedTable.payloadLayout.push_back(repeatedTable.payloadLayout.front());
    EXPECT_TRUE(hasCode(StdDocumentValidator::validate(repeated,
        { StdPlatform::GameCube, StdCompression::None }).diagnostics, StdDiagnosticCode::DuplicateLayoutOwnership));
}

TEST(SpiceStdDocumentValidator, RequiresDedicatedVariantsForEstablishedRowTypes) {
    auto imported = StdDocumentImporter::importBytes(makeActionRows(Endian::Little));
    ASSERT_TRUE(imported.ok());
    auto& row = std::get<StdActionRowsContent>(imported.document->content).rows[0];
    row.fields = StdUnrecognizedActionRowFields{ .rowType = 1 };
    const auto validation = StdDocumentValidator::validate(*imported.document,
        { StdPlatform::Dreamcast, StdCompression::None });
    EXPECT_FALSE(validation.ok());
    EXPECT_TRUE(hasCode(validation.diagnostics, StdDiagnosticCode::InvalidDocument));
}

TEST(SpiceStdDocumentValidator, RejectsUnsafeModelTimelineAndPointLightSlot) {
    auto putModel = sampleTypedDocument(kStdPutModelCombinedType);
    auto& putPayload = std::get<StdPutModelPayload>(
        std::get<StdEntryTableContent>(putModel.content).payloads[0].content);
    putPayload.timelineRepeatFirst = -1;
    putPayload.timelineRepeatLast = 2;
    const auto invalidTimeline = StdDocumentValidator::validate(
        putModel, { StdPlatform::Dreamcast, StdCompression::None });
    EXPECT_FALSE(invalidTimeline.ok());
    EXPECT_TRUE(hasCode(invalidTimeline.diagnostics, StdDiagnosticCode::InvalidTimelineRepeatRange));

    auto pointLight = sampleTypedDocument(kStdPointLightCombinedType);
    auto& lightPayload = std::get<StdPointLightPayload>(
        std::get<StdEntryTableContent>(pointLight.content).payloads[0].content);
    lightPayload.lightSlot = 4;
    const auto invalidLight = StdDocumentValidator::validate(
        pointLight, { StdPlatform::GameCube, StdCompression::None });
    EXPECT_FALSE(invalidLight.ok());
    EXPECT_TRUE(hasCode(invalidLight.diagnostics, StdDiagnosticCode::UnsupportedPointLightSlot));
}

TEST(SpiceStdDocumentWriter, RebuildsOffsetsAfterOpaquePayloadResizeAndPreservesGaps) {
    auto imported = StdDocumentImporter::importBytes(makeEntryTable(Endian::Little, false, true));
    ASSERT_TRUE(imported.ok());
    auto& table = std::get<StdEntryTableContent>(imported.document->content);
    ASSERT_EQ(table.opaqueFragments.size(), 1U);
    ASSERT_TRUE(std::holds_alternative<StdOpaquePayload>(table.payloads[0].content));
    std::get<StdOpaquePayload>(table.payloads[0].content).bytes.push_back(0xddU);
    const auto expected = *imported.document;
    EXPECT_FALSE(StdDocumentWriter::write(expected,
        { StdPlatform::Dreamcast, StdCompression::None }).ok());
    const auto written = StdDocumentWriter::write(expected,
        { StdPlatform::Dreamcast, StdCompression::Aklz }, &imported.receipt);
    ASSERT_TRUE(written.ok());
    const auto reparsed = StdDocumentImporter::importBytes(written.bytes);
    ASSERT_TRUE(reparsed.ok());
    EXPECT_EQ(*reparsed.document, expected);
    const auto crossEndian = StdDocumentWriter::write(expected,
        { StdPlatform::GameCube, StdCompression::None }, &imported.receipt);
    EXPECT_FALSE(crossEndian.ok());
    EXPECT_TRUE(hasCode(crossEndian.diagnostics, StdDiagnosticCode::OpaqueByteOrderMismatch));
}

TEST(SpiceStdDocumentWriter, TopLevelOpaqueRequiresExactReceiptButAllowsWrapperChange) {
    const std::vector<std::uint8_t> bytes{ 9U, 8U, 7U, 6U, 5U };
    auto imported = StdDocumentImporter::importBytes(bytes, { .byteOrder = Endian::Big });
    ASSERT_TRUE(imported.ok());
    EXPECT_FALSE(StdDocumentWriter::write(*imported.document,
        { StdPlatform::GameCube, StdCompression::None }).ok());
    const auto compressedOutput = StdDocumentWriter::write(*imported.document,
        { StdPlatform::GameCube, StdCompression::Aklz }, &imported.receipt);
    ASSERT_TRUE(compressedOutput.ok());
    const auto decoded = spice::compression::aklz::decompress(compressedOutput.bytes);
    ASSERT_TRUE(decoded.ok());
    EXPECT_EQ(decoded.bytes, bytes);
    std::get<StdOpaqueContent>(imported.document->content).decodedBytes[0] ^= 1U;
    const auto modified = StdDocumentWriter::write(*imported.document,
        { StdPlatform::GameCube, StdCompression::None }, &imported.receipt);
    EXPECT_FALSE(modified.ok());
    EXPECT_TRUE(hasCode(modified.diagnostics, StdDiagnosticCode::ReceiptMismatch));
}

TEST(SpiceStdJsonExporter, SeparatesReceiptFromSemanticDocument) {
    const auto imported = StdDocumentImporter::importBytes(makeActionRows(Endian::Little));
    ASSERT_TRUE(imported.ok());
    const auto json = StdJsonExporter{}.toJson(imported);
    EXPECT_NE(json.find("\"schema\": \"spice_std_json_export\""), std::string::npos);
    EXPECT_NE(json.find("\"schemaVersion\": 8"), std::string::npos);
    EXPECT_EQ(json.find("spice_std_document_v5"), std::string::npos);
    EXPECT_NE(json.find("\"receipt\""), std::string::npos);
    EXPECT_NE(json.find("\"document\""), std::string::npos);
    EXPECT_NE(json.find("\"selectorCallbackIndex\""), std::string::npos);
    EXPECT_NE(json.find("\"verticalExtentOverrideCode\""), std::string::npos);
    EXPECT_EQ(json.find("rawBytesHex"), std::string::npos);
    EXPECT_EQ(json.find("sourceBoundPayloads"), std::string::npos);
}

TEST(SpiceStdJsonExporter, EmitsStructuredModelAndLightPayloadsInCurrentExportSchema) {
    const auto putModelJson = StdJsonExporter{}.toJson(sampleTypedDocument(kStdPutModelCombinedType));
    EXPECT_NE(putModelJson.find("\"schema\": \"spice_std_json_export\""), std::string::npos);
    EXPECT_NE(putModelJson.find("\"schemaVersion\": 8"), std::string::npos);
    EXPECT_EQ(putModelJson.find("spice_std_document_v5"), std::string::npos);
    EXPECT_NE(putModelJson.find("\"kind\":\"putModel\""), std::string::npos);
    EXPECT_NE(putModelJson.find("\"modelTimeline\""), std::string::npos);
    EXPECT_NE(putModelJson.find("\"rawTail192Hex\":\"897b\""), std::string::npos);

    const auto pointLightJson = StdJsonExporter{}.toJson(sampleTypedDocument(kStdPointLightCombinedType));
    EXPECT_NE(pointLightJson.find("\"kind\":\"pointLight\""), std::string::npos);
    EXPECT_NE(pointLightJson.find("\"rgbWave\""), std::string::npos);
    EXPECT_NE(pointLightJson.find("\"attenuationARamp\""), std::string::npos);
}

namespace {

// Independent native fixtures: literal sizes and offsets deliberately do not use
// the codec's descriptors or writer to manufacture its expected input.
struct StructuredCommandCase {
    std::uint32_t key;
    std::uint32_t size;
    const char* jsonKind;
};

constexpr std::array kStructuredCommands{
    StructuredCommandCase{ 0x0003000eU, 0x11cU, "faceChange" },
    StructuredCommandCase{ 0x0003002eU, 0x20U, "iconControl" },
    StructuredCommandCase{ 0x0003003bU, 0x24U, "streamSet" },
    StructuredCommandCase{ 0x0003003dU, 0x18U, "tokushutaiki" },
    StructuredCommandCase{ 0x00030027U, 0x3cU, "setPause" },
    StructuredCommandCase{ 0x0003005aU, 0x18U, "reviveStop" },
    StructuredCommandCase{ 0x00030024U, 0x20U, "callEffect" },
};

std::vector<std::uint8_t> makeStructuredNative(
    const StructuredCommandCase& command, const Endian endian) {
    auto bytes = makeTerminatorOnly(endian);
    bytes.resize(0x30U + command.size);
    EndianSpanWriter writer(bytes, endian);
    writer.write_u16_at(0, 2U);
    writer.write_u32_at(0x0cU, static_cast<std::uint32_t>(bytes.size() - 0x10U));
    writer.write_u16_at(0x10U, static_cast<std::uint16_t>(command.key));
    writer.write_u16_at(0x12U, static_cast<std::uint16_t>(command.key >> 16U));
    writer.write_u32_at(0x14U, 0x12345678U);
    writer.write_u32_at(0x18U, command.size);
    writer.write_u32_at(0x1cU, 0x20U);
    writer.write_i16_at(0x20U, -1);
    for (std::size_t i = 0U; i < command.size; ++i)
        bytes[0x30U + i] = static_cast<std::uint8_t>(0x81U + i % 0x70U);
    constexpr auto p = 0x30U;
    writer.write_i16_at(p, -321);
    writer.write_i16_at(p + 2U, 2);
    writer.write_i16_at(p + 4U, -987);
    writer.write_u16_at(p + 6U, 0xa123U);
    switch (command.key) {
    case 0x0003000eU:
        writer.write_u32_at(p + 8U, 0xff123456U);
        for (std::size_t i = 0U; i < 64U; ++i) {
            writer.write_i16_at(p + 0x18U + i * 4U, static_cast<std::int16_t>(-300 + 3 * static_cast<int>(i)));
            writer.write_i16_at(p + 0x1aU + i * 4U, static_cast<std::int16_t>(500 + i));
        }
        writer.write_i16_at(p + 0x118U, -3);
        writer.write_i16_at(p + 0x11aU, 1);
        break;
    case 0x0003002eU:
        writer.write_u32_at(p + 0x10U, 0xc2345678U);
        writer.write_i16_at(p + 0x14U, -123);
        writer.write_i16_at(p + 0x16U, 456);
        writer.write_i16_at(p + 0x1aU, -789);
        writer.write_i16_at(p + 0x1cU, 1234);
        break;
    case 0x0003003bU:
        writer.write_i16_at(p + 0x1cU, -2345);
        break;
    case 0x0003003dU:
        writer.write_u32_at(p + 0x10U, 0xe3456789U);
        writer.write_i16_at(p + 0x14U, -1234);
        writer.write_i16_at(p + 0x16U, 2345);
        break;
    case 0x00030027U:
        for (std::size_t i = 0U; i < 10U; ++i) {
            writer.write_i16_at(p + 0x14U + i * 2U, static_cast<std::int16_t>(-100 - static_cast<int>(i)));
            writer.write_i16_at(p + 0x28U + i * 2U, static_cast<std::int16_t>(200 + i));
        }
        break;
    case 0x0003005aU:
        writer.write_i16_at(p + 0x14U, -32768);
        writer.write_i16_at(p + 0x16U, 32767);
        break;
    case 0x00030024U:
        writer.write_i16_at(p + 0x10U, -123);
        writer.write_i16_at(p + 0x12U, -234);
        writer.write_i16_at(p + 0x14U, 345);
        bytes[p + 0x16U] = 0x81U;
        bytes[p + 0x17U] = 0xc2U;
        bytes[p + 0x18U] = 0xffU;
        writer.write_u32_at(p + 0x1cU, 0xf456789aU);
        break;
    }
    return bytes;
}

void checkStructuredFields(const StdEntryPayloadContent& content, const StructuredCommandCase& command) {
    std::visit([](const auto& value) {
        using Payload = std::decay_t<decltype(value)>;
        if constexpr (requires { value.common; }) {
            EXPECT_EQ(value.common.primaryActionKey, -321);
            EXPECT_EQ(value.common.applicabilitySelectorRaw, 2);
            EXPECT_EQ(value.common.secondaryActionKey, -987);
            EXPECT_EQ(value.common.commandFlags, 0xa123U);
        }
    }, content);
    switch (command.key) {
    case 0x0003000eU: {
        ASSERT_TRUE(std::holds_alternative<StdFaceChangePayload>(content));
        const auto& face = std::get<StdFaceChangePayload>(content);
        EXPECT_EQ(face.optionalResourceKey, -15584170);
        for (std::size_t i = 0; i < 64U; ++i) {
            EXPECT_EQ(face.timeline[i].faceSelector, -300 + static_cast<int>(i) * 3);
            EXPECT_EQ(face.timeline[i].durationTicks, 500 + i);
        }
        EXPECT_EQ(face.repeatFirst, -3);
        EXPECT_EQ(face.repeatLast, 1);
        break;
    }
    case 0x0003002eU: {
        ASSERT_TRUE(std::holds_alternative<StdIconControlPayload>(content));
        const auto& icon = std::get<StdIconControlPayload>(content);
        EXPECT_EQ(icon.controlFlags, 0xc2345678U);
        EXPECT_EQ(icon.activationTick, -123);
        EXPECT_EQ(icon.completionTick, 456);
        EXPECT_EQ(icon.type1ControlParameter, -789);
        EXPECT_EQ(icon.type2ControlParameter, 1234);
        break;
    }
    case 0x0003003bU:
        ASSERT_TRUE(std::holds_alternative<StdStreamSetPayload>(content));
        EXPECT_EQ(std::get<StdStreamSetPayload>(content).pendingSlotDelay, -2345);
        break;
    case 0x0003003dU: {
        ASSERT_TRUE(std::holds_alternative<StdTokushutaikiPayload>(content));
        const auto& action = std::get<StdTokushutaikiPayload>(content);
        EXPECT_EQ(action.behaviorFlags, 0xe3456789U);
        EXPECT_EQ(action.requestedActionKey, -1234);
        EXPECT_EQ(action.requestedSecondaryActionKey, 2345);
        break;
    }
    case 0x00030027U: {
        ASSERT_TRUE(std::holds_alternative<StdSetPausePayload>(content));
        const auto& pause = std::get<StdSetPausePayload>(content);
        for (std::size_t i = 0U; i < 10U; ++i) {
            EXPECT_EQ(pause.targetActionIds[i], -100 - static_cast<int>(i));
            EXPECT_EQ(pause.triggerTicks[i], 200 + i);
        }
        break;
    }
    case 0x0003005aU:
        ASSERT_TRUE(std::holds_alternative<StdReviveStopPayload>(content));
        EXPECT_EQ(std::get<StdReviveStopPayload>(content).enableTick, -32768);
        EXPECT_EQ(std::get<StdReviveStopPayload>(content).disableTick, 32767);
        break;
    case 0x00030024U: {
        ASSERT_TRUE(std::holds_alternative<StdCallEffectPayload>(content));
        const auto& effect = std::get<StdCallEffectPayload>(content);
        EXPECT_EQ(effect.activationTick, -123);
        EXPECT_EQ(effect.effectArgumentA, -234);
        EXPECT_EQ(effect.effectArgumentB, 345);
        EXPECT_EQ(effect.targetSelectionMode, 0x81U);
        EXPECT_EQ(effect.explicitCombatantSlot, 0xc2U);
        EXPECT_EQ(effect.repeatDelayTicks, 0xffU);
        EXPECT_EQ(effect.effectFlags, 0xf456789aU);
        break;
    }
    }
}

} // namespace

TEST(SpiceStdStructuredPayloads, ReadsIndependentNativeFieldsAndPreservesEveryByte) {
    for (const auto endian : { Endian::Big, Endian::Little }) for (const auto& command : kStructuredCommands) {
        SCOPED_TRACE(::testing::Message() << std::hex << command.key << " endian " << static_cast<int>(endian));
        const auto native = makeStructuredNative(command, endian);
        const auto imported = StdDocumentImporter::importBytes(native);
        ASSERT_TRUE(imported.ok());
        EXPECT_EQ(imported.receipt.byteOrder, endian);
        const auto& table = std::get<StdEntryTableContent>(imported.document->content);
        ASSERT_EQ(table.payloads.size(), 1U);
        EXPECT_TRUE(table.payloads[0].hasPreservationOnlySpans());
        EXPECT_TRUE(imported.document->hasOpaqueContent());
        checkStructuredFields(table.payloads[0].content, command);
        for (const auto compression : { StdCompression::None, StdCompression::Aklz }) {
            const auto written = StdDocumentWriter::write(*imported.document,
                { platformFor(endian), compression }, &imported.receipt);
            ASSERT_TRUE(written.ok());
            if (compression == StdCompression::None) EXPECT_EQ(written.bytes, native);
            else {
                const auto decoded = spice::compression::aklz::decompress(written.bytes);
                ASSERT_TRUE(decoded.ok());
                EXPECT_EQ(decoded.bytes, native);
            }
        }
    }
}

TEST(SpiceStdStructuredPayloads, LocalEditsLeavePreservedSpansAndOtherOperandsUntouched) {
    for (const auto endian : { Endian::Big, Endian::Little }) for (const auto& command : kStructuredCommands) {
        auto expected = makeStructuredNative(command, endian);
        auto imported = StdDocumentImporter::importBytes(expected);
        ASSERT_TRUE(imported.ok());
        auto& content = std::get<StdEntryTableContent>(imported.document->content).payloads[0].content;
        EndianSpanWriter native(expected, endian);
        switch (command.key) {
        case 0x0003000eU:
            std::get<StdFaceChangePayload>(content).timeline[63].faceSelector = -32768;
            native.write_i16_at(0x30U + 0x114U, -32768);
            break;
        case 0x0003002eU:
            std::get<StdIconControlPayload>(content).type2ControlParameter = -32768;
            native.write_i16_at(0x30U + 0x1cU, -32768);
            break;
        case 0x0003003bU:
            std::get<StdStreamSetPayload>(content).pendingSlotDelay = 32767;
            native.write_i16_at(0x30U + 0x1cU, 32767);
            break;
        case 0x0003003dU:
            std::get<StdTokushutaikiPayload>(content).requestedSecondaryActionKey = -32768;
            native.write_i16_at(0x30U + 0x16U, -32768);
            break;
        case 0x00030027U:
            std::get<StdSetPausePayload>(content).triggerTicks[9] = -32768;
            native.write_i16_at(0x30U + 0x3aU, -32768);
            break;
        case 0x0003005aU:
            std::get<StdReviveStopPayload>(content).disableTick = -12345;
            native.write_i16_at(0x30U + 0x16U, -12345);
            break;
        case 0x00030024U:
            std::get<StdCallEffectPayload>(content).repeatDelayTicks = 0x5eU;
            expected[0x30U + 0x18U] = 0x5eU;
            break;
        }
        const auto written = StdDocumentWriter::write(*imported.document,
            { platformFor(endian), StdCompression::None }, &imported.receipt);
        ASSERT_TRUE(written.ok());
        EXPECT_EQ(written.bytes, expected);
        const auto reparsed = StdDocumentImporter::importBytes(written.bytes);
        ASSERT_TRUE(reparsed.ok());
        EXPECT_EQ(*reparsed.document, *imported.document);
    }
}

TEST(SpiceStdStructuredPayloads, RequiresOriginalReceiptAndRefusesCrossEndianPreservation) {
    for (const auto endian : { Endian::Big, Endian::Little }) for (const auto& command : kStructuredCommands) {
        const auto bytes = makeStructuredNative(command, endian);
        const auto imported = StdDocumentImporter::importBytes(bytes);
        const auto independent = StdDocumentImporter::importBytes(bytes);
        ASSERT_TRUE(imported.ok());
        ASSERT_TRUE(independent.ok());
        const StdWriteTarget same{ platformFor(endian), StdCompression::None };
        const StdWriteTarget other{ platformFor(endian == Endian::Big ? Endian::Little : Endian::Big), StdCompression::None };
        EXPECT_TRUE(hasCode(StdDocumentValidator::validate(*imported.document, same).diagnostics,
            StdDiagnosticCode::ReceiptRequired));
        const auto mismatched = StdDocumentWriter::write(*imported.document, same, &independent.receipt);
        EXPECT_FALSE(mismatched.ok());
        EXPECT_TRUE(mismatched.bytes.empty());
        EXPECT_TRUE(hasCode(mismatched.diagnostics, StdDiagnosticCode::ReceiptMismatch));
        const auto cross = StdDocumentWriter::write(*imported.document, other, &imported.receipt);
        EXPECT_FALSE(cross.ok());
        EXPECT_TRUE(cross.bytes.empty());
        EXPECT_TRUE(hasCode(cross.diagnostics, StdDiagnosticCode::OpaqueByteOrderMismatch));
        auto forged = imported.receipt;
        forged.byteOrder = byteOrderFor(other.platform);
        EXPECT_TRUE(hasCode(StdDocumentValidator::validate(*imported.document, other, &forged).diagnostics,
            StdDiagnosticCode::ReceiptMismatch));
        auto copied = *imported.document;
        EXPECT_TRUE(StdDocumentWriter::write(copied, same, &imported.receipt).ok());
        auto& payload = std::get<StdEntryTableContent>(copied.content).payloads[0];
        const auto oldId = payload.id;
        payload.id = StdEntryPayloadId{ 99U };
        auto& copiedTable = std::get<StdEntryTableContent>(copied.content);
        copiedTable.records[0].payload = payload.id;
        for (auto& item : copiedTable.payloadLayout) if (item == StdEntryPayloadLayoutItem{ oldId }) item = payload.id;
        auto forgedId = imported.receipt;
        forgedId.opaqueEvidence.payloadIds.push_back(payload.id);
        EXPECT_TRUE(hasCode(StdDocumentValidator::validate(copied, same, &forgedId).diagnostics,
            StdDiagnosticCode::ReceiptMismatch));
    }
}

TEST(SpiceStdStructuredPayloads, EnforcesNativeSizesAndExportsSemanticJson) {
    for (const auto& command : kStructuredCommands) {
        const auto* descriptor = findStdCommandDescriptor(command.key);
        ASSERT_NE(descriptor, nullptr);
        EXPECT_TRUE(descriptor->hasTypedPayloadCodec);
        EXPECT_EQ(descriptor->loaderPayloadSize, command.size);
        for (const auto endian : { Endian::Big, Endian::Little }) {
            auto bytes = makeStructuredNative(command, endian);
            const auto imported = StdDocumentImporter::importBytes(bytes);
            ASSERT_TRUE(imported.ok());
            const auto json = StdJsonExporter{}.toJson(imported);
            EXPECT_NE(json.find(std::string("\"kind\":\"") + command.jsonKind + '"'), std::string::npos);
            EXPECT_NE(json.find("\"schemaVersion\": 8"), std::string::npos);
            if (command.key == 0x0003000eU) {
                EXPECT_NE(json.find("\"faceSelector\":-111,\"durationTicks\":563"), std::string::npos);
                EXPECT_NE(json.find("\"repeatFirst\":-3"), std::string::npos);
                EXPECT_NE(json.find("\"preserved0cHex\""), std::string::npos);
            } else if (command.key == 0x00030024U) {
                EXPECT_NE(json.find("\"targetSelectionMode\":129"), std::string::npos);
                EXPECT_NE(json.find("\"repeatDelayTicks\":255"), std::string::npos);
            }
            EndianSpanWriter(bytes, endian).write_u32_at(0x18U, command.size - 1U);
            const auto wrong = StdDocumentImporter::importBytes(bytes);
            EXPECT_FALSE(wrong.ok());
            EXPECT_TRUE(hasCode(wrong.diagnostics, StdDiagnosticCode::KnownPayloadSizeMismatch));
            EndianSpanWriter(bytes, endian).write_u32_at(0x18U, 0U);
            const auto missing = StdDocumentImporter::importBytes(bytes);
            EXPECT_FALSE(missing.ok());
            EXPECT_TRUE(hasCode(missing.diagnostics, StdDiagnosticCode::KnownPayloadMissing));
        }
    }
    ASSERT_NE(findStdCommandDescriptor(0x0003003eU), nullptr);
    EXPECT_TRUE(findStdCommandDescriptor(0x0003003eU)->hasTypedPayloadCodec);
}

TEST(SpiceStdStructuredPayloads, RelocatesFaceChangeWithoutReinterpretingItsRawPrefix) {
    for (const auto endian : { Endian::Big, Endian::Little }) {
        const auto native = makeStructuredNative(kStructuredCommands[0], endian);
        auto imported = StdDocumentImporter::importBytes(native);
        ASSERT_TRUE(imported.ok());
        auto& table = std::get<StdEntryTableContent>(imported.document->content);
        auto record = table.records[0];
        record.id = imported.document->allocateEntryRecordId();
        StdEntryPayload extra{ imported.document->allocateEntryPayloadId(), StdSystemCameraPayload{} };
        record.locationCode = 0x2a;
        record.payload = extra.id;
        table.records.push_back(record);
        table.payloads.push_back(extra);
        table.payloadLayout.insert(table.payloadLayout.begin(), extra.id);
        const auto written = StdDocumentWriter::write(*imported.document,
            { platformFor(endian), StdCompression::None }, &imported.receipt);
        ASSERT_TRUE(written.ok());
        const EndianReader reader(written.bytes, endian);
        const auto faceOffset = 0x10U + reader.read_u32(0x1cU);
        ASSERT_GT(faceOffset, 0x30U);
        EXPECT_EQ(std::vector<std::uint8_t>(written.bytes.begin() + faceOffset,
            written.bytes.begin() + faceOffset + 0x11cU),
            std::vector<std::uint8_t>(native.begin() + 0x30U, native.end()));
        const auto reparsed = StdDocumentImporter::importBytes(written.bytes);
        ASSERT_TRUE(reparsed.ok());
        const auto& reparsedTable = std::get<StdEntryTableContent>(reparsed.document->content);
        ASSERT_EQ(reparsedTable.records.size(), 2U);
        const auto* face = findEntryPayload(reparsedTable, *reparsedTable.records[0].payload);
        ASSERT_NE(face, nullptr);
        EXPECT_EQ(face->content, table.payloads[0].content);
    }
}
