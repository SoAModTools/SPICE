#include "../SpiceMLD/SpiceMLD.h"
#include "../SpiceMLD/Export/MldFileWriter.h"
#include "../SpiceMLD/Export/MldFileExporter.h"
#include "../SpiceMLD/Model/MldGroundEditing.h"
#include "../SpiceMLD/Parsing/MldParser.h"
#include "../SpiceMLD/Parsing/GrndParser.h"
#include "../SpiceMLD/Parsing/GobjParser.h"
#include "../SpiceMLD/Parsing/Sa3dBlenderIrBuilder.h"
#include "../Compression/Aklz.h"
#include "../SpiceModeling/SpiceModeling.h"
#include "../SpiceGvm/SpiceGvm.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <limits>
#include <set>
#include <sstream>
#include <span>
#include <string_view>
#include <vector>

namespace {

using spice::root::Endian;
using spice::mld::exporting::MldFileWriter;
using spice::mld::parsing::MldParser;

std::string describeDiagnostics(const spice::mld::model::MldFile& file) {
    std::ostringstream out{};
    for (const auto& diagnostic : file.parseDiagnostics) {
        out << '\n' << static_cast<int>(diagnostic.severity) << ": " << diagnostic.message;
        if (diagnostic.sourceOffset.has_value()) {
            out << " at 0x" << std::hex << *diagnostic.sourceOffset << std::dec;
        }
    }
    return out.str();
}
void writeU16(std::vector<std::uint8_t>& bytes, const std::size_t offset,
    const std::uint16_t value, const Endian endian = Endian::Big) {
    if (endian == Endian::Big) {
        bytes[offset] = static_cast<std::uint8_t>(value >> 8U);
        bytes[offset + 1U] = static_cast<std::uint8_t>(value);
    } else {
        bytes[offset] = static_cast<std::uint8_t>(value);
        bytes[offset + 1U] = static_cast<std::uint8_t>(value >> 8U);
    }
}

void writeU32(std::vector<std::uint8_t>& bytes, const std::size_t offset,
    const std::uint32_t value, const Endian endian = Endian::Big) {
    if (endian == Endian::Big) {
        bytes[offset] = static_cast<std::uint8_t>(value >> 24U);
        bytes[offset + 1U] = static_cast<std::uint8_t>(value >> 16U);
        bytes[offset + 2U] = static_cast<std::uint8_t>(value >> 8U);
        bytes[offset + 3U] = static_cast<std::uint8_t>(value);
    } else {
        bytes[offset] = static_cast<std::uint8_t>(value);
        bytes[offset + 1U] = static_cast<std::uint8_t>(value >> 8U);
        bytes[offset + 2U] = static_cast<std::uint8_t>(value >> 16U);
        bytes[offset + 3U] = static_cast<std::uint8_t>(value >> 24U);
    }
}

void writeF32(std::vector<std::uint8_t>& bytes, const std::size_t offset, const float value,
    const Endian endian = Endian::Big) {
    writeU32(bytes, offset, std::bit_cast<std::uint32_t>(value), endian);
}

void writeTag(std::vector<std::uint8_t>& bytes, const std::size_t offset, const char* tag) {
    for (std::size_t i = 0; i < 4U; ++i) {
        bytes[offset + i] = static_cast<std::uint8_t>(tag[i]);
    }
}

void writeList(std::vector<std::uint8_t>& bytes, const std::size_t offset,
    const std::span<const std::uint32_t> values) {
    writeU32(bytes, offset, static_cast<std::uint32_t>(values.size()));
    for (std::size_t i = 0; i < values.size(); ++i) {
        writeU32(bytes, offset + 4U + i * 4U, values[i]);
    }
}

std::vector<std::uint8_t> makeBaseMld(const std::uint32_t resourceAddress = 0U,
    const bool resourceIsObject = false) {
    constexpr std::size_t entry = 0x20U;
    constexpr std::size_t groundLinks = 0x100U;
    constexpr std::size_t sharedParams = 0x108U;
    constexpr std::size_t objects = 0x118U;
    constexpr std::size_t grounds = 0x120U;
    constexpr std::size_t motions = 0x128U;
    std::vector<std::uint8_t> bytes(0x340U, 0xCDU);
    writeU32(bytes, 0U, 1U);
    writeU32(bytes, 4U, static_cast<std::uint32_t>(entry));
    writeU32(bytes, 8U, static_cast<std::uint32_t>(sharedParams));
    writeU32(bytes, 0x0CU, resourceAddress == 0U ? 0x180U : resourceAddress);
    writeU32(bytes, 0x10U, 0x320U);
    writeU32(bytes, entry, 7U);
    writeU32(bytes, entry + 4U, 9U);
    writeU32(bytes, entry + 8U, static_cast<std::uint32_t>(groundLinks));
    writeU32(bytes, entry + 0x0CU, static_cast<std::uint32_t>(sharedParams));
    writeU32(bytes, entry + 0x10U, static_cast<std::uint32_t>(sharedParams));
    writeU32(bytes, entry + 0x14U, static_cast<std::uint32_t>(objects));
    writeU32(bytes, entry + 0x18U, static_cast<std::uint32_t>(grounds));
    writeU32(bytes, entry + 0x1CU, static_cast<std::uint32_t>(motions));
    writeU32(bytes, entry + 0x20U, 0U);
    const char name[] = "wall";
    std::copy_n(name, 4U, bytes.begin() + static_cast<std::ptrdiff_t>(entry + 0x24U));
    writeF32(bytes, entry + 0x5CU, 1.0F);
    writeF32(bytes, entry + 0x60U, 1.0F);
    writeF32(bytes, entry + 0x64U, 1.0F);
    const std::array<std::uint32_t, 0> empty{};
    const std::array<std::uint32_t, 2> params{ 11U, 22U };
    writeList(bytes, groundLinks, empty);
    writeList(bytes, sharedParams, params);
    const std::array<std::uint32_t, 1> resource{ resourceAddress };
    writeList(bytes, objects, resourceIsObject && resourceAddress != 0U ? std::span<const std::uint32_t>(resource) : std::span<const std::uint32_t>(empty));
    writeList(bytes, grounds, !resourceIsObject && resourceAddress != 0U ? std::span<const std::uint32_t>(resource) : std::span<const std::uint32_t>(empty));
    writeList(bytes, motions, empty);
    writeU32(bytes, 0x320U, 0U);
    return bytes;
}

std::vector<std::uint8_t> makeGrndMld(
    const std::array<float, 3> translation = {},
    const std::array<float, 2> gridOrigin = {}) {
    constexpr std::uint32_t address = 0x180U;
    auto bytes = makeBaseMld(address, false);
    constexpr std::size_t sets = 0x40U;
    constexpr std::size_t stream = 0x60U;
    constexpr std::size_t vertices = 0x80U;
    constexpr std::size_t registry = 0xC8U;
    constexpr std::size_t table = registry + 4U;
    constexpr std::size_t refs = 0xD4U;
    constexpr std::size_t size = 0xD8U;
    writeTag(bytes, address, "GRND");
    writeU32(bytes, address + 4U, static_cast<std::uint32_t>(size));
    writeU32(bytes, address + 0x10U, static_cast<std::uint32_t>(sets - 0x10U));
    writeU32(bytes, address + 0x14U, static_cast<std::uint32_t>(registry - 0x10U));
    writeF32(bytes, address + 0x18U, gridOrigin[0]);
    writeF32(bytes, address + 0x1CU, gridOrigin[1]);
    writeU16(bytes, address + 0x20U, 1U);
    writeU16(bytes, address + 0x22U, 1U);
    writeU16(bytes, address + 0x24U, 10U);
    writeU16(bytes, address + 0x26U, 10U);
    writeU16(bytes, address + 0x28U, 1U);
    writeU16(bytes, address + 0x2AU, 1U);
    writeF32(bytes, address + sets, translation[0]);
    writeF32(bytes, address + sets + 4U, translation[1]);
    writeF32(bytes, address + sets + 8U, translation[2]);
    writeU32(bytes, address + sets + 0x0CU, static_cast<std::uint32_t>(vertices - (sets + 0x0CU)));
    writeU32(bytes, address + sets + 0x10U, static_cast<std::uint32_t>(stream - (sets + 0x10U)));
    writeU32(bytes, address + sets + 0x14U, 1U);
    for (std::size_t i = 0; i < 3U; ++i) {
        writeU16(bytes, address + stream + i * 4U, static_cast<std::uint16_t>(i * 6U));
        writeU16(bytes, address + stream + i * 4U + 2U, static_cast<std::uint16_t>(i + 1U));
        const auto vertex = address + vertices + i * 24U;
        writeF32(bytes, vertex, static_cast<float>(i == 1U));
        writeF32(bytes, vertex + 4U, 0.0F);
        writeF32(bytes, vertex + 8U, static_cast<float>(i == 2U));
        writeF32(bytes, vertex + 12U, 0.0F);
        writeF32(bytes, vertex + 16U, 1.0F);
        writeF32(bytes, vertex + 20U, 0.0F);
    }
    writeU32(bytes, address + table, 1U);
    writeU32(bytes, address + table + 4U, static_cast<std::uint32_t>(refs - (table + 4U)));
    writeU16(bytes, address + refs, 0U);
    writeU16(bytes, address + refs + 2U, 0U);
    return bytes;
}

std::vector<std::uint8_t> makeGobjMld(const bool normalDiffuse = false) {
    constexpr std::uint32_t address = 0x180U;
    auto bytes = makeBaseMld(address, true);
    constexpr std::size_t node = 0x10U;
    constexpr std::size_t attach = 0x50U;
    constexpr std::size_t payload = attach + 0x10U;
    constexpr std::size_t stream = payload + 76U;
    constexpr std::size_t vertices = stream + 12U;
    const std::size_t recordWords = normalDiffuse ? 7U : 6U;
    const std::size_t size = vertices + 8U + 3U * recordWords * 4U;
    writeTag(bytes, address, "GOBJ");
    writeU32(bytes, address + 4U, static_cast<std::uint32_t>(size));
    std::fill_n(bytes.begin() + address + node, 0x34U, 0U);
    writeU32(bytes, address + attach + 0x14U, 1U);
    writeU16(bytes, address + stream - 4U, 3U);
    writeU16(bytes, address + stream - 2U, 0U);
    writeU32(bytes, address + node, static_cast<std::uint32_t>(attach - node));
    writeF32(bytes, address + node + 0x20U, 1.0F);
    writeF32(bytes, address + node + 0x24U, 1.0F);
    writeF32(bytes, address + node + 0x28U, 1.0F);
    writeU32(bytes, address + payload, static_cast<std::uint32_t>(vertices - payload));
    for (std::size_t i = 0; i < 3U; ++i) {
        writeU16(bytes, address + stream + i * 4U, static_cast<std::uint16_t>(2U + i * recordWords));
        writeU16(bytes, address + stream + i * 4U + 2U, static_cast<std::uint16_t>(i + 1U));
    }
    writeU32(bytes, address + vertices, normalDiffuse ? 0x2AU : 0x29U);
    writeU32(bytes, address + vertices + 4U, 3U << 16U);
    for (std::size_t i = 0; i < 3U; ++i) {
        const auto vertex = address + vertices + 8U + i * recordWords * 4U;
        writeF32(bytes, vertex, static_cast<float>(i == 1U));
        writeF32(bytes, vertex + 4U, 0.0F);
        writeF32(bytes, vertex + 8U, static_cast<float>(i == 2U));
        writeF32(bytes, vertex + 12U, 0.0F);
        writeF32(bytes, vertex + 16U, 1.0F);
        writeF32(bytes, vertex + 20U, 0.0F);
        if (normalDiffuse) {
            constexpr std::array<std::uint32_t, 3> colors{ 0x11223344U, 0x80ABCDEFU, 0xFFFFFFFFU };
            writeU32(bytes, vertex + 24U, colors[i]);
        }
    }
    return bytes;
}

template <typename VertexRange>
std::array<float, 6> positionBounds(const VertexRange& vertices) {
    std::array<float, 6> bounds{
        std::numeric_limits<float>::max(), std::numeric_limits<float>::lowest(),
        std::numeric_limits<float>::max(), std::numeric_limits<float>::lowest(),
        std::numeric_limits<float>::max(), std::numeric_limits<float>::lowest(),
    };
    for (const auto& vertex : vertices) {
        bounds[0] = std::min(bounds[0], vertex.position.x);
        bounds[1] = std::max(bounds[1], vertex.position.x);
        bounds[2] = std::min(bounds[2], vertex.position.y);
        bounds[3] = std::max(bounds[3], vertex.position.y);
        bounds[4] = std::min(bounds[4], vertex.position.z);
        bounds[5] = std::max(bounds[5], vertex.position.z);
    }
    return bounds;
}

} // namespace

