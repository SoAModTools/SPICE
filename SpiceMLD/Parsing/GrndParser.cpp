#include "GroundVertex.h"
#include "GrndParser.h"

#include "../../SpiceRoot/Binary/EndianReader.h"
#include "../common/ByteUtils.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <string>
#include <unordered_map>
#include <vector>

namespace spice::mld::parsing {
namespace {

constexpr std::uint32_t kGrndTag = 0x47524E44U; // "GRND"

struct TriangleSet {
    std::size_t headerOffset = 0;
    model::Vec3 localToResourceTranslation{};
    std::size_t vertexBlockOffset = 0;
    std::size_t triangleStreamOffset = 0;
    std::size_t streamEntryCount = 0;
    std::uint32_t declaredTriangleCount = 0;
    std::optional<GroundVertexLayout> layout{};
    std::uint16_t vertexCount{};
    enum class Word { Unknown, Header, Pair, Window };
    std::vector<Word> words{};
    model::GrndSetStatus status{ model::GrndSetStatus::Missing };
};

struct StreamEntry {
    std::uint16_t floatIndex = 0;
    std::uint16_t flags = 0;
};

struct TriangleRef {
    std::uint16_t triangleSet = 0;
    std::uint16_t triangleIndex = 0;

    [[nodiscard]] bool operator==(const TriangleRef&) const = default;
};

struct TriangleRefHash {
    [[nodiscard]] std::size_t operator()(const TriangleRef& ref) const noexcept {
        return (static_cast<std::size_t>(ref.triangleSet) << 16U) ^ ref.triangleIndex;
    }
};

[[nodiscard]] std::uint32_t readTag(std::span<const std::uint8_t> bytes, const std::size_t offset) {
    return spice::root::EndianReader(bytes, spice::root::Endian::Big).try_read_u32(offset).value_or(0U);
}

[[nodiscard]] std::optional<std::size_t> addRelativeOffset(
    const std::size_t base,
    const std::int32_t relative,
    const std::size_t size) {
    const auto target = static_cast<std::int64_t>(base) + static_cast<std::int64_t>(relative);
    if (target < 0 || static_cast<std::uint64_t>(target) > static_cast<std::uint64_t>(size)) {
        return std::nullopt;
    }
    return static_cast<std::size_t>(target);
}

[[nodiscard]] std::string hexOffset(const std::size_t value) {
    constexpr char digits[] = "0123456789abcdef";
    std::string result = "0x00000000";
    auto v = static_cast<std::uint64_t>(value);
    for (int i = 9; i >= 2; --i) {
        result[static_cast<std::size_t>(i)] = digits[v & 0xFU];
        v >>= 4U;
    }
    return result;
}

[[nodiscard]] std::optional<std::size_t> absoluteSourceOffset(
    const std::uint32_t sourceOffset,
    const std::size_t blockOffset) {
    if (blockOffset > std::numeric_limits<std::size_t>::max() - sourceOffset) {
        return std::nullopt;
    }
    return static_cast<std::size_t>(sourceOffset) + blockOffset;
}

[[nodiscard]] std::optional<TriangleSet> readTriangleSet(
    std::span<const std::uint8_t> bytes,
    spice::root::Endian endian,
    const std::size_t setOffset,
    std::size_t& remainingWords,
    std::vector<std::string>& diagnostics) {
    if (setOffset + 0x18U > bytes.size()) {
        diagnostics.push_back("GRND triangle set header out of bounds at " + hexOffset(setOffset) + ".");
        return std::nullopt;
    }

    const spice::root::EndianReader reader(bytes, endian);
    const auto translationX = reader.try_read_f32(setOffset);
    const auto translationY = reader.try_read_f32(setOffset + 4U);
    const auto translationZ = reader.try_read_f32(setOffset + 8U);
    const auto vertexRel = reader.try_read_i32(setOffset + 0x0CU);
    const auto streamRel = reader.try_read_i32(setOffset + 0x10U);
    const auto triangleCount = reader.try_read_u32(setOffset + 0x14U);
    if (!translationX.has_value() || !translationY.has_value() || !translationZ.has_value() ||
        !vertexRel.has_value() || !streamRel.has_value() || !triangleCount.has_value()) {
        diagnostics.push_back("GRND triangle set header is truncated at " + hexOffset(setOffset) + ".");
        return std::nullopt;
    }

    const auto vertexBlockOffset = addRelativeOffset(setOffset + 0x0CU, *vertexRel, bytes.size());
    const auto triangleStreamOffset = addRelativeOffset(setOffset + 0x10U, *streamRel, bytes.size());
    if (!vertexBlockOffset.has_value() || !triangleStreamOffset.has_value()) {
        diagnostics.push_back("GRND triangle set has an out-of-bounds relative pointer at " + hexOffset(setOffset) + ".");
        return std::nullopt;
    }

    TriangleSet out{};
    out.headerOffset = setOffset;
    out.localToResourceTranslation = model::Vec3{ *translationX, *translationY, *translationZ };
    out.vertexBlockOffset = *vertexBlockOffset;
    out.triangleStreamOffset = *triangleStreamOffset;
    out.declaredTriangleCount = *triangleCount;

    if (!*vertexRel && !*streamRel && !*triangleCount) {
        out.status = model::GrndSetStatus::Null;
        return out;
    }
    if (!*vertexRel || !*streamRel || out.vertexBlockOffset <= out.triangleStreamOffset ||
        out.vertexBlockOffset + 8U > bytes.size()) return std::nullopt;

    const auto length = out.vertexBlockOffset - out.triangleStreamOffset;
    out.streamEntryCount = length / 4U;
    // Bound expansion of malicious overlapping set ranges.
    if (length % 4U || out.streamEntryCount > remainingWords) return std::nullopt;
    remainingWords -= out.streamEntryCount;
    out.status = model::GrndSetStatus::Unsupported;
    out.layout = getGroundVertexLayout(static_cast<std::uint8_t>(reader.read_u32(out.vertexBlockOffset)));
    if (!out.layout) {
        // Older SPICE exports used three pairs per triangle and a raw
        // XYZ/normal pool. Never certify that fallback as native framing.
        const bool legacy = out.streamEntryCount == 3ULL * *triangleCount ||
            reader.read_u16(out.triangleStreamOffset) == 0U;
        if (!legacy) out.streamEntryCount = 0;
        return out;
    }
    out.vertexCount = static_cast<std::uint16_t>(reader.read_u32(out.vertexBlockOffset + 4U) >> 16U);
    out.words.resize(out.streamEntryCount);
    std::size_t cursor = 0;
    for (std::uint32_t strip = 0; strip < *triangleCount; ++strip) {
        if (cursor >= out.words.size()) return out;
        const auto count = reader.read_u16(out.triangleStreamOffset + cursor * 4U);
        out.words[cursor++] = TriangleSet::Word::Header;
        if (count < 3U || count > out.words.size() - cursor) return out;
        for (std::size_t j = 0; j < count; ++j)
            out.words[cursor++] = j + 2U < count ? TriangleSet::Word::Window : TriangleSet::Word::Pair;
    }
    if (cursor == out.words.size() &&
        out.vertexBlockOffset + 8U + out.vertexCount * out.layout->recordWords * 4U <= bytes.size())
        out.status = model::GrndSetStatus::Populated;
    return out;
}

[[nodiscard]] std::optional<StreamEntry> readStreamEntry(
    std::span<const std::uint8_t> bytes,
    spice::root::Endian endian,
    const TriangleSet& set,
    const std::size_t index) {
    if (index >= set.streamEntryCount) {
        return std::nullopt;
    }
    const auto offset = set.triangleStreamOffset + (index * 4U);
    const spice::root::EndianReader reader(bytes, endian);
    const auto floatIndex = reader.try_read_u16(offset);
    const auto flags = reader.try_read_u16(offset + 2U);
    if (!floatIndex.has_value() || !flags.has_value()) {
        return std::nullopt;
    }
    return StreamEntry{
        .floatIndex = *floatIndex,
        .flags = *flags,
    };
}

[[nodiscard]] std::optional<model::MeshVertex> readVertexForFloatIndex(
    std::span<const std::uint8_t> bytes,
    spice::root::Endian endian,
    const TriangleSet& set,
    const std::uint16_t floatIndex) {
    if (set.layout) return readGroundStreamVertex(bytes, endian, set.vertexBlockOffset,
        floatIndex, set.vertexCount, *set.layout);
    if (floatIndex % 6U != 0U) return std::nullopt;
    const std::size_t offset = set.vertexBlockOffset + (static_cast<std::size_t>(floatIndex) * 4U);
    if (offset + 24U > bytes.size()) {
        return std::nullopt;
    }

    const spice::root::EndianReader reader(bytes, endian);
    const auto px = reader.try_read_f32(offset);
    const auto py = reader.try_read_f32(offset + 4U);
    const auto pz = reader.try_read_f32(offset + 8U);
    const auto nx = reader.try_read_f32(offset + 12U);
    const auto ny = reader.try_read_f32(offset + 16U);
    const auto nz = reader.try_read_f32(offset + 20U);
    if (!px.has_value() || !py.has_value() || !pz.has_value() ||
        !nx.has_value() || !ny.has_value() || !nz.has_value()) {
        return std::nullopt;
    }

    model::MeshVertex out{};
    out.position = model::Vec3{ *px, *py, *pz };
    out.normal = model::Vec3{ *nx, *ny, *nz };
    return out;
}

[[nodiscard]] std::uint32_t getOrCreateVertex(
    std::span<const std::uint8_t> bytes,
    spice::root::Endian endian,
    const TriangleSet& set,
    const std::uint16_t floatIndex,
    std::unordered_map<std::uint64_t, std::uint32_t>& vertexIndexByKey,
    model::MeshData& mesh) {
    const std::uint64_t key = (static_cast<std::uint64_t>(set.headerOffset) << 16U) ^ floatIndex;
    if (const auto found = vertexIndexByKey.find(key); found != vertexIndexByKey.end()) {
        return found->second;
    }

    auto vertex = readVertexForFloatIndex(bytes, endian, set, floatIndex);
    if (!vertex.has_value()) {
        return std::numeric_limits<std::uint32_t>::max();
    }

    vertex->position.x += set.localToResourceTranslation.x;
    vertex->position.y += set.localToResourceTranslation.y;
    vertex->position.z += set.localToResourceTranslation.z;
    const auto index = static_cast<std::uint32_t>(mesh.vertices.size());
    mesh.vertices.push_back(*vertex);
    vertexIndexByKey.emplace(key, index);
    return index;
}

} // namespace

GrndDecodeResult GrndParser::decode(std::span<const std::uint8_t> blockBytes, const std::uint32_t sourceOffset, const spice::root::Endian endian) const {
    GrndDecodeResult result{};
    result.data.coverage = model::GroundCoverage::Unreadable;
    if (blockBytes.size() < 0x2CU) {
        result.diagnostics.push_back("GRND block at " + hexOffset(sourceOffset) + " is too small.");
        return result;
    }

    if (readTag(blockBytes, 0U) != kGrndTag) {
        result.diagnostics.push_back("GRND block at " + hexOffset(sourceOffset) + " does not start with GRND magic.");
        return result;
    }

    const spice::root::EndianReader blockReader(blockBytes, endian);
    const auto declaredSize = blockReader.try_read_u32(4U);
    if (!declaredSize.has_value() || *declaredSize < 0x2CU || *declaredSize > blockBytes.size()) {
        result.diagnostics.push_back("GRND block at " + hexOffset(sourceOffset) + " has an invalid declared size.");
        return result;
    }

    const auto bytes = blockBytes.first(static_cast<std::size_t>(*declaredSize));
    constexpr std::size_t innerHeader = 0x10U;
    const spice::root::EndianReader reader(bytes, endian);
    const auto relTriangleSets = reader.try_read_i32(innerHeader);
    const auto relQuadRegistry = reader.try_read_i32(innerHeader + 4U);
    const auto gridOriginX = reader.try_read_f32(innerHeader + 8U);
    const auto gridOriginZ = reader.try_read_f32(innerHeader + 0x0CU);
    const auto gridX = reader.try_read_u16(innerHeader + 0x10U);
    const auto gridZ = reader.try_read_u16(innerHeader + 0x12U);
    const auto cellSizeX = reader.try_read_u16(innerHeader + 0x14U);
    const auto cellSizeZ = reader.try_read_u16(innerHeader + 0x16U);
    const auto triangleSetCount = reader.try_read_u16(innerHeader + 0x18U);
    const auto quadCellCount = reader.try_read_u16(innerHeader + 0x1AU);

    if (!relTriangleSets.has_value() || !relQuadRegistry.has_value() ||
        !gridOriginX.has_value() || !gridOriginZ.has_value() ||
        !gridX.has_value() || !gridZ.has_value() || !cellSizeX.has_value() || !cellSizeZ.has_value() ||
        !triangleSetCount.has_value() || !quadCellCount.has_value()) {
        result.diagnostics.push_back("GRND block at " + hexOffset(sourceOffset) + " has a truncated inner header.");
        return result;
    }

    result.gridX = *gridX;
    result.gridZ = *gridZ;
    result.cellSizeX = *cellSizeX;
    result.cellSizeZ = *cellSizeZ;
    result.triangleSetCount = *triangleSetCount;
    result.quadCellCount = *quadCellCount;
    result.data.outerHeaderBytes.assign(bytes.begin(), bytes.begin() + 0x10U);
    result.data.innerHeaderUnknownBytes.assign(bytes.begin() + 0x18U, bytes.begin() + 0x20U);
    result.data.gridOriginX = *gridOriginX;
    result.data.gridOriginZ = *gridOriginZ;
    result.data.gridX = *gridX;
    result.data.gridZ = *gridZ;
    result.data.cellSizeX = *cellSizeX;
    result.data.cellSizeZ = *cellSizeZ;

    auto& grid = result.data.gridCoverage;
    grid.declaredCells = *quadCellCount;
    grid.declaredSets = *triangleSetCount;
    grid.expectedCells = static_cast<std::uint32_t>(*gridX) * *gridZ;
    grid.validDimensions = *gridX && *gridZ && *gridX <= 0x7fffU && *gridZ <= 0x7fffU &&
        *cellSizeX && *cellSizeZ && *cellSizeX <= 0x7fffU && *cellSizeZ <= 0x7fffU;
    const auto setsOffset = addRelativeOffset(innerHeader, *relTriangleSets, bytes.size());
    const auto table = addRelativeOffset(innerHeader + 4U, *relQuadRegistry, bytes.size());
    grid.tablePresent = *relQuadRegistry && table && *table >= 0x2cU && *table < bytes.size();
    const auto cells = grid.tablePresent ? std::min<std::size_t>(*quadCellCount, (bytes.size() - *table) / 8U) : 0U;
    grid.tableComplete = cells == *quadCellCount;
    const auto sets = *relTriangleSets && setsOffset && *setsOffset >= 0x2cU
        ? std::min<std::size_t>(*triangleSetCount, (bytes.size() - *setsOffset) / 24U) : 0U;
    grid.setTableComplete = sets == *triangleSetCount;
    bool complete = grid.validDimensions && grid.expectedCells == cells && grid.tableComplete && grid.setTableComplete;
    std::vector<std::optional<TriangleSet>> triangleSets(sets);
    result.data.triangleSets.resize(sets);
    grid.sets.resize(sets);
    std::size_t remainingWords = bytes.size() / 4U;
    for (std::size_t setIndex = 0; setIndex < sets; ++setIndex) {
        const auto setOffset = *setsOffset + setIndex * 24U;
        auto& set = triangleSets[setIndex];
        set = readTriangleSet(bytes, endian, setOffset, remainingWords, result.diagnostics);
        if (!set) {
            complete = false;
            continue;
        }
        grid.sets[setIndex] = set->status;
        if (set->status == model::GrndSetStatus::Unsupported) complete = false;
        auto& sourceSet = result.data.triangleSets[setIndex];
        sourceSet.sourceHeaderOffset = static_cast<std::uint32_t>(setOffset);
        sourceSet.headerPrefixBytes.assign(bytes.begin() + static_cast<std::ptrdiff_t>(setOffset),
            bytes.begin() + static_cast<std::ptrdiff_t>(setOffset + 0x0CU));
        sourceSet.localToResourceTranslation = set->localToResourceTranslation;
        sourceSet.declaredTriangleCount = set->declaredTriangleCount;
        if (set->layout) {
            sourceSet.chunkType = set->layout->chunkType;
            sourceSet.recordWords = set->layout->recordWords;
        }
        sourceSet.streamEntries.reserve(set->streamEntryCount);
        for (std::size_t streamIndex = 0; streamIndex < set->streamEntryCount; ++streamIndex) {
            const auto streamEntry = readStreamEntry(bytes, endian, *set, streamIndex);
            if (!streamEntry.has_value()) {
                break;
            }
            sourceSet.streamEntries.push_back(model::GrndStreamEntry{
                .floatIndex = streamEntry->floatIndex,
                .flags = streamEntry->flags,
            });
            if (set->layout && (set->words[streamIndex] == TriangleSet::Word::Header ||
                set->words[streamIndex] == TriangleSet::Word::Unknown)) continue;
            if (!sourceSet.verticesByFloatIndex.contains(streamEntry->floatIndex)) {
                if (const auto vertex = readVertexForFloatIndex(bytes, endian, *set, streamEntry->floatIndex)) {
                    sourceSet.verticesByFloatIndex.emplace(streamEntry->floatIndex, *vertex);
                } else {
                    grid.sets[setIndex] = model::GrndSetStatus::Unsupported;
                    complete = false;
                }
            }
        }
    }

    using RefStatus = model::GrndReferenceStatus;
    using CellStatus = model::GrndCellStatus;
    std::unordered_map<TriangleRef, model::GrndTriangleReference, TriangleRefHash> resolved;
    std::unordered_map<std::uint64_t, std::uint32_t> vertexIndexByKey{};
    const auto resolve = [&](model::GrndTriangleReference& ref) -> RefStatus {
        const auto setIndex = ref.triangleSet;
        const auto streamIndex = ref.streamIndex;
        if (setIndex > 0x7fffU || streamIndex > 0x7fffU) return RefStatus::SignedDomain;
        if (setIndex >= triangleSets.size() || !triangleSets[setIndex] ||
            grid.sets[setIndex] == model::GrndSetStatus::Null) return RefStatus::MissingSet;
        const auto& set = *triangleSets[setIndex];
        if (streamIndex + 3U > set.streamEntryCount) return RefStatus::MissingStream;
        if (set.layout && set.words[streamIndex] != TriangleSet::Word::Window) return RefStatus::OutsideStrip;
        const auto e0 = readStreamEntry(bytes, endian, set, streamIndex);
        const auto e1 = readStreamEntry(bytes, endian, set, streamIndex + 1U);
        const auto e2 = readStreamEntry(bytes, endian, set, streamIndex + 2U);
        if (!e0.has_value() || !e1.has_value() || !e2.has_value()) {
            return RefStatus::MissingStream;
        }

        const auto i0 = getOrCreateVertex(bytes, endian, set, e0->floatIndex, vertexIndexByKey, result.mesh);
        const auto i1 = getOrCreateVertex(bytes, endian, set, e1->floatIndex, vertexIndexByKey, result.mesh);
        const auto i2 = getOrCreateVertex(bytes, endian, set, e2->floatIndex, vertexIndexByKey, result.mesh);
        if (i0 == std::numeric_limits<std::uint32_t>::max() ||
            i1 == std::numeric_limits<std::uint32_t>::max() ||
            i2 == std::numeric_limits<std::uint32_t>::max()) {
            return RefStatus::InvalidVertex;
        }

        if ((e2->flags & 0x8000U) != 0U) {
            result.mesh.indices.push_back(i2);
            result.mesh.indices.push_back(i1);
            result.mesh.indices.push_back(i0);
        } else {
            result.mesh.indices.push_back(i0);
            result.mesh.indices.push_back(i1);
            result.mesh.indices.push_back(i2);
        }
        result.mesh.triangleMetadata.push_back(model::TriangleMetadata{
            .rawU16 = { e0->flags, e1->flags, e2->flags },
        });
        model::GrndTriangleSource triangleSource{
            .triangleSet = setIndex,
            .streamIndex = streamIndex,
        };
        bool hasSourceOffsets = true;
        for (std::size_t corner = 0; corner < triangleSource.flagSourceOffsets.size(); ++corner) {
            const auto flagOffset = absoluteSourceOffset(
                sourceOffset,
                set.triangleStreamOffset + ((streamIndex + corner) * 4U) + 2U);
            if (!flagOffset.has_value()) {
                hasSourceOffsets = false;
                break;
            }
            triangleSource.flagSourceOffsets[corner] = *flagOffset;
        }
        if (hasSourceOffsets) {
            result.data.triangleSources.push_back(triangleSource);
        } else {
            result.diagnostics.push_back("GRND triangle metadata source offset overflowed at " +
                hexOffset(sourceOffset) + ".");
        }
        ref.meshTriangleIndex = result.mesh.indices.size() / 3U - 1U;
        ++result.referencedTriangleCount;
        return RefStatus::Resolved;
    };

    result.data.cells.resize(cells);
    std::size_t remainingRefs = bytes.size() / 4U;
    for (std::size_t i = 0; i < cells; ++i) {
        const auto offset = *table + i * 8U;
        auto& cell = result.data.cells[i];
        cell.sourceOffset = static_cast<std::uint32_t>(offset);
        const auto count = reader.read_u32(offset);
        cell.declaredReferences = count;
        if (!count) {
            cell.status = CellStatus::Empty;
            continue;
        }
        const auto relative = reader.read_i32(offset + 4U);
        const auto start = addRelativeOffset(offset + 4U, relative, bytes.size());
        if (!relative || !start || *start < 0x2cU || *start >= bytes.size()) {
            cell.status = CellStatus::InvalidPointer;
            complete = false;
            result.skippedReferenceCount += count;
            continue;
        }
        const auto readable = std::min<std::size_t>(count, (bytes.size() - *start) / 4U);
        if (count > 0x7fffffffU || readable > remainingRefs) {
            cell.status = CellStatus::UnsupportedCount;
            complete = false;
            result.skippedReferenceCount += count;
            continue;
        }
        remainingRefs -= readable;
        cell.status = readable == count ? CellStatus::Complete : CellStatus::Truncated;
        result.skippedReferenceCount += count - readable;
        for (std::size_t j = 0; j < readable; ++j) {
            const auto word = *start + 4U * j;
            const TriangleRef key{ reader.read_u16(word), reader.read_u16(word + 2U) };
            auto [it, inserted] = resolved.try_emplace(key, model::GrndTriangleReference{key.triangleSet, key.triangleIndex});
            auto& ref = it->second;
            if (inserted) ref.resolution = resolve(ref);
            else ++result.duplicateReferenceCount;
            cell.references.push_back(ref);
            if (!ref.meshTriangleIndex) {
                if (cell.status == CellStatus::Complete) cell.status = CellStatus::Partial;
                ++result.skippedReferenceCount;
            }
        }
        if (cell.status != CellStatus::Complete) complete = false;
    }

    result.data.coverage = !complete ? model::GroundCoverage::Partial :
        result.referencedTriangleCount ? model::GroundCoverage::Complete : model::GroundCoverage::Empty;
    result.data.mesh = result.mesh;
    result.decoded = complete || result.referencedTriangleCount != 0;
    result.diagnostics.push_back("GRND decoded at " + hexOffset(sourceOffset) +
        ": vertices=" + std::to_string(result.mesh.vertices.size()) +
        ", triangles=" + std::to_string(result.mesh.indices.size() / 3U) +
        ", duplicateRefs=" + std::to_string(result.duplicateReferenceCount) +
        ", skippedRefs=" + std::to_string(result.skippedReferenceCount) + ".");
    return result;
}

} // namespace spice::mld::parsing
