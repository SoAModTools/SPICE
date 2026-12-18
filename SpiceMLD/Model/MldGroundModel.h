#pragma once

#include "Types.h"

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <vector>

namespace spice::mld::model {

// Import observations, independent of editable mesh contents.
enum class GroundCoverage { Unqualified, Empty, Complete, Partial, Unreadable };
enum class GrndSetStatus { Missing, Null, Populated, Unsupported };
enum class GrndCellStatus { Missing, Empty, Complete, InvalidPointer, Truncated, UnsupportedCount, Partial };
enum class GrndReferenceStatus { Unqualified, Resolved, SignedDomain, MissingSet, MissingStream, InvalidVertex, OutsideStrip };

struct GrndGridCoverage {
    std::uint32_t expectedCells{};
    std::uint16_t declaredCells{}, declaredSets{};
    bool setTableComplete{};
    bool validDimensions{};
    bool tablePresent{};
    bool tableComplete{};
    std::vector<GrndSetStatus> sets{};
};

enum class GobjAttachmentStatus { Absent, Invalid, Unsupported, Partial, Complete };

struct GobjNodeCoverage {
    GobjAttachmentStatus attachment{ GobjAttachmentStatus::Absent };
    bool badChild{}, badSibling{};
    std::optional<std::int32_t> declaredGroups{};
    std::size_t decodedGroups{};
    std::uint16_t tag{};
};

struct GrndStreamEntry {
    std::uint16_t floatIndex = 0;
    std::uint16_t flags = 0;
};

struct GrndTriangleSet {
    std::uint32_t sourceHeaderOffset = 0;
    std::vector<std::uint8_t> headerPrefixBytes{};
    Vec3 localToResourceTranslation{};
    // Historical name. The native field counts strips, not windows.
    std::uint32_t declaredTriangleCount = 0;
    std::vector<GrndStreamEntry> streamEntries{};
    std::map<std::uint16_t, MeshVertex> verticesByFloatIndex{};
    std::uint8_t chunkType{}, recordWords{};
};

struct GrndTriangleReference {
    std::uint16_t triangleSet = 0;
    std::uint16_t streamIndex = 0;
    std::optional<std::size_t> meshTriangleIndex{};
    GrndReferenceStatus resolution{ GrndReferenceStatus::Unqualified };
};

struct GrndTriangleSource {
    std::uint16_t triangleSet = 0;
    std::uint16_t streamIndex = 0;
    std::array<std::size_t, 3> flagSourceOffsets{};
};

struct GrndCell {
    std::uint32_t sourceOffset = 0;
    std::vector<GrndTriangleReference> references{};
    std::optional<std::uint32_t> declaredReferences{};
    GrndCellStatus status{ GrndCellStatus::Missing };
};

struct GrndData {
    std::vector<std::uint8_t> outerHeaderBytes{};
    std::vector<std::uint8_t> innerHeaderUnknownBytes{};
    float gridOriginX = 0.0F;
    float gridOriginZ = 0.0F;
    std::uint16_t gridX = 0;
    std::uint16_t gridZ = 0;
    std::uint16_t cellSizeX = 0;
    std::uint16_t cellSizeZ = 0;
    std::vector<GrndTriangleSet> triangleSets{};
    std::vector<GrndCell> cells{};
    MeshData mesh{};
    std::vector<GrndTriangleSource> triangleSources{};
    GroundCoverage coverage{ GroundCoverage::Unqualified };
    GrndGridCoverage gridCoverage{};
};

struct GobjStreamEntry {
    std::uint16_t floatIndex = 0;
    std::uint16_t flags = 0;
    bool separator = false;
};

struct GobjVertexChunk {
    std::uint8_t chunkType = 0;
    std::uint8_t recordWords = 0;
    std::uint32_t headerWord0 = 0;
    std::uint32_t headerWord1 = 0;
    std::map<std::uint16_t, MeshVertex> verticesByFloatIndex{};
};

struct GobjAttach {
    std::uint32_t sourceAttachOffset = 0;
    std::vector<std::uint8_t> prefixBytes{};
    std::vector<GobjStreamEntry> streamEntries{};
    GobjVertexChunk vertexChunk{};
};

struct GobjTriangleSource {
    std::size_t streamIndex = 0;
    std::array<std::size_t, 3> flagSourceOffsets{};
};

struct GobjNode {
    std::uint32_t sourceNodeOffset = 0;
    std::uint32_t sourceAttachOffset = 0;
    std::vector<std::uint8_t> sourceBytes{};
    Transform transform{};
    std::optional<std::size_t> parentNodeIndex{};
    std::vector<std::size_t> childNodeIndices{};
    std::optional<GobjAttach> attach{};
    MeshData streamMesh{};
    std::vector<GobjTriangleSource> streamTriangleSources{};
    GobjNodeCoverage coverage{};
    std::optional<std::uint16_t> lookupTag{};
};

struct GobjData {
    std::vector<std::uint8_t> outerHeaderBytes{};
    std::vector<GobjNode> nodes{};
    std::vector<std::size_t> rootNodeIndices{};
    GroundCoverage coverage{ GroundCoverage::Unqualified };
};

namespace detail {

inline void hashGroundWord(std::uint64_t& hash, const std::uint64_t value) {
    for (unsigned shift = 0; shift < 64U; shift += 8U) {
        hash ^= static_cast<std::uint8_t>(value >> shift);
        hash *= 1099511628211ULL;
    }
}

inline void hashVec3(std::uint64_t& hash, const Vec3& value) {
    hashGroundWord(hash, std::bit_cast<std::uint32_t>(value.x));
    hashGroundWord(hash, std::bit_cast<std::uint32_t>(value.y));
    hashGroundWord(hash, std::bit_cast<std::uint32_t>(value.z));
}

inline void hashMesh(std::uint64_t& hash, const MeshData& mesh) {
    hashGroundWord(hash, mesh.vertices.size());
    for (const auto& vertex : mesh.vertices) {
        hashVec3(hash, vertex.position);
        hashVec3(hash, vertex.normal);
        hashGroundWord(hash, vertex.hasNormal);
        if (vertex.diffuseColor.has_value()) {
            hashGroundWord(hash, vertex.diffuseColor->r);
            hashGroundWord(hash, vertex.diffuseColor->g);
            hashGroundWord(hash, vertex.diffuseColor->b);
            hashGroundWord(hash, vertex.diffuseColor->a);
        }
        hashGroundWord(hash, vertex.diffuseColor.has_value());
        hashGroundWord(hash, vertex.rawUserAttributesU32.value_or(0U));
        hashGroundWord(hash, vertex.rawUserAttributesU32.has_value());
    }
    hashGroundWord(hash, mesh.indices.size());
    for (const auto index : mesh.indices) {
        hashGroundWord(hash, index);
    }
    hashGroundWord(hash, mesh.triangleMetadata.size());
    for (const auto& metadata : mesh.triangleMetadata) {
        for (const auto word : metadata.rawU16) {
            hashGroundWord(hash, word);
        }
    }
}

} // namespace detail

[[nodiscard]] inline std::uint64_t semanticHash(const GrndData& data) {
    std::uint64_t hash = 1469598103934665603ULL;
    detail::hashGroundWord(hash, std::bit_cast<std::uint32_t>(data.gridOriginX));
    detail::hashGroundWord(hash, std::bit_cast<std::uint32_t>(data.gridOriginZ));
    detail::hashGroundWord(hash, data.gridX);
    detail::hashGroundWord(hash, data.gridZ);
    detail::hashGroundWord(hash, data.cellSizeX);
    detail::hashGroundWord(hash, data.cellSizeZ);
    detail::hashMesh(hash, data.mesh);
    detail::hashGroundWord(hash, data.cells.size());
    for (const auto& cell : data.cells) {
        detail::hashGroundWord(hash, cell.references.size());
        for (const auto& reference : cell.references) {
            detail::hashGroundWord(hash, reference.meshTriangleIndex.value_or(static_cast<std::size_t>(-1)));
        }
    }
    return hash;
}

[[nodiscard]] inline std::uint64_t semanticHash(const GobjData& data) {
    std::uint64_t hash = 1469598103934665603ULL;
    detail::hashGroundWord(hash, data.nodes.size());
    for (const auto& node : data.nodes) {
        detail::hashGroundWord(hash, node.lookupTag.value_or(0U));
        detail::hashVec3(hash, node.transform.position);
        detail::hashVec3(hash, node.transform.rotationRaw);
        detail::hashVec3(hash, node.transform.scale);
        detail::hashGroundWord(hash, node.parentNodeIndex.value_or(static_cast<std::size_t>(-1)));
        detail::hashGroundWord(hash, node.childNodeIndices.size());
        for (const auto child : node.childNodeIndices) {
            detail::hashGroundWord(hash, child);
        }
        detail::hashMesh(hash, node.streamMesh);
    }
    detail::hashGroundWord(hash, data.rootNodeIndices.size());
    for (const auto root : data.rootNodeIndices) {
        detail::hashGroundWord(hash, root);
    }
    return hash;
}

} // namespace spice::mld::model