TEST(MldCanonical, ParseBytesOwnsSharedListsAndCompleteSourceRanges) {
    const auto bytes = makeBaseMld();
    const auto file = MldParser{}.parseBytes(bytes);
    ASSERT_EQ(file.parseStatus, spice::mld::model::MldParseStatus::Complete)
        << describeDiagnostics(file);
    EXPECT_EQ(file.assetStatus, spice::mld::model::MldResourceStatus::Empty);
    ASSERT_EQ(file.entries.size(), 1U);
    ASSERT_TRUE(file.entries[0].entry.paramList2);
    ASSERT_TRUE(file.entries[0].entry.functionParameters);
    EXPECT_EQ(file.entries[0].entry.paramList2.get(), file.entries[0].entry.functionParameters.get());
    EXPECT_EQ(file.u32Lists.at(0x108U).get(), file.entries[0].entry.functionParameters.get());
    ASSERT_FALSE(file.sourceRanges.empty());
    std::size_t cursor = 0U;
    for (const auto& range : file.sourceRanges) {
        EXPECT_EQ(range.offset, cursor);
        cursor += range.size;
    }
    EXPECT_EQ(cursor, file.decodedBytes.size());
}

TEST(MldCanonical, WriterReturnsExactSourceAndRelocatesGrowingSharedList) {
    const auto bytes = makeBaseMld();
    auto file = MldParser{}.parseBytes(bytes);
    const auto unchanged = MldFileWriter{}.write(file);
    ASSERT_TRUE(unchanged.ok());
    ASSERT_EQ(unchanged.bytes.size(), bytes.size());
    for (std::size_t i = 0; i < bytes.size(); ++i) {
        ASSERT_EQ(unchanged.bytes[i], bytes[i]) << "first changed byte at 0x" << std::hex << i;
    }

    file.entries[0].entry.functionParameters->values.resize(40U, 0xAABBCCDDU);
    const auto changed = MldFileWriter{}.write(file);
    ASSERT_TRUE(changed.ok());
    const auto reparsed = MldParser{}.parseBytes(changed.bytes);
    ASSERT_EQ(reparsed.entries.size(), 1U);
    ASSERT_TRUE(reparsed.entries[0].entry.paramList2);
    ASSERT_TRUE(reparsed.entries[0].entry.functionParameters);
    EXPECT_EQ(reparsed.entries[0].entry.paramList2.get(), reparsed.entries[0].entry.functionParameters.get());
    EXPECT_EQ(reparsed.entries[0].entry.functionParameters->values.size(), 40U);
}

TEST(MldCanonical, WriterReusesVacatedKnownRangesBeforeGrowingOutput) {
    const auto source = makeBaseMld();
    auto file = MldParser{}.parseBytes(source);
    auto& entry = file.entries[0].entry;
    ASSERT_TRUE(entry.functionParameters);
    ASSERT_TRUE(entry.objectAddresses);
    entry.functionParameters->values.clear();
    entry.objectAddresses->values = { 0x300U };

    const auto written = MldFileWriter{}.write(file);
    ASSERT_TRUE(written.ok());
    EXPECT_EQ(written.bytes.size(), source.size());
    const auto objectListLayout = std::find_if(written.layout.begin(), written.layout.end(), [](const auto& item) {
        return item.kind == "u32-list" && item.sourceOffset == 0x118U;
    });
    ASSERT_NE(objectListLayout, written.layout.end());
    EXPECT_EQ(objectListLayout->outputOffset, 0x10CU);

    const auto reparsed = MldParser{}.parseBytes(written.bytes);
    ASSERT_TRUE(reparsed.entries[0].entry.functionParameters);
    ASSERT_TRUE(reparsed.entries[0].entry.objectAddresses);
    EXPECT_TRUE(reparsed.entries[0].entry.functionParameters->values.empty());
    EXPECT_EQ(reparsed.entries[0].entry.objectAddresses->values, (std::vector<std::uint32_t>{ 0x300U }));
}

TEST(MldCanonical, WriterRebuildsEditedGrndTopology) {
    auto file = MldParser{}.parseBytes(makeGrndMld());
    auto& resource = file.groundResources.at(0x180U);
    ASSERT_TRUE(resource.grnd.has_value());
    auto& data = *resource.grnd;
    ASSERT_EQ(data.mesh.indices.size(), 3U);
    data.mesh.indices.insert(data.mesh.indices.end(), data.mesh.indices.begin(), data.mesh.indices.begin() + 3);
    data.mesh.triangleMetadata.push_back(data.mesh.triangleMetadata.front());
    data.cells[0].references.push_back(spice::mld::model::GrndTriangleReference{ .meshTriangleIndex = 1U });
    const auto written = MldFileWriter{}.write(file);
    ASSERT_TRUE(written.ok());
    const auto reparsed = MldParser{}.parseBytes(written.bytes);
    ASSERT_TRUE(reparsed.groundResources.at(reparsed.entries[0].entry.groundAddresses->values[0]).grnd.has_value());
    EXPECT_EQ(reparsed.groundResources.at(reparsed.entries[0].entry.groundAddresses->values[0]).grnd->mesh.indices.size(), 6U);
}

TEST(MldCanonical, WriterPreservesBakedGrndPlacementWhenCanonicalizingToZeroTranslation) {
    const auto source = makeGrndMld({ 10.0F, 20.0F, -30.0F }, { -100.5F, 200.25F });
    auto file = MldParser{}.parseBytes(source);
    auto& data = *file.groundResources.at(0x180U).grnd;
    ASSERT_EQ(data.triangleSets.size(), 1U);
    EXPECT_FLOAT_EQ(data.triangleSets[0].localToResourceTranslation.x, 10.0F);
    EXPECT_FLOAT_EQ(data.triangleSets[0].verticesByFloatIndex.at(0U).position.x, 0.0F);
    ASSERT_EQ(data.mesh.vertices.size(), 3U);
    EXPECT_FLOAT_EQ(data.mesh.vertices[0].position.x, 10.0F);
    EXPECT_FLOAT_EQ(data.mesh.vertices[0].position.y, 20.0F);
    EXPECT_FLOAT_EQ(data.mesh.vertices[0].position.z, -30.0F);

    const auto unchanged = MldFileWriter{}.write(file);
    ASSERT_TRUE(unchanged.ok());
    EXPECT_EQ(unchanged.bytes, source);

    const auto converted = MldFileWriter{}.write(file, spice::mld::exporting::MldWriteOptions{
        .platform = spice::mld::model::TargetPlatform::Dreamcast,
    });
    ASSERT_TRUE(converted.ok());
    const auto convertedFile = MldParser{}.parseBytes(converted.bytes);
    const auto convertedAddress = convertedFile.entries[0].entry.groundAddresses->values[0];
    const auto& convertedData = *convertedFile.groundResources.at(convertedAddress).grnd;
    ASSERT_EQ(convertedData.triangleSets.size(), 1U);
    EXPECT_FLOAT_EQ(convertedData.triangleSets[0].localToResourceTranslation.x, 0.0F);
    EXPECT_FLOAT_EQ(convertedData.triangleSets[0].localToResourceTranslation.y, 0.0F);
    EXPECT_FLOAT_EQ(convertedData.triangleSets[0].localToResourceTranslation.z, 0.0F);
    EXPECT_EQ(positionBounds(convertedData.mesh.vertices), positionBounds(data.mesh.vertices));
    EXPECT_FLOAT_EQ(convertedData.gridOriginX, -100.5F);
    EXPECT_FLOAT_EQ(convertedData.gridOriginZ, 200.25F);

    data.mesh.triangleMetadata[0].rawU16[0] ^= 1U;
    const auto changed = MldFileWriter{}.write(file);
    ASSERT_TRUE(changed.ok());
    const auto reparsed = MldParser{}.parseBytes(changed.bytes);
    const auto address = reparsed.entries[0].entry.groundAddresses->values[0];
    const auto& rebuilt = *reparsed.groundResources.at(address).grnd;
    ASSERT_EQ(rebuilt.triangleSets.size(), 1U);
    EXPECT_FLOAT_EQ(rebuilt.triangleSets[0].localToResourceTranslation.x, 0.0F);
    EXPECT_FLOAT_EQ(rebuilt.triangleSets[0].localToResourceTranslation.y, 0.0F);
    EXPECT_FLOAT_EQ(rebuilt.triangleSets[0].localToResourceTranslation.z, 0.0F);
    EXPECT_FLOAT_EQ(rebuilt.gridOriginX, -100.5F);
    EXPECT_FLOAT_EQ(rebuilt.gridOriginZ, 200.25F);
    ASSERT_EQ(rebuilt.mesh.vertices.size(), 3U);
    EXPECT_FLOAT_EQ(rebuilt.mesh.vertices[0].position.x, 10.0F);
    EXPECT_FLOAT_EQ(rebuilt.mesh.vertices[0].position.y, 20.0F);
    EXPECT_FLOAT_EQ(rebuilt.mesh.vertices[0].position.z, -30.0F);
    EXPECT_EQ(rebuilt.mesh.triangleMetadata[0].rawU16[0], data.mesh.triangleMetadata[0].rawU16[0]);
}

TEST(MldCanonical, GrndGridHelperAssignsEveryTriangleForWriting) {
    auto file = MldParser{}.parseBytes(makeGrndMld());
    auto& data = *file.groundResources.at(0x180U).grnd;
    data.cells.clear();
    std::vector<std::string> diagnostics{};
    ASSERT_TRUE(spice::mld::model::assignGrndTrianglesToIntersectingCells(
        data,
        spice::mld::model::GrndGridAssignmentOptions{ .originX = 0.0F, .originZ = 0.0F },
        &diagnostics));
    ASSERT_EQ(data.cells.size(), 1U);
    ASSERT_EQ(data.cells[0].references.size(), 1U);
    EXPECT_EQ(data.cells[0].references[0].meshTriangleIndex, 0U);
    EXPECT_FLOAT_EQ(data.gridOriginX, 0.0F);
    EXPECT_FLOAT_EQ(data.gridOriginZ, 0.0F);
    EXPECT_TRUE(MldFileWriter{}.write(file).ok());
}

TEST(MldCanonical, WriterRebuildsEditedGobjTopologyAndUpdatesObjectPointer) {
    auto file = MldParser{}.parseBytes(makeGobjMld());
    auto& resource = file.groundResources.at(0x180U);
    ASSERT_TRUE(resource.gobj.has_value());
    auto& mesh = resource.gobj->nodes[0].streamMesh;
    ASSERT_EQ(mesh.indices.size(), 3U);
    mesh.indices.insert(mesh.indices.end(), mesh.indices.begin(), mesh.indices.begin() + 3);
    mesh.triangleMetadata.push_back(mesh.triangleMetadata.front());
    const auto written = MldFileWriter{}.write(file);
    ASSERT_TRUE(written.ok());
    const auto reparsed = MldParser{}.parseBytes(written.bytes);
    const auto newAddress = reparsed.entries[0].entry.objectAddresses->values[0];
    ASSERT_TRUE(reparsed.groundResources.at(newAddress).gobj.has_value());
    EXPECT_EQ(reparsed.groundResources.at(newAddress).gobj->nodes[0].streamMesh.indices.size(), 6U);
}

TEST(MldCanonical, WriterPreservesAndRebuildsNormalDiffuseGobj) {
    const auto source = makeGobjMld(true);
    auto file = MldParser{}.parseBytes(source);
    auto& resource = file.groundResources.at(0x180U);
    ASSERT_TRUE(resource.gobj.has_value());
    auto& node = resource.gobj->nodes[0];
    ASSERT_TRUE(node.attach.has_value());
    EXPECT_EQ(node.attach->vertexChunk.chunkType, 0x2AU);
    ASSERT_EQ(node.streamMesh.vertices.size(), 3U);
    ASSERT_TRUE(node.streamMesh.vertices[0].diffuseColor.has_value());

    const auto unchanged = MldFileWriter{}.write(file);
    ASSERT_TRUE(unchanged.ok());
    EXPECT_EQ(unchanged.bytes, source);

    node.streamMesh.vertices[0].diffuseColor = spice::mld::model::ColorRgba8{
        .r = 1U, .g = 2U, .b = 3U, .a = 4U,
    };
    const auto written = MldFileWriter{}.write(file);
    ASSERT_TRUE(written.ok());
    const auto reparsed = MldParser{}.parseBytes(written.bytes);
    const auto address = reparsed.entries[0].entry.objectAddresses->values[0];
    const auto& rebuiltNode = reparsed.groundResources.at(address).gobj->nodes[0];
    ASSERT_TRUE(rebuiltNode.attach.has_value());
    EXPECT_EQ(rebuiltNode.attach->vertexChunk.chunkType, 0x2AU);
    ASSERT_TRUE(rebuiltNode.streamMesh.vertices[0].diffuseColor.has_value());
    EXPECT_EQ(rebuiltNode.streamMesh.vertices[0].diffuseColor->r, 1U);
    EXPECT_EQ(rebuiltNode.streamMesh.vertices[0].diffuseColor->g, 2U);
    EXPECT_EQ(rebuiltNode.streamMesh.vertices[0].diffuseColor->b, 3U);
    EXPECT_EQ(rebuiltNode.streamMesh.vertices[0].diffuseColor->a, 4U);

    const auto gameCubeWritten = MldFileWriter{}.write(file, spice::mld::exporting::MldWriteOptions{
        .platform = spice::mld::model::TargetPlatform::GameCube,
        .compressAklz = false,
    });
    ASSERT_TRUE(gameCubeWritten.ok());
    const auto gameCubeFile = MldParser{}.parseBytes(gameCubeWritten.bytes);
    EXPECT_EQ(gameCubeFile.endian, Endian::Big);
    const auto gameCubeAddress = gameCubeFile.entries[0].entry.objectAddresses->values[0];
    const auto& gameCubeNode = gameCubeFile.groundResources.at(gameCubeAddress).gobj->nodes[0];
    ASSERT_TRUE(gameCubeNode.streamMesh.vertices[0].diffuseColor.has_value());
    EXPECT_EQ(gameCubeNode.streamMesh.vertices[0].diffuseColor->r, 1U);
    EXPECT_EQ(gameCubeNode.streamMesh.vertices[0].diffuseColor->g, 2U);
    EXPECT_EQ(gameCubeNode.streamMesh.vertices[0].diffuseColor->b, 3U);
    EXPECT_EQ(gameCubeNode.streamMesh.vertices[0].diffuseColor->a, 4U);

    const auto scene = spice::mld::parsing::Sa3dBlenderIrBuilder{}.build(reparsed);
    const auto mesh = std::find_if(scene.meshes.begin(), scene.meshes.end(), [](const auto& candidate) {
        return candidate.label.starts_with("GOBJ_");
    });
    ASSERT_NE(mesh, scene.meshes.end());
    ASSERT_FALSE(mesh->triangleSets.empty());
    ASSERT_FALSE(mesh->triangleSets[0].corners.empty());
    EXPECT_TRUE(mesh->triangleSets[0].corners[0].hasColor);

    auto invalid = reparsed;
    auto& invalidVertices = invalid.groundResources.at(address).gobj->nodes[0].streamMesh.vertices;
    invalidVertices[0].diffuseColor.reset();
    EXPECT_FALSE(MldFileWriter{}.write(invalid).ok());
}

TEST(MldCanonical, WriterPreservesAklzSourceAndSupportsDreamcastProjection) {
    const auto source = makeGrndMld();
    const auto compressed = spice::compression::aklz::compress(source);
    ASSERT_TRUE(compressed.ok());
    const auto compressedFile = MldParser{}.parseBytes(compressed.bytes);
    const auto preserved = MldFileWriter{}.write(compressedFile);
    ASSERT_TRUE(preserved.ok());
    EXPECT_EQ(preserved.bytes, compressed.bytes);

    const auto file = MldParser{}.parseBytes(source);
    const auto converted = MldFileWriter{}.write(file, spice::mld::exporting::MldWriteOptions{
        .platform = spice::mld::model::TargetPlatform::Dreamcast,
        .compressAklz = false,
    });
    ASSERT_TRUE(converted.ok());
    const auto reparsed = MldParser{}.parseBytes(converted.bytes);
    EXPECT_EQ(reparsed.endian, Endian::Little);
    const auto address = reparsed.entries[0].entry.groundAddresses->values[0];
    ASSERT_TRUE(reparsed.groundResources.at(address).grnd.has_value());
    EXPECT_EQ(reparsed.groundResources.at(address).grnd->mesh.indices.size(), 3U);
}

TEST(MldCanonical, WriterRejectsRelocationReferencedByUnknownRange) {
    auto bytes = makeBaseMld();
    writeU32(bytes, 0x150U, 0x108U);
    auto file = MldParser{}.parseBytes(bytes);
    file.entries[0].entry.functionParameters->values.resize(40U, 1U);
    const auto written = MldFileWriter{}.write(file);
    EXPECT_FALSE(written.ok());
    EXPECT_TRUE(written.bytes.empty());
}

TEST(MldCanonical, WriterRejectsReplacedReadOnlySa3dMotion) {
    auto file = MldParser{}.parseBytes(makeBaseMld());
    const auto original = std::make_shared<const spice::modeling::Animation::Motion>();
    spice::mld::model::MldMotionResource resource{};
    resource.sourceAddress = 0x200U;
    resource.blockOffset = 0x200U;
    resource.blockSize = 0x20U;
    resource.variants.push_back(spice::mld::model::MldMotionVariant{
        .motion = std::make_shared<const spice::modeling::Animation::Motion>(),
        .originalMotion = original,
    });
    file.motionResources.emplace(resource.sourceAddress, std::move(resource));

    const auto written = MldFileWriter{}.write(file);
    EXPECT_FALSE(written.ok());
    ASSERT_FALSE(written.diagnostics.empty());
    EXPECT_NE(written.diagnostics.front().message.find("read-only"), std::string::npos);
}

TEST(MldCanonical, CompatibilityParseMatchesExplicitProjection) {
    const auto bytes = makeGrndMld();
    const MldParser parser{};
    const auto file = parser.parseBytes(bytes);
    const auto projected = parser.project(file);
    const auto compatibility = parser.parse(bytes);
    ASSERT_EQ(projected.entryList.size(), compatibility.entryList.size());
    ASSERT_EQ(projected.world.grndSurfaces.size(), compatibility.world.grndSurfaces.size());
    ASSERT_TRUE(projected.blenderIrScene.has_value());
    ASSERT_TRUE(compatibility.blenderIrScene.has_value());
    EXPECT_EQ(
        spice::mld::exporting::BlenderIrJsonExporter{}.toJson(*projected.blenderIrScene),
        spice::mld::exporting::BlenderIrJsonExporter{}.toJson(*compatibility.blenderIrScene));
}

TEST(MldDocument, ImportsNeutralEditableStructureAndWritesWithExplicitTarget) {
    const auto source = makeBaseMld();
    auto imported = spice::mld::MldDocumentImporter::importBytes(source);
    ASSERT_TRUE(imported.ok());
    ASSERT_TRUE(imported.document.has_value());
    EXPECT_EQ(imported.receipt.platform, spice::mld::MldPlatform::GameCube);
    EXPECT_EQ(imported.receipt.wrapper, spice::mld::MldWrapper::Raw);
    ASSERT_EQ(imported.document->entries.size(), 1U);
    EXPECT_TRUE(imported.document->entries.front().id);
    EXPECT_EQ(imported.document->allocateEntryId().value, 2U);
    EXPECT_FALSE(imported.document->layout.empty());

    const auto projection = spice::mld::MldBlenderIrProjector::project(*imported.document);
    EXPECT_TRUE(projection.ok());

    imported.document->entries.front().functionName = "edited";
    const spice::mld::MldWriteTarget target{
        .platform = spice::mld::MldPlatform::GameCube,
        .wrapper = spice::mld::MldWrapper::Raw,
    };
    const auto validation = spice::mld::MldDocumentValidator::validate(
        *imported.document, target, &imported.receipt);
    ASSERT_TRUE(validation.ok());
    const auto written = spice::mld::MldDocumentWriter::write(
        *imported.document, target, &imported.receipt);
    ASSERT_TRUE(written.ok());

    const auto reparsed = spice::mld::MldDocumentImporter::importBytes(written.bytes);
    ASSERT_TRUE(reparsed.ok());
    ASSERT_TRUE(reparsed.document.has_value());
    EXPECT_EQ(reparsed.document->entries.front().functionName, "edited");
}

TEST(MldDocument, RequiresReceiptForOpaquePreservingWrites) {
    spice::mld::MldDocument document{};
    document.entries.push_back({ .id = spice::mld::MldEntryId{ 1U } });
    document.opaqueMembers.push_back({
        .id = spice::mld::MldOpaqueMemberId{ 1U },
        .role = "unknown",
        .payload = { { 1U, 2U, 3U } },
    });
    document.layout.push_back(document.entries.front().id);
    document.layout.push_back(document.opaqueMembers.front().id);
    const auto result = spice::mld::MldDocumentWriter::write(document, {
        .platform = spice::mld::MldPlatform::Dreamcast,
        .wrapper = spice::mld::MldWrapper::Raw,
    });
    EXPECT_FALSE(result.ok());
}

TEST(MldDocument, ConstructivelyWritesFullyDecodedContentWithoutAReceipt) {
    spice::mld::MldDocument document{};
    spice::mld::MldEntry entry{};
    entry.id = spice::mld::MldEntryId{ 1U };
    entry.entryId = 42U;
    entry.tableId = -7;
    entry.functionName = "constructive";
    document.entries.push_back(entry);
    document.layout.push_back(entry.id);

    const auto dreamcast = spice::mld::MldDocumentWriter::write(document, {
        .platform = spice::mld::MldPlatform::Dreamcast,
        .wrapper = spice::mld::MldWrapper::Raw,
    });
    ASSERT_TRUE(dreamcast.ok());
    const auto dreamcastParsed = spice::mld::MldDocumentImporter::importBytes(dreamcast.bytes);
    ASSERT_TRUE(dreamcastParsed.ok());
    ASSERT_TRUE(dreamcastParsed.document.has_value());
    ASSERT_EQ(dreamcastParsed.document->entries.size(), 1U);
    EXPECT_EQ(dreamcastParsed.document->entries.front().entryId, 42U);
    EXPECT_EQ(dreamcastParsed.document->entries.front().tableId, -7);
    EXPECT_EQ(dreamcastParsed.document->entries.front().functionName, "constructive");

    const auto gameCube = spice::mld::MldDocumentWriter::write(document, {
        .platform = spice::mld::MldPlatform::GameCube,
        .wrapper = spice::mld::MldWrapper::Aklz,
    });
    ASSERT_TRUE(gameCube.ok());
    const auto gameCubeParsed = spice::mld::MldDocumentImporter::importBytes(gameCube.bytes);
    ASSERT_TRUE(gameCubeParsed.ok());
    ASSERT_TRUE(gameCubeParsed.document.has_value());
    ASSERT_EQ(gameCubeParsed.document->entries.size(), 1U);
    EXPECT_EQ(gameCubeParsed.document->entries.front().entryId, 42U);
    EXPECT_EQ(gameCubeParsed.document->entries.front().tableId, -7);
    EXPECT_EQ(gameCubeParsed.document->entries.front().functionName, "constructive");
}

TEST(MldDocument, EditsSourceNeutralGrndContentAndRebuildsIt) {
    auto imported = spice::mld::MldDocumentImporter::importBytes(makeGrndMld());
    ASSERT_TRUE(imported.ok());
    ASSERT_TRUE(imported.document.has_value());
    ASSERT_EQ(imported.document->grounds.size(), 1U);
    auto* ground = std::get_if<spice::mld::MldGrndDocument>(&imported.document->grounds.front().payload);
    ASSERT_NE(ground, nullptr);
    ASSERT_EQ(ground->mesh.indices.size(), 3U);
    const auto originalIndices = ground->mesh.indices;
    ground->mesh.indices.insert(ground->mesh.indices.end(), originalIndices.begin(), originalIndices.end());
    ground->mesh.triangleMetadata.push_back(ground->mesh.triangleMetadata.front());
    ASSERT_FALSE(ground->cells.empty());
    ground->cells.front().triangleIndices.push_back(1U);

    const auto written = spice::mld::MldDocumentWriter::write(*imported.document, {
        .platform = spice::mld::MldPlatform::GameCube,
        .wrapper = spice::mld::MldWrapper::Raw,
    }, &imported.receipt);
    ASSERT_TRUE(written.ok());
    const auto reparsed = spice::mld::MldDocumentImporter::importBytes(written.bytes);
    ASSERT_TRUE(reparsed.ok());
    ASSERT_TRUE(reparsed.document.has_value());
    ASSERT_EQ(reparsed.document->grounds.size(), 1U);
    const auto* rebuilt = std::get_if<spice::mld::MldGrndDocument>(&reparsed.document->grounds.front().payload);
    ASSERT_NE(rebuilt, nullptr);
    EXPECT_EQ(rebuilt->mesh.indices.size(), 6U);
}

TEST(MldContainerRebuild, ReassemblesNewGroundUnitsAndRegeneratesTheirEntryReferences) {
    using namespace spice::mld;
    auto imported = MldDocumentImporter::importBytes(makeGrndMld());
    ASSERT_TRUE(imported.ok());
    auto& document = *imported.document;
    const auto originalEntry = document.entries.front().id;
    const auto copied = MldContainerEditor::insertEntry(document, document.entries.front(), 1U);
    ASSERT_TRUE(copied.ok());
    auto larger = document.grounds.front();
    auto& grnd = std::get<MldGrndDocument>(larger.payload);
    grnd.mesh.indices.insert(grnd.mesh.indices.end(), { 0U, 1U, 2U });
    grnd.mesh.triangleMetadata.push_back(grnd.mesh.triangleMetadata.front());
    grnd.cells.front().triangleIndices.push_back(1U);
    ASSERT_TRUE(MldContainerEditor::replaceGround(document, originalEntry, 0U, larger).ok());
    ASSERT_TRUE(MldContainerEditor::appendGround(document, originalEntry, larger).ok());
    for (const auto platform : { MldPlatform::GameCube, MldPlatform::Dreamcast }) {
        const auto written = MldDocumentWriter::write(document,
            { platform, MldWrapper::Raw, MldContainerLayout::Rebuild }, &imported.receipt);
        ASSERT_TRUE(written.ok());
        const auto check = MldParser{}.parseBytes(written.bytes);
        ASSERT_EQ(check.entries.size(), 2U);
        const auto& edited = check.entries[0].entry.groundAddresses->values;
        ASSERT_EQ(edited.size(), 2U);
        const auto unchanged = check.entries[1].entry.groundAddresses->values.front();
        EXPECT_NE(edited.front(), unchanged);
        EXPECT_EQ(check.groundResources.at(unchanged).grnd->mesh.indices.size(), 3U);
        EXPECT_EQ(check.groundResources.at(edited.front()).grnd->mesh.indices.size(), 6U);
        EXPECT_EQ(check.groundResources.at(edited.back()).grnd->mesh.indices.size(), 6U);
    }
}

TEST(MldDocument, ConstructivelyWritesAndRelocatesEditedTextureLists) {
    spice::mld::MldDocument document{};
    spice::mld::MldEntry entry{};
    entry.id = spice::mld::MldEntryId{ 1U };
    entry.entryId = 9U;
    entry.textureList = spice::mld::MldTextureListId{ 1U };
    document.entries.push_back(entry);
    document.textureLists.push_back({
        .id = spice::mld::MldTextureListId{ 1U },
        .names = { "first", "second" },
    });
    document.layout = { entry.id, spice::mld::MldTextureListId{ 1U } };

    const auto initial = spice::mld::MldDocumentWriter::write(document, {
        .platform = spice::mld::MldPlatform::Dreamcast,
        .wrapper = spice::mld::MldWrapper::Raw,
    });
    ASSERT_TRUE(initial.ok());
    auto imported = spice::mld::MldDocumentImporter::importBytes(initial.bytes);
    ASSERT_TRUE(imported.ok());
    ASSERT_TRUE(imported.document.has_value());
    ASSERT_EQ(imported.document->textureLists.size(), 1U);
    EXPECT_EQ(imported.document->textureLists.front().names,
        (std::vector<std::string>{ "first", "second" }));

    imported.document->textureLists.front().names.front() = std::string(80U, 'x');
    const auto edited = spice::mld::MldDocumentWriter::write(*imported.document, {
        .platform = spice::mld::MldPlatform::Dreamcast,
        .wrapper = spice::mld::MldWrapper::Raw,
    }, &imported.receipt);
    ASSERT_TRUE(edited.ok());
    const auto reparsed = spice::mld::MldDocumentImporter::importBytes(edited.bytes);
    ASSERT_TRUE(reparsed.ok());
    ASSERT_TRUE(reparsed.document.has_value());
    ASSERT_EQ(reparsed.document->textureLists.size(), 1U);
    EXPECT_EQ(reparsed.document->textureLists.front().names.front(), std::string(80U, 'x'));
    EXPECT_EQ(reparsed.document->textureLists.front().names.back(), "second");
}

TEST(MldMotionFrameProjector, ReportsIntrinsicSlotFailuresWithoutInferringAnOwner) {
    spice::mld::MldDocument document{};
    document.entries.push_back({
        .id = spice::mld::MldEntryId{ 1U },
        .motionSlots = {
            std::nullopt,
            spice::mld::MldMotionId{ 99U },
            spice::mld::MldMotionId{ 1U },
            spice::mld::MldMotionId{ 2U },
        },
    });
    document.motions.push_back({
        .id = spice::mld::MldMotionId{ 1U },
        .payload = spice::mld::MldOpaquePayload{ { 1U } },
    });
    document.motions.push_back({
        .id = spice::mld::MldMotionId{ 2U },
        .payload = spice::mld::MldDecodedMotion{ .kind = spice::modeling::MotionKind::Node },
    });

    const auto absent = spice::mld::MldMotionFrameProjector::project(
        document, spice::mld::MldEntryId{ 2U });
    EXPECT_FALSE(absent.entryId.has_value());
    EXPECT_TRUE(absent.slots.empty());
    EXPECT_FALSE(absent.ok());

    const auto projected = spice::mld::MldMotionFrameProjector::project(
        document, spice::mld::MldEntryId{ 1U });
    ASSERT_EQ(projected.slots.size(), 4U);
    EXPECT_EQ(projected.slots[0].status, spice::mld::MldMotionFrameSlotStatus::EmptySlot);
    EXPECT_EQ(projected.slots[1].status, spice::mld::MldMotionFrameSlotStatus::MissingMotion);
    EXPECT_EQ(projected.slots[2].status, spice::mld::MldMotionFrameSlotStatus::OpaqueMotion);
    EXPECT_EQ(projected.slots[3].status, spice::mld::MldMotionFrameSlotStatus::NoDecodedVariants);
    EXPECT_FALSE(projected.ok());
}

namespace {
std::vector<std::uint8_t> entryNativeModel(Endian endian) {
    std::vector<std::uint8_t> bytes(60U, 0U);
    std::copy_n("NJCM", 4U, bytes.begin());
    writeU32(bytes, 4U, 52U, endian);
    for (unsigned i = 0; i < 9U; ++i) writeU32(bytes, 16U + i * 4U, 0x3f812345U + i, endian);
    return bytes;
}
std::vector<std::uint8_t> entryNativeMotion(Endian endian, bool rotation = false) {
    std::vector<std::uint8_t> bytes(64U, 0U);
    std::copy_n("NMDM", 4U, bytes.begin());
    writeU32(bytes, 4U, 56U, endian);
    writeU32(bytes, 8U, 16U, endian);
    writeU32(bytes, 12U, 67U, endian);
    writeU16(bytes, 16U, rotation ? 2U : 1U, endian);
    writeU16(bytes, 18U, 0x81U, endian);
    writeU32(bytes, 20U, 0x12345678U, endian);
    writeU32(bytes, 24U, 24U, endian);
    writeU32(bytes, 28U, 2U, endian);
    for (unsigned key = 0; key < 2U; ++key) {
        writeU32(bytes, 32U + key * 16U, key ? 61U : 3U, endian);
        for (unsigned i = 0; i < 3U; ++i) writeU32(bytes, 36U + key * 16U + i * 4U, 0x3f123456U + i, endian);
    }
    return bytes;
}
spice::mld::MldDocument entryTransferDocument(Endian endian, bool rotation = false) {
    using namespace spice::mld;
    MldDocument document;
    const auto model = spice::modeling::ModelDocumentCodec::decode(entryNativeModel(endian));
    EXPECT_TRUE(model.ok());
    spice::modeling::MotionDecodeContext context{ .targetLayout = {{{0U, {}, {}}}} };
    const auto motion = spice::modeling::MotionDocumentCodec::decode(entryNativeMotion(endian, rotation), context);
    EXPECT_TRUE(motion.ok());
    document.objects.push_back({ MldObjectId{1}, model.document });
    document.motions.push_back({ MldMotionId{1}, MldDecodedMotion{spice::modeling::MotionKind::Node,
        {{MldMotionVariantId{1}, motion.document}}} });
    document.entries.push_back({ .id = MldEntryId{1}, .entryId = 0x12345678U, .tableId = -7,
        .functionName = "testEntry", .functionParameters = {0x12345678U},
        .objectSlots = {MldObjectId{1}, std::nullopt, MldObjectId{1}},
        .motionSlots = {MldMotionId{1}, std::nullopt, MldMotionId{1}},
        .presentEmptyLists = {.groundLinks = true} });
    document.layout = {MldEntryId{1}, MldObjectId{1}, MldMotionId{1}};
    return document;
}
std::string entryDiagnostics(const auto& result) {
    std::string text;
    for (const auto& diagnostic : result.diagnostics) text += "\n" + diagnostic.message;
    return text;
}
}

TEST(MldEntryImport, DetachedPackagePreservesAliasesHolesAndReplacementIndependence) {
    using namespace spice::mld;
    const auto package = [] {
        auto source = entryTransferDocument(Endian::Big);
        source.entries.front().nativeOpaqueBytes[3] = 0xA5U;
        return MldContainerEditor::packageEntry(source, source.entries.front().id);
    }();
    ASSERT_TRUE(package.ok()) << entryDiagnostics(package);
    auto destination = entryTransferDocument(Endian::Big);
    const auto original = destination.entries.front();
    const auto result = MldContainerEditor::importEntry(destination, *package.package, 0U);
    ASSERT_TRUE(result.ok()) << entryDiagnostics(result);
    EXPECT_NE(*result.id, original.id);
    ASSERT_EQ(destination.entries.size(), 2U);
    const auto& imported = destination.entries.front();
    EXPECT_EQ(imported.objectSlots[0], imported.objectSlots[2]);
    EXPECT_FALSE(imported.objectSlots[1]);
    EXPECT_EQ(imported.motionSlots[0], imported.motionSlots[2]);
    EXPECT_NE(imported.objectSlots[0], original.objectSlots[0]);
    EXPECT_NE(imported.motionSlots[0], original.motionSlots[0]);
    EXPECT_EQ(imported.entryId, original.entryId);
    EXPECT_EQ(imported.nativeOpaqueBytes[3], 0xA5U);
    EXPECT_TRUE(imported.presentEmptyLists.groundLinks);
    EXPECT_EQ(destination.objects.size(), 2U);
    EXPECT_EQ(destination.motions.size(), 2U);
    const auto object = MldContainerEditor::packageObject(destination, *imported.objectSlots.front());
    ASSERT_TRUE(object);
    ASSERT_TRUE(MldContainerEditor::replaceObject(destination, *result.id, 0U, *object).ok());
    EXPECT_EQ(destination.entries.back().objectSlots, original.objectSlots);
    EXPECT_NE(destination.entries.front().objectSlots[0], destination.entries.front().objectSlots[2]);
    const auto written = MldDocumentWriter::write(destination, {MldPlatform::GameCube, MldWrapper::Raw});
    ASSERT_TRUE(written.ok()) << entryDiagnostics(written);
    const auto check = MldDocumentImporter::importBytes(written.bytes);
    ASSERT_TRUE(check.ok()) << entryDiagnostics(check);
    EXPECT_EQ(check.document->entries.front().nativeOpaqueBytes[3], 0xA5U);
    EXPECT_TRUE(check.document->entries.front().presentEmptyLists.groundLinks);
}

TEST(MldEntryImport, RemapsBothTextureListsAndCopiesOnlyReferencedImages) {
    using namespace spice::mld;
    auto source = entryTransferDocument(Endian::Big);
    source.textureLists = {{MldTextureListId{1}, {"shared", "shared"}}, {MldTextureListId{2}, {"shared"}}};
    source.entries.front().textureList = MldTextureListId{1};
    source.objects.front().textureList = MldTextureListId{2};
    source.textureArchives.push_back({MldTextureArchiveId{1}, {
        {.id = MldTextureId{1}, .name = "shared", .encodedBytes = {1,2,3}},
        {.id = MldTextureId{2}, .name = "unrelated", .encodedBytes = {4,5,6}}}});
    source.layout.insert(source.layout.end(), {MldTextureListId{1}, MldTextureListId{2}, MldTextureArchiveId{1}});
    const auto package = MldContainerEditor::packageEntry(source, source.entries.front().id);
    ASSERT_TRUE(package.ok()) << entryDiagnostics(package);
    auto destination = source;
    const auto added = MldContainerEditor::importEntry(destination, *package.package, 1U, {.entryId = 99U, .tableId = 9});
    ASSERT_TRUE(added.ok()) << entryDiagnostics(added);
    EXPECT_EQ(destination.entries.back().entryId, 99U);
    EXPECT_EQ(destination.entries.back().tableId, 9);
    ASSERT_EQ(destination.textureArchives.front().textures.size(), 3U);
    const auto& image = destination.textureArchives.front().textures.back();
    EXPECT_EQ(image.name, "shared_mld1");
    EXPECT_EQ(image.encodedBytes, source.textureArchives.front().textures.front().encodedBytes);
    EXPECT_EQ(destination.textureLists[2].names, (std::vector<std::string>{image.name, image.name}));
    EXPECT_EQ(destination.textureLists[3].names, (std::vector<std::string>{image.name}));
    EXPECT_NE(destination.entries.back().textureList, destination.objects.back().textureList);
    EXPECT_EQ(destination.textureLists.front().names, source.textureLists.front().names);
    EXPECT_TRUE(destination.objects.back().nativeSource == std::nullopt);
}

TEST(MldEntryImport, RejectsMissingAmbiguousDependenciesAndAtomicInvalidDestination) {
    using namespace spice::mld;
    auto source = entryTransferDocument(Endian::Big);
    source.objects.clear();
    EXPECT_FALSE(MldContainerEditor::packageEntry(source, source.entries.front().id).ok());
    source = entryTransferDocument(Endian::Big);
    source.textureLists.push_back({MldTextureListId{1}, {"missing"}});
    source.layout.push_back(MldTextureListId{1});
    source.entries.front().textureList = MldTextureListId{1};
    EXPECT_FALSE(MldContainerEditor::packageEntry(source, source.entries.front().id).ok());
    source.textureArchives.push_back({MldTextureArchiveId{1}, {
        {.id = MldTextureId{1}, .name = "missing"}, {.id = MldTextureId{2}, .name = "missing"}}});
    EXPECT_FALSE(MldContainerEditor::packageEntry(source, source.entries.front().id).ok());
    source = entryTransferDocument(Endian::Big);
    const auto package = MldContainerEditor::packageEntry(source, source.entries.front().id);
    ASSERT_TRUE(package.ok());
    auto destination = source;
    destination.entries.front().functionName = std::string(21U, 'x');
    const auto layout = destination.layout;
    const auto objects = destination.objects.size();
    EXPECT_FALSE(MldContainerEditor::importEntry(destination, *package.package, 1U).ok());
    EXPECT_EQ(destination.layout, layout);
    EXPECT_EQ(destination.objects.size(), objects);
    EXPECT_EQ(destination.entries.size(), 1U);
    EXPECT_FALSE(MldContainerEditor::importEntry(destination, *package.package, 2U).ok());
}

TEST(MldNativePreparation, WritesExpectedTargetBytesInBothDirectionsAndWriterPaths) {
    using namespace spice::mld;
    for (const auto order : {Endian::Big, Endian::Little}) {
        const auto source = entryTransferDocument(order);
        const auto sourceTarget = order == Endian::Big ? MldPlatform::GameCube : MldPlatform::Dreamcast;
        const auto target = order == Endian::Big ? MldPlatform::Dreamcast : MldPlatform::GameCube;
        const auto targetOrder = order == Endian::Big ? Endian::Little : Endian::Big;
        const auto original = MldDocumentWriter::write(source, {sourceTarget, MldWrapper::Raw});
        ASSERT_TRUE(original.ok()) << entryDiagnostics(original);
        const auto imported = MldDocumentImporter::importBytes(original.bytes);
        ASSERT_TRUE(imported.ok()) << entryDiagnostics(imported);
        for (auto layout : {MldContainerLayout::Automatic, MldContainerLayout::Rebuild}) {
            const auto output = MldDocumentWriter::write(*imported.document, {target, MldWrapper::Raw, layout}, &imported.receipt);
            ASSERT_TRUE(output.ok()) << entryDiagnostics(output);
            const auto parsed = MldParser{}.parseBytes(output.bytes);
            ASSERT_EQ(parsed.objectResources.size(), 1U);
            ASSERT_EQ(parsed.motionResources.size(), 1U);
            EXPECT_EQ(parsed.objectResources.begin()->second.rawBytes, entryNativeModel(targetOrder));
            EXPECT_EQ(parsed.motionResources.begin()->second.rawBytes, entryNativeMotion(targetOrder));
            EXPECT_EQ(parsed.entries.front().entry.objectAddresses->values[0], parsed.entries.front().entry.objectAddresses->values[2]);
            const auto roundTrip = MldDocumentImporter::importBytes(output.bytes);
            ASSERT_TRUE(roundTrip.ok()) << entryDiagnostics(roundTrip);
            const auto restored = MldDocumentWriter::write(*roundTrip.document,
                {sourceTarget, MldWrapper::Raw, MldContainerLayout::Rebuild}, &roundTrip.receipt);
            ASSERT_TRUE(restored.ok()) << entryDiagnostics(restored);
            const auto reverse = MldParser{}.parseBytes(restored.bytes);
            EXPECT_EQ(reverse.objectResources.begin()->second.rawBytes, entryNativeModel(order));
            EXPECT_EQ(reverse.motionResources.begin()->second.rawBytes, entryNativeMotion(order));
            const auto repeat = MldDocumentWriter::write(*imported.document, {target, MldWrapper::Raw, layout}, &imported.receipt);
            EXPECT_EQ(repeat.bytes, output.bytes);
        }
        EXPECT_EQ(spice::modeling::ModelDocumentCodec::encode(**std::get_if<std::shared_ptr<const spice::modeling::ModelDocument>>(
            &source.objects.front().payload)).bytes, entryNativeModel(order));
    }
}

TEST(MldNativePreparation, MissingContextOrUnknownNativeBytesFailWithoutOutput) {
    using namespace spice::mld;
    auto document = entryTransferDocument(Endian::Big);
    document.motions.front().payload = MldOpaquePayload{entryNativeMotion(Endian::Big)};
    const auto source = std::get<MldOpaquePayload>(document.motions.front().payload).bytes;
    const auto failed = MldDocumentWriter::write(document, {MldPlatform::Dreamcast, MldWrapper::Raw, MldContainerLayout::Rebuild});
    EXPECT_FALSE(failed.ok()); EXPECT_TRUE(failed.bytes.empty());
    EXPECT_EQ(std::get<MldOpaquePayload>(document.motions.front().payload).bytes, source);
    document.objects.front().payload = MldOpaquePayload{{'B','A','D','!',0,0,0,0}};
    EXPECT_FALSE(MldDocumentWriter::write(document, {MldPlatform::Dreamcast, MldWrapper::Raw, MldContainerLayout::Rebuild}).ok());
    const auto preserved = MldDocumentWriter::write(document,
        {MldPlatform::Dreamcast, MldWrapper::Raw, MldContainerLayout::Rebuild, MldNativeWriteMode::Preserve});
    EXPECT_TRUE(preserved.ok()) << entryDiagnostics(preserved);
}

TEST(MldNativePreparation, ConflictingMotionInterpretationsReturnNoBytes) {
    using namespace spice::mld;
    auto document = entryTransferDocument(Endian::Big, true);
    spice::modeling::MotionDecodeContext context{
        .targetLayout = {{{0U, {}, {}}}}, .eulerWidth = spice::modeling::Animation::EulerRecordWidth::Short16};
    const auto shortDocument = spice::modeling::MotionDocumentCodec::decode(entryNativeMotion(Endian::Big, true), context);
    ASSERT_TRUE(shortDocument.ok());
    std::get<MldDecodedMotion>(document.motions.front().payload).variants.push_back({MldMotionVariantId{2}, shortDocument.document});
    const auto output = MldDocumentWriter::write(document, {MldPlatform::Dreamcast, MldWrapper::Raw});
    EXPECT_FALSE(output.ok()); EXPECT_TRUE(output.bytes.empty());
    EXPECT_NE(entryDiagnostics(output).find("native target preparation failed"), std::string::npos);
}

TEST(MldEntryImport, TexturesRemainExactAndTranscodingCanBeDisabled) {
    using namespace spice::mld;
    auto source = entryTransferDocument(Endian::Big);
    spice::gvm::model::RgbaImage image{.width = 4U, .height = 4U, .rgba8 = std::vector<std::uint8_t>(64U, 0xACU)};
    const auto gvr = spice::gvm::encoding::encodeRgba8Gvr(image);
    ASSERT_FALSE(gvr.empty());
    source.textureLists.push_back({MldTextureListId{1}, {"image"}});
    source.entries.front().textureList = MldTextureListId{1};
    source.objects.front().textureList = MldTextureListId{1};
    source.textureArchives.push_back({MldTextureArchiveId{1}, {{.id = MldTextureId{1},
        .encoding = model::MldTextureEncoding::Gvr, .name = "image", .encodedBytes = gvr}}});
    source.layout.insert(source.layout.end(), {MldTextureListId{1}, MldTextureArchiveId{1}});
    const auto original = MldDocumentWriter::write(source, {MldPlatform::GameCube, MldWrapper::Raw});
    ASSERT_TRUE(original.ok()) << entryDiagnostics(original);
    const auto imported = MldDocumentImporter::importBytes(original.bytes);
    ASSERT_TRUE(imported.ok()) << entryDiagnostics(imported);
    const auto package = MldContainerEditor::packageEntry(*imported.document, imported.document->entries.front().id);
    ASSERT_TRUE(package.ok()) << entryDiagnostics(package);
    MldDocument destination;
    ASSERT_TRUE(MldContainerEditor::importEntry(destination, *package.package, 0U).ok());
    const auto output = MldDocumentWriter::write(destination, {MldPlatform::GameCube, MldWrapper::Raw});
    ASSERT_TRUE(output.ok()) << entryDiagnostics(output);
    const auto check = MldDocumentImporter::importBytes(output.bytes);
    ASSERT_TRUE(check.ok());
    EXPECT_EQ(check.document->textureArchives.front().textures.front().encodedBytes, gvr);
    EXPECT_EQ(destination.entries.front().textureList == destination.objects.front().textureList,
        imported.document->entries.front().textureList == imported.document->objects.front().textureList);
    MldWriteTarget disabled{MldPlatform::Dreamcast, MldWrapper::Raw};
    disabled.textureOptions.allowTranscoding = false;
    const auto failed = MldDocumentWriter::write(destination, disabled);
    EXPECT_FALSE(failed.ok()); EXPECT_TRUE(failed.bytes.empty());
    EXPECT_NE(entryDiagnostics(failed).find("transcoding_disabled"), std::string::npos);
    const auto converted = MldDocumentWriter::write(destination, {MldPlatform::Dreamcast, MldWrapper::Raw});
    ASSERT_TRUE(converted.ok()) << entryDiagnostics(converted);
    const auto target = MldDocumentImporter::importBytes(converted.bytes);
    ASSERT_TRUE(target.ok()) << entryDiagnostics(target);
    EXPECT_FALSE(target.document->entries.front().objectSlots.empty());
    EXPECT_FALSE(target.document->entries.front().motionSlots.empty());
    EXPECT_EQ(target.document->textureArchives.front().textures.front().encoding, model::MldTextureEncoding::Pvr);
    EXPECT_EQ(target.document->entries.front().textureList == target.document->objects.front().textureList,
        destination.entries.front().textureList == destination.objects.front().textureList);
    EXPECT_EQ(destination.textureArchives.front().textures.front().encodedBytes, gvr);
}

TEST(MldEntryImport, EmptyAndGroundEntriesRoundTripWithFreshGroundIdentities) {
    using namespace spice::mld;
    auto imported = MldDocumentImporter::importBytes(makeGrndMld());
    ASSERT_TRUE(imported.ok());
    ASSERT_FALSE(imported.document->grounds.empty());
    const auto package = MldContainerEditor::packageEntry(*imported.document, imported.document->entries.front().id);
    ASSERT_TRUE(package.ok()) << entryDiagnostics(package);
    auto destination = *imported.document;
    const auto result = MldContainerEditor::importEntry(destination, *package.package, 1U);
    ASSERT_TRUE(result.ok()) << entryDiagnostics(result);
    EXPECT_NE(destination.entries.front().groundSlots.front(), destination.entries.back().groundSlots.front());
    const auto output = MldDocumentWriter::write(destination,
        {MldPlatform::Dreamcast, MldWrapper::Raw, MldContainerLayout::Rebuild}, &imported.receipt);
    ASSERT_TRUE(output.ok()) << entryDiagnostics(output);
    const auto check = MldDocumentImporter::importBytes(output.bytes);
    ASSERT_TRUE(check.ok()); EXPECT_EQ(check.document->entries.size(), 2U);
    MldDocument emptySource;
    ASSERT_TRUE(MldContainerEditor::insertEntry(emptySource, {}, 0U).ok());
    const auto emptyPackage = MldContainerEditor::packageEntry(emptySource, emptySource.entries.front().id);
    ASSERT_TRUE(emptyPackage.ok());
    MldDocument emptyDestination;
    ASSERT_TRUE(MldContainerEditor::importEntry(emptyDestination, *emptyPackage.package, 0U).ok());
    const auto emptyBytes = MldDocumentWriter::write(emptyDestination, {MldPlatform::GameCube, MldWrapper::Raw});
    ASSERT_TRUE(emptyBytes.ok());
    EXPECT_EQ(MldDocumentImporter::importBytes(emptyBytes.bytes).document->entries.size(), 1U);
}

TEST(MldNativePreparation, ConvertsWrappedUnitsAndPofWhileRetainingOwnedAttachments) {
    using namespace spice::mld;
    for (const auto sourceOrder : {Endian::Big, Endian::Little}) {
        auto model = entryNativeModel(sourceOrder);
        model.resize(72U, 0U);
        std::copy_n("POF0", 4U, model.begin() + 60U);
        writeU32(model, 64U, 4U, sourceOrder);
        std::vector<std::uint8_t> wrapped(124U, 0U);
        writeU32(wrapped, 0U, 48U, sourceOrder);
        writeU32(wrapped, 4U, 124U, sourceOrder);
        writeU32(wrapped, 8U, 16U, sourceOrder);
        writeU32(wrapped, 12U, 0x12345678U, sourceOrder);
        std::copy_n("NJTL", 4U, wrapped.begin() + 16U);
        writeU32(wrapped, 20U, 8U, sourceOrder);
        std::copy_n("POF0", 4U, wrapped.begin() + 32U);
        writeU32(wrapped, 36U, 4U, sourceOrder);
        wrapped[44U] = 0xA5U;
        std::copy(model.begin(), model.end(), wrapped.begin() + 48U);
        wrapped[120U] = 0x5AU;
        MldDocument document;
        document.entries.push_back({.id = MldEntryId{1}, .objectSlots = {MldObjectId{1}}, .textureList = MldTextureListId{1}});
        document.objects.push_back({.id = MldObjectId{1}, .payload = MldOpaquePayload{wrapped},
            .textureList = MldTextureListId{1}, .wrapperEndian = sourceOrder});
        document.textureLists.push_back({.id = MldTextureListId{1}});
        document.layout = {MldEntryId{1}, MldObjectId{1}, MldTextureListId{1}};
        const auto package = MldContainerEditor::packageEntry(document, MldEntryId{1});
        ASSERT_TRUE(package.ok()) << entryDiagnostics(package);
        MldDocument destination;
        ASSERT_TRUE(MldContainerEditor::importEntry(destination, *package.package, 0U).ok());
        const auto target = sourceOrder == Endian::Big ? MldPlatform::Dreamcast : MldPlatform::GameCube;
        const auto targetOrder = sourceOrder == Endian::Big ? Endian::Little : Endian::Big;
        const auto output = MldDocumentWriter::write(destination, {target, MldWrapper::Raw, MldContainerLayout::Rebuild});
        ASSERT_TRUE(output.ok()) << entryDiagnostics(output);
        const auto check = MldParser{}.parseBytes(output.bytes);
        ASSERT_EQ(check.objectResources.size(), 1U);
        const auto& object = check.objectResources.begin()->second;
        const auto& bytes = object.rawBytes;
        EXPECT_NE(std::find(bytes.begin(), bytes.end(), 0xA5U), bytes.end());
        EXPECT_NE(std::find(bytes.begin(), bytes.end(), 0x5AU), bytes.end());
        EXPECT_EQ(spice::root::EndianReader(bytes, targetOrder).read_u32(12U), 0x12345678U);
        const auto modelOffset = spice::root::EndianReader(bytes, targetOrder).read_u32(0U);
        auto expected = entryNativeModel(targetOrder);
        expected.resize(72U, 0U);
        std::copy_n("POF0", 4U, expected.begin() + 60U);
        writeU32(expected, 64U, 4U, targetOrder);
        EXPECT_TRUE(std::equal(expected.begin(), expected.end(), bytes.begin() + modelOffset));
        EXPECT_EQ(std::get<MldOpaquePayload>(document.objects.front().payload).bytes, wrapped);
    }
}

namespace {

using namespace spice::mld;

TEST(MldFieldEvidence, IndependentCountsAndBoundedPrefixes) {
    using Status = MldFieldListStatus;
    for (const auto ground : {false, true}) {
        auto bytes = makeBaseMld();
        writeU32(bytes, ground ? 0x38 : 0x34, 0x338);
        writeU32(bytes, 0x338, 3);
        writeU32(bytes, 0x33c, 0x12345678);
        writeU32(bytes, 0x2c, 0);
        writeU32(bytes, 0x100, 1);
        writeU32(bytes, 0x104, 0x98765432);
        writeU32(bytes, 0x128, 1);
        writeU32(bytes, 0x12c, 0);
        auto input = MldDocumentImporter::importBytes(bytes);
        ASSERT_TRUE(input.document);
        EXPECT_FALSE(input.document->entries.at(0).sourceListsComplete);
        const auto result = MldFieldEvidenceProjector::project(*input.document, input.receipt);
        ASSERT_EQ(result.bindingStatus, MldSourceBindingStatus::Matched);
        const auto& row = result.entries.at(0);
        EXPECT_EQ(row.parameterList2.status, Status::Absent);
        EXPECT_EQ(row.functionParameters.words, (std::vector<std::uint32_t>{11, 22}));
        EXPECT_EQ(row.groundLinks.words, (std::vector<std::uint32_t>{0x98765432}));
        EXPECT_EQ(row.motionSlots.status, Status::PresentNonempty);
        EXPECT_EQ(row.motionSlots.sourceSlots.at(0), std::nullopt);
        EXPECT_EQ(row.groundSlots.status, ground ? Status::TruncatedValues : Status::PresentEmpty);
        EXPECT_EQ(row.objectSlots.status, ground ? Status::PresentEmpty : Status::TruncatedValues);
        const MldFieldListEvidence& broken = ground ? static_cast<const MldFieldListEvidence&>(row.groundSlots)
            : static_cast<const MldFieldListEvidence&>(row.objectSlots);
        EXPECT_EQ(broken.pointer, 0x338U);
        EXPECT_EQ(broken.declaredCount, 3U);
        EXPECT_EQ(broken.decodedCount(), 1U);
        EXPECT_EQ(broken.words.front(), 0x12345678U);
        EXPECT_FALSE(broken.stale);
    }
    auto bytes = makeBaseMld();
    writeU32(bytes, 0x28, 0x1000);
    writeU32(bytes, 0x2c, 0x33f);
    writeU32(bytes, 0x108, 0xffffffffU);
    const auto input = MldDocumentImporter::importBytes(bytes);
    ASSERT_TRUE(input.document);
    const auto result = MldFieldEvidenceProjector::project(*input.document, input.receipt);
    const auto& row = result.entries.at(0);
    EXPECT_EQ(row.groundLinks.status, Status::PointerOutOfBounds);
    EXPECT_EQ(row.parameterList2.status, Status::TruncatedCount);
    EXPECT_EQ(row.functionParameters.status, Status::ExcessiveCount);
    EXPECT_TRUE(row.functionParameters.words.empty());
}

TEST(MldFieldEvidence, SlotIdentityHolesAndAllLinkWordsSurvive) {
    auto bytes = makeGrndMld();
    std::copy_n(bytes.begin() + 0x180, 0xd8, bytes.begin() + 0x258);
    writeU32(bytes, 0x38, 0x130);
    writeList(bytes, 0x130, std::array<std::uint32_t, 4>{0x180, 0, 0x180, 0x258});
    writeU32(bytes, 0x28, 0x90);
    std::vector<std::uint32_t> links(18, 0x87764321U);
    links[16] = 0x12345678;
    writeList(bytes, 0x90, links);
    const auto input = MldDocumentImporter::importBytes(bytes);
    ASSERT_TRUE(input.document);
    const auto result = MldFieldEvidenceProjector::project(*input.document, input.receipt);
    const auto& row = result.entries.at(0);
    EXPECT_EQ(row.groundLinks.words, links);
    ASSERT_EQ(row.groundSlots.sourceSlots.size(), 4U);
    const auto& ids = row.groundSlots.sourceSlots;
    ASSERT_TRUE(ids[0]);
    EXPECT_FALSE(ids[1]);
    EXPECT_EQ(ids[0], ids[2]);
    ASSERT_TRUE(ids[3]);
    EXPECT_NE(ids[0], ids[3]);
    EXPECT_EQ(result.grounds.size(), 2U);
}

std::vector<std::uint8_t> sparseGrnd() {
    constexpr std::size_t base = 0x180;
    auto bytes = makeBaseMld(base);
    std::fill_n(bytes.begin() + base, 0xc8, 0);
    writeTag(bytes, base, "GRND");
    writeU32(bytes, base + 4, 0xc8);
    writeU32(bytes, base + 0x10, 0x20);
    writeU32(bytes, base + 0x14, 0x88);
    writeU16(bytes, base + 0x20, 5);
    writeU16(bytes, base + 0x22, 1);
    writeU16(bytes, base + 0x24, 10);
    writeU16(bytes, base + 0x26, 10);
    writeU16(bytes, base + 0x28, 2);
    writeU16(bytes, base + 0x2a, 4);
    writeF32(bytes, base + 0x48, 12.0F);
    writeU32(bytes, base + 0x54, 0x1c);
    writeU32(bytes, base + 0x58, 8);
    writeU32(bytes, base + 0x5c, 1);
    writeU16(bytes, base + 0x60, 3);
    for (std::size_t i = 0; i < 3; ++i) {
        writeU16(bytes, base + 0x64 + 4*i, static_cast<std::uint16_t>(2 + i*3));
        writeF32(bytes, base + 0x78 + 12*i, static_cast<float>(i));
    }
    writeU16(bytes, base + 0x6e, 0x8123);
    writeU32(bytes, base + 0x70, 0x000a0022);
    writeU32(bytes, base + 0x74, 3U << 16);
    writeU32(bytes, base + 0x9c, 1);
    writeU32(bytes, base + 0xa0, 0x1c);
    writeU32(bytes, base + 0xa4, 2);
    writeU32(bytes, base + 0xa8, 0x18);
    writeU32(bytes, base + 0xb4, 1);
    writeU32(bytes, base + 0xbc, 0x00010001);
    writeU32(bytes, base + 0xc0, 0x00010001);
    writeU32(bytes, base + 0xc4, 0x00018001);
    return bytes;
}

TEST(MldFieldEvidence, GrndDistinguishesMissingEmptyPartialAndRepeatedReferences) {
    using Cell = model::GrndCellStatus;
    const auto input = MldDocumentImporter::importBytes(sparseGrnd());
    ASSERT_TRUE(input.document);
    const auto result = MldFieldEvidenceProjector::project(*input.document, input.receipt);
    const auto& evidence = result.grounds.at(0);
    EXPECT_EQ(evidence.coverage, model::GroundCoverage::Partial);
    EXPECT_EQ(evidence.grid.expectedCells, 5U);
    EXPECT_EQ(evidence.grid.declaredCells, 4U);
    EXPECT_EQ(evidence.grid.sets.at(0), model::GrndSetStatus::Null);
    EXPECT_EQ(evidence.grid.sets.at(1), model::GrndSetStatus::Populated);
    EXPECT_EQ(evidence.cellStatus(0), Cell::Complete);
    EXPECT_EQ(evidence.cellStatus(1), Cell::Partial);
    EXPECT_EQ(evidence.cellStatus(2), Cell::Empty);
    EXPECT_EQ(evidence.cellStatus(3), Cell::InvalidPointer);
    EXPECT_EQ(evidence.cellStatus(4), Cell::Missing);
    EXPECT_EQ(evidence.cells[0].references.at(0).meshTriangleIndex, 0U);
    const auto& cell = evidence.cells[1];
    EXPECT_EQ(cell.declaredReferences, 2U);
    ASSERT_EQ(cell.references.size(), 2U);
    EXPECT_EQ(cell.references[0].meshTriangleIndex, 0U);
    EXPECT_EQ(cell.references[1].streamIndex, 0x8001);
    EXPECT_FALSE(cell.references[1].meshTriangleIndex);
    EXPECT_EQ(cell.references[1].resolution, model::GrndReferenceStatus::SignedDomain);
    EXPECT_EQ(evidence.triangles.at(0).triangleSet, 1U);
    const auto& mesh = std::get<MldGrndDocument>(input.document->grounds.at(0).payload).mesh;
    EXPECT_FLOAT_EQ(mesh.vertices.at(mesh.indices.at(0)).position.x, 14.0F);
    EXPECT_FALSE(mesh.vertices.at(0).hasNormal);
    EXPECT_EQ(mesh.triangleMetadata.at(0).rawU16[2], 0x8123);
}

TEST(MldFieldEvidence, GrndChecksStripBoundariesAndKeepsReadablePrefixes) {
    auto bytes = sparseGrnd();
    constexpr auto base = 0x180;
    const auto decode = [&] { return parsing::GrndParser{}.decode(std::span(bytes).subspan(base)); };
    writeU32(bytes, base + 0xa4, 4);
    writeU32(bytes, base + 0xc4, 0x00010000);
    auto data = decode().data;
    EXPECT_TRUE(data.triangleSets.at(0).streamEntries.empty());
    const auto& cell = data.cells.at(1);
    EXPECT_EQ(cell.status, model::GrndCellStatus::Truncated);
    EXPECT_EQ(cell.references.size(), 2U);
    EXPECT_EQ(cell.references.at(1).resolution, model::GrndReferenceStatus::OutsideStrip);
    writeU32(bytes, base + 0x14, 0);
    data = decode().data;
    EXPECT_FALSE(data.gridCoverage.tablePresent);
    EXPECT_TRUE(data.cells.empty());
    EXPECT_EQ(data.coverage, model::GroundCoverage::Partial);
    writeU32(bytes, base + 0x14, 0x88);
    writeU32(bytes, base + 4, 0xa4);
    data = decode().data;
    EXPECT_FALSE(data.gridCoverage.tableComplete);
    EXPECT_EQ(data.cells.size(), 1U);
    // Move the pool to the very end. No room for a fabricated normal.
    bytes = sparseGrnd();
    std::copy_backward(bytes.begin() + base + 0x60, bytes.begin() + base + 0x9c, bytes.begin() + base + 0x130);
    writeU32(bytes, base + 4, 0x130);
    writeU32(bytes, base + 0x54, 0x104 - 0x54);
    writeU32(bytes, base + 0x58, 0xf4 - 0x58);
    EXPECT_EQ(decode().referencedTriangleCount, 1U);
}

TEST(MldFieldEvidence, GrndUsesUnsignedVertexIndicesAndSignedSetIndices) {
    auto bytes = sparseGrnd();
    constexpr auto base = 0x180;
    constexpr auto index = 0x8000U; // 2 + 10922 * 3
    constexpr auto pool = 0x104U;
    constexpr auto size = pool + (index + 3U) * 4U;
    bytes.resize(base + size);
    std::copy_backward(bytes.begin() + base + 0x60, bytes.begin() + base + 0x9c, bytes.begin() + base + 0x130);
    writeU32(bytes, base + 4, size);
    writeU32(bytes, base + 0x54, pool - 0x54);
    writeU32(bytes, base + 0x58, 0xf4 - 0x58);
    writeU16(bytes, base + 0xf8, index);
    writeU32(bytes, base + pool, 0x80020022);
    writeU32(bytes, base + pool + 4, 10923U << 16);
    writeF32(bytes, base + pool + index * 4U, 8.0F);
    writeU16(bytes, base + 0xc4, 0x8000U);
    const auto data = parsing::GrndParser{}.decode(std::span(bytes).subspan(base)).data;
    EXPECT_FLOAT_EQ(data.mesh.vertices.at(0).position.x, 20.0F);
    EXPECT_EQ(data.cells.at(1).references.at(1).resolution, model::GrndReferenceStatus::SignedDomain);
}

TEST(MldFieldEvidence, FileEndianWinsWhenBothSpatialLengthsFit) {
    auto bytes = makeGobjMld();
    bytes.resize(0x180 + 0x10000);
    writeU32(bytes, 0x184, 0x10000);
    const auto parsed = MldParser{}.parseBytes(bytes);
    EXPECT_EQ(parsed.groundResources.at(0x180).blockSize, 0x10000U);
    EXPECT_EQ(parsed.groundResources.at(0x180).gobj->coverage, model::GroundCoverage::Complete);
}

TEST(MldFieldEvidence, GobjKeepsGoodSiblingsAndReportsUnsupportedGroups) {
    auto bytes = makeGobjMld();
    constexpr auto base = 0x180;
    constexpr auto sibling = 0x110;
    writeU32(bytes, base + 4, sibling + 0x34);
    std::fill_n(bytes.begin() + base + sibling, 0x34, 0);
    writeU32(bytes, base + 0x40, sibling - 0x40);
    writeU16(bytes, base + sibling + 6, 0x4567);
    writeU32(bytes, base + sibling, 0x7777);
    writeU32(bytes, base + sibling + 0x2c, 0x7777);
    writeU32(bytes, base + sibling + 0x30, 0x7777);
    const auto input = MldDocumentImporter::importBytes(bytes);
    ASSERT_TRUE(input.document);
    const auto result = MldFieldEvidenceProjector::project(*input.document, input.receipt);
    const auto& ground = result.grounds.at(0);
    EXPECT_EQ(ground.coverage, model::GroundCoverage::Partial);
    ASSERT_EQ(ground.nodes.size(), 2U);
    EXPECT_EQ(ground.nodes[0].coverage.attachment, model::GobjAttachmentStatus::Complete);
    EXPECT_EQ(ground.nodes[0].triangles.size(), 1U);
    EXPECT_EQ(ground.nodes[1].nodeOffset, sibling);
    EXPECT_EQ(ground.nodes[1].coverage.tag, 0x4567);
    EXPECT_TRUE(ground.nodes[1].coverage.badChild);
    EXPECT_TRUE(ground.nodes[1].coverage.badSibling);
    EXPECT_EQ(ground.nodes[1].coverage.attachment, model::GobjAttachmentStatus::Invalid);

    const auto decode = [&] { return parsing::GobjParser{}.decode(std::span(bytes).subspan(base)); };
    writeU32(bytes, base + 0x40, 0);
    writeU32(bytes, base + 0x64, 2);
    auto tree = decode().data;
    EXPECT_EQ(tree.nodes.at(0).coverage.attachment, model::GobjAttachmentStatus::Partial);
    EXPECT_EQ(tree.nodes.at(0).coverage.decodedGroups, 1U);
    writeU16(bytes, base + 0xa8, 0x4000);
    EXPECT_EQ(decode().data.nodes.at(0).coverage.attachment, model::GobjAttachmentStatus::Unsupported);
    writeU32(bytes, base + 0x10, 0);
    EXPECT_EQ(decode().data.coverage, model::GroundCoverage::Empty);
    writeU32(bytes, base + 4, 0x20);
    EXPECT_EQ(decode().data.coverage, model::GroundCoverage::Unreadable);
}

TEST(MldFieldEvidence, GobjNeverTreatsAnAlignedGroupHeaderAsAVertex) {
    auto bytes = makeGobjMld();
    constexpr auto base = 0x180;
    std::copy_backward(bytes.begin() + base + 0xb8, bytes.begin() + base + 0x108, bytes.begin() + base + 0x12c);
    writeU32(bytes, base + 4, 0xdc + 80);
    writeU32(bytes, base + 0x60, 0xdc - 0x60);
    writeU32(bytes, base + 0x64, 2);
    writeU16(bytes, base + 0xb8, 8);
    writeU16(bytes, base + 0xba, 0);
    for (int i = 0; i < 8; ++i) {
        writeU16(bytes, base + 0xbc + i*4, static_cast<std::uint16_t>(2 + 6*(i%3)));
        writeU16(bytes, base + 0xbe + i*4, i == 2 ? 0x8012 : 0);
    }
    const auto tree = parsing::GobjParser{}.decode(std::span(bytes).subspan(base)).data;
    EXPECT_EQ(tree.coverage, model::GroundCoverage::Complete);
    const auto& node = tree.nodes.at(0);
    EXPECT_EQ(node.streamTriangleSources.size(), 7U);
    EXPECT_EQ(node.streamTriangleSources.at(1).flagSourceOffsets[2], 0xc6U);
    EXPECT_TRUE(node.attach->streamEntries.at(3).separator);
    EXPECT_EQ(node.attach->streamEntries.at(node.streamTriangleSources.at(1).streamIndex).floatIndex, 2U);
    EXPECT_EQ(node.streamMesh.triangleMetadata.at(1).rawU16[2], 0x8012);
    EXPECT_FLOAT_EQ(node.streamMesh.vertices.at(3).position.z, 1.0F);
}

TEST(MldFieldEvidence, ReceiptBindingRowAttributionAndIndependentStaleness) {
    auto bytes = makeGrndMld();
    writeU32(bytes, 0, 2);
    writeU32(bytes, 0x24, 0xfffffffeU);
    std::copy_n(bytes.begin() + 0x20, 0x68, bytes.begin() + 0x88);
    auto input = MldDocumentImporter::importBytes(bytes);
    ASSERT_TRUE(input.document);
    auto& doc = *input.document;
    auto project = [&] { return MldFieldEvidenceProjector::project(doc, input.receipt); };
    const auto other = MldDocumentImporter::importBytes(bytes);
    EXPECT_EQ(MldFieldEvidenceProjector::project(doc, other.receipt).bindingStatus, MldSourceBindingStatus::ReceiptMismatch);
    auto altered = input.receipt;
    ++altered.sourceSize;
    EXPECT_EQ(MldFieldEvidenceProjector::project(doc, altered).bindingStatus, MldSourceBindingStatus::ReceiptMismatch);
    const auto id = doc.entries.at(0).id;
    std::swap(doc.entries[0], doc.entries.at(1));
    doc.entries.push_back({doc.allocateEntryId()});
    doc.entries[0].groundLinks.push_back(999);
    std::get<MldGrndDocument>(doc.grounds.at(0).payload).mesh.vertices.at(0).position.y += 5.0F;
    const auto result = project();
    ASSERT_EQ(result.entries.size(), 3U);
    EXPECT_TRUE(result.entries[0].groundLinks.stale);
    EXPECT_FALSE(result.entries[0].groundSlots.stale);
    EXPECT_TRUE(result.entries[0].contentChanged);
    const auto& row = result.entries[1];
    EXPECT_EQ(row.id, id);
    EXPECT_EQ(row.currentOrdinal, 1U);
    EXPECT_EQ(row.sourceOrdinal, 0U);
    EXPECT_EQ(row.sourceEntryId, 7U);
    EXPECT_EQ(row.sourceTableId, -2);
    EXPECT_TRUE(row.moved);
    EXPECT_FALSE(row.contentChanged);
    EXPECT_TRUE(result.grounds.at(0).stale);
    EXPECT_FALSE(result.entries[2].sourceOrdinal);
    EXPECT_EQ(result.entries[2].motionSlots.status, MldFieldListStatus::Unqualified);
    doc.entries[2].id = id;
    EXPECT_EQ(project().bindingStatus, MldSourceBindingStatus::InvalidIdentity);
    doc.entries.pop_back();
    doc.grounds[0].id = {};
    EXPECT_EQ(project().bindingStatus, MldSourceBindingStatus::InvalidIdentity);
    MldDocument authored;
    authored.entries.push_back({MldEntryId{1}});
    const auto unbound = MldFieldEvidenceProjector::project(authored);
    EXPECT_EQ(unbound.bindingStatus, MldSourceBindingStatus::ReceiptRequired);
    EXPECT_FALSE(unbound.entries.at(0).sourceOrdinal);
}

TEST(MldFieldEvidence, RebuildsSiblingsTagsAndCountedGroupsInBothByteOrders) {
    auto bytes = makeGobjMld();
    constexpr std::size_t base = 0x180;
    constexpr std::size_t second = 0x108;
    bytes.resize(0x440);
    std::copy_n(bytes.begin() + base + 0x10, 0xf8, bytes.begin() + base + second);
    writeU32(bytes, base + 4, second + 0xf8);
    writeU32(bytes, base + 0x40, second - 0x40);
    writeU16(bytes, base + second + 6, 0x12ab);
    writeU16(bytes, base + second + 0xa6, 0x8012);
    writeU32(bytes, 0x10, 0x420);
    writeU32(bytes, 0x420, 0);
    auto file = MldParser{}.parseBytes(bytes);
    const auto verify = [](const auto& output) {
        const auto parsed = MldParser{}.parseBytes(output);
        ASSERT_FALSE(parsed.groundResources.empty());
        const auto& tree = *parsed.groundResources.begin()->second.gobj;
        ASSERT_EQ(tree.coverage, model::GroundCoverage::Complete);
        ASSERT_EQ(tree.rootNodeIndices.size(), 2U);
        const auto& node = tree.nodes.at(1);
        EXPECT_EQ(node.coverage.tag, 0x12ab);
        EXPECT_EQ(node.coverage.declaredGroups, 1);
        EXPECT_EQ(node.streamMesh.triangleMetadata.at(0).rawU16[2], 0x8012);
    };
    verify(exporting::MldFileExporter{}.exportFile(file, {model::TargetPlatform::Dreamcast}));
    file.groundResources.at(base).gobj->nodes.at(1).transform.position.y = 4.0F;
    for (auto platform : {model::TargetPlatform::GameCube, model::TargetPlatform::Dreamcast}) {
        auto output = MldFileWriter{}.write(file, {.platform = platform});
        ASSERT_TRUE(output.ok());
        verify(output.bytes);
    }
}

TEST(MldFieldEvidence, GrndWriterSplitsBeforeSignedStreamOffsetsWrap) {
    model::GrndData data;
    data.gridX = data.gridZ = data.cellSizeX = data.cellSizeZ = 1;
    data.cells.resize(1);
    data.mesh.vertices.resize(3);
    for (std::size_t i = 0; i < 8193; ++i) {
        data.mesh.indices.insert(data.mesh.indices.end(), {0, 1, 2});
        data.cells[0].references.push_back({.meshTriangleIndex = i});
    }
    ASSERT_TRUE(model::synchronizeGrndSourceView(data));
    ASSERT_EQ(data.triangleSets.size(), 2U);
    EXPECT_EQ(data.cells[0].references.at(8191).streamIndex, 32765U);
    EXPECT_EQ(data.cells[0].references.at(8192).streamIndex, 1U);
    EXPECT_EQ(data.cells[0].references.at(8192).triangleSet, 1U);
}

TEST(MldFieldEvidence, GrndWriterRetainsMixedPoolsThroughEndianConversion) {
    auto file = MldParser{}.parseBytes(makeGrndMld());
    auto& data = *file.groundResources.at(0x180).grnd;
    for (auto& vertex : data.mesh.vertices) vertex.hasNormal = false;
    for (std::uint32_t i = 3; i < 6; ++i) {
        data.mesh.indices.push_back(i);
        data.mesh.vertices.emplace_back().rawUserAttributesU32 = 0xabcd0000U + i;
    }
    data.mesh.triangleMetadata.push_back({{1, 2, 0x8012}});
    data.cells[0].references.push_back({.meshTriangleIndex = 1});
    auto output = MldFileWriter{}.write(file, {.platform = model::TargetPlatform::Dreamcast});
    ASSERT_TRUE(output.ok());
    auto parsed = MldParser{}.parseBytes(output.bytes);
    const auto& rebuilt = *parsed.groundResources.begin()->second.grnd;
    EXPECT_EQ(rebuilt.coverage, model::GroundCoverage::Complete);
    ASSERT_EQ(rebuilt.triangleSets.size(), 2U);
    EXPECT_EQ(rebuilt.triangleSets[0].chunkType, 0x22);
    EXPECT_EQ(rebuilt.triangleSets[1].chunkType, 0x2b);
    EXPECT_EQ(rebuilt.triangleSources.at(1).streamIndex, 1U);
    EXPECT_EQ(rebuilt.mesh.triangleMetadata.at(1).rawU16[2], 0x8012);
    EXPECT_EQ(rebuilt.mesh.vertices.at(rebuilt.mesh.indices.at(3)).rawUserAttributesU32, 0xabcd0003);
}

} // namespace
