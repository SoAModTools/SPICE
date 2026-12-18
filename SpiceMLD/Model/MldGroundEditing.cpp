#include "MldGroundEditing.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace spice::mld::model {
namespace {

void addDiagnostic(std::vector<std::string>* diagnostics, std::string message) {
    if (diagnostics != nullptr) {
        diagnostics->push_back(std::move(message));
    }
}

[[nodiscard]] bool validateMesh(const MeshData& mesh, std::vector<std::string>* diagnostics) {
    if ((mesh.indices.size() % 3U) != 0U) {
        addDiagnostic(diagnostics, "Mesh index count is not divisible by three.");
        return false;
    }
    if (!mesh.triangleMetadata.empty() && mesh.triangleMetadata.size() != mesh.indices.size() / 3U) {
        addDiagnostic(diagnostics, "Triangle metadata count does not match mesh triangle count.");
        return false;
    }
    if (std::any_of(mesh.indices.begin(), mesh.indices.end(), [&](const auto index) { return index >= mesh.vertices.size(); })) {
        addDiagnostic(diagnostics, "Mesh contains an out-of-range vertex index.");
        return false;
    }
    return true;
}

[[nodiscard]] TriangleMetadata metadataAt(const MeshData& mesh, const std::size_t triangle) {
    return mesh.triangleMetadata.empty() ? TriangleMetadata{} : mesh.triangleMetadata[triangle];
}

} // namespace

bool assignGrndTrianglesToIntersectingCells(
    GrndData& data,
    const GrndGridAssignmentOptions& options,
    std::vector<std::string>* diagnostics) {
    if (!validateMesh(data.mesh, diagnostics)) {
        return false;
    }
    if (data.gridX == 0U || data.gridZ == 0U || data.cellSizeX == 0U || data.cellSizeZ == 0U) {
        addDiagnostic(diagnostics, "GRND grid dimensions and cell sizes must be nonzero.");
        return false;
    }
    data.gridOriginX = options.originX;
    data.gridOriginZ = options.originZ;
    const auto cellCount = static_cast<std::size_t>(data.gridX) * static_cast<std::size_t>(data.gridZ);
    if (cellCount > 0xffffU || data.gridX > 0x7fffU || data.gridZ > 0x7fffU) {
        addDiagnostic(diagnostics, "GRND grid exceeds native limits.");
        return false;
    }
    data.cells.assign(cellCount, GrndCell{});
    const auto triangleCount = data.mesh.indices.size() / 3U;
    for (std::size_t triangle = 0; triangle < triangleCount; ++triangle) {
        const auto& a = data.mesh.vertices[data.mesh.indices[triangle * 3U + 0U]].position;
        const auto& b = data.mesh.vertices[data.mesh.indices[triangle * 3U + 1U]].position;
        const auto& c = data.mesh.vertices[data.mesh.indices[triangle * 3U + 2U]].position;
        const float minX = std::min({ a.x, b.x, c.x });
        const float maxX = std::max({ a.x, b.x, c.x });
        const float minZ = std::min({ a.z, b.z, c.z });
        const float maxZ = std::max({ a.z, b.z, c.z });
        const auto clampCell = [](const float value, const float origin, const float size, const std::uint16_t count) {
            const auto raw = static_cast<long long>(std::floor((value - origin) / size));
            return static_cast<std::size_t>(std::clamp<long long>(raw, 0, static_cast<long long>(count) - 1));
        };
        const auto minCellX = clampCell(minX, options.originX, static_cast<float>(data.cellSizeX), data.gridX);
        const auto maxCellX = clampCell(maxX, options.originX, static_cast<float>(data.cellSizeX), data.gridX);
        const auto minCellZ = clampCell(minZ, options.originZ, static_cast<float>(data.cellSizeZ), data.gridZ);
        const auto maxCellZ = clampCell(maxZ, options.originZ, static_cast<float>(data.cellSizeZ), data.gridZ);
        for (std::size_t z = minCellZ; z <= maxCellZ; ++z) {
            for (std::size_t x = minCellX; x <= maxCellX; ++x) {
                data.cells[z * data.gridX + x].references.push_back(GrndTriangleReference{
                    .meshTriangleIndex = triangle,
                });
            }
        }
    }
    return synchronizeGrndSourceView(data, diagnostics);
}

bool synchronizeGrndSourceView(GrndData& data, std::vector<std::string>* diagnostics) {
    if (!validateMesh(data.mesh, diagnostics)) {
        return false;
    }
    if (data.gridX > 0x7fffU || data.gridZ > 0x7fffU || data.cellSizeX > 0x7fffU || data.cellSizeZ > 0x7fffU ||
        data.cells.size() > 0xffffU || data.cells.size() != static_cast<std::size_t>(data.gridX) * data.gridZ) {
        addDiagnostic(diagnostics, "GRND grid cannot be represented by the native cell table.");
        return false;
    }
    // Canonical strips encode one window each. Split sets at changes of
    // vertex format and before a signed stream reference could wrap.
    const auto triangleCount = data.mesh.indices.size() / 3U;
    std::vector<GrndTriangleSet> sets;
    std::vector<GrndTriangleReference> locations;
    std::map<std::uint32_t, std::uint16_t> offsets;
    const auto format = [](const MeshVertex& vertex) {
        if (vertex.diffuseColor && vertex.rawUserAttributesU32) return 0;
        if (vertex.diffuseColor) return vertex.hasNormal ? 0x2a : 0;
        if (vertex.rawUserAttributesU32) return vertex.hasNormal ? 0x2b : 0;
        return vertex.hasNormal ? 0x29 : 0x22;
    };
    for (std::size_t triangle = 0; triangle < triangleCount; ++triangle) {
        const auto metadata = metadataAt(data.mesh, triangle);
        const auto first = data.mesh.indices.begin() + static_cast<std::ptrdiff_t>(triangle * 3U);
        const auto type = format(data.mesh.vertices[*first]);
        if (!type || type != format(data.mesh.vertices[first[1]]) || type != format(data.mesh.vertices[first[2]])) {
            addDiagnostic(diagnostics, "GRND triangle requires a single supported vertex layout.");
            return false;
        }
        const auto stride = type == 0x22 ? 3U : type == 0x29 ? 6U : 7U;
        if (sets.empty() || sets.back().chunkType != type || sets.back().streamEntries.size() >= 0x8000U ||
            1U + (offsets.size() + 3U) * stride > 0xffffU) {
            if (sets.size() >= 0x8000U) {
                addDiagnostic(diagnostics, "GRND set index exceeds the signed reference domain.");
                return false;
            }
            offsets.clear();
            auto& set = sets.emplace_back();
            set.chunkType = static_cast<std::uint8_t>(type);
            set.recordWords = static_cast<std::uint8_t>(stride);
        }
        auto& set = sets.back();
        locations.push_back({static_cast<std::uint16_t>(sets.size() - 1U),
            static_cast<std::uint16_t>(set.streamEntries.size() + 1U), triangle});
        ++set.declaredTriangleCount;
        const bool reverse = (metadata.rawU16[2] & 0x8000U) != 0;
        set.streamEntries.push_back({3U, static_cast<std::uint16_t>(reverse ? 0xffffU : 0U)});
        for (std::size_t i = 0; i < 3U; ++i) {
            const auto index = first[reverse ? 2U - i : i];
            const auto [it, inserted] = offsets.emplace(index, static_cast<std::uint16_t>(2U + offsets.size() * stride));
            if (inserted) set.verticesByFloatIndex.emplace(it->second, data.mesh.vertices[index]);
            set.streamEntries.push_back({it->second, metadata.rawU16[i]});
        }
    }
    std::vector<bool> assigned(triangleCount, false);
    for (auto& cell : data.cells) {
        for (auto& reference : cell.references) {
            if (!reference.meshTriangleIndex.has_value() || *reference.meshTriangleIndex >= triangleCount) {
                addDiagnostic(diagnostics, "GRND cell contains a missing or out-of-range mesh triangle assignment.");
                return false;
            }
            const auto triangle = *reference.meshTriangleIndex;
            assigned[triangle] = true;
            reference = locations[triangle];
        }
    }
    if (std::find(assigned.begin(), assigned.end(), false) != assigned.end()) {
        addDiagnostic(diagnostics, "Every GRND triangle must be assigned to at least one grid cell.");
        return false;
    }

    data.triangleSets = std::move(sets);
    data.triangleSources.clear();
    data.coverage = GroundCoverage::Unqualified;
    data.gridCoverage = {};
    return true;
}

bool synchronizeGobjSourceView(GobjData& data, std::vector<std::string>* diagnostics) {
    data.coverage = GroundCoverage::Unqualified;
    for (auto& node : data.nodes) {
        node.coverage = {};
        node.streamTriangleSources.clear();
        if (node.streamMesh.indices.empty()) {
            node.attach.reset();
            continue;
        }
        if (!validateMesh(node.streamMesh, diagnostics)) {
            return false;
        }
        const bool anyDiffuse = std::any_of(node.streamMesh.vertices.begin(), node.streamMesh.vertices.end(),
            [](const auto& vertex) { return vertex.diffuseColor.has_value(); });
        const bool allDiffuse = std::all_of(node.streamMesh.vertices.begin(), node.streamMesh.vertices.end(),
            [](const auto& vertex) { return vertex.diffuseColor.has_value(); });
        const bool anyUser = std::any_of(node.streamMesh.vertices.begin(), node.streamMesh.vertices.end(),
            [](const auto& vertex) { return vertex.rawUserAttributesU32.has_value(); });
        const bool allUser = std::all_of(node.streamMesh.vertices.begin(), node.streamMesh.vertices.end(),
            [](const auto& vertex) { return vertex.rawUserAttributesU32.has_value(); });
        const bool hasNormals = std::all_of(node.streamMesh.vertices.begin(), node.streamMesh.vertices.end(),
            [](const auto& vertex) { return vertex.hasNormal; });
        if (anyDiffuse != allDiffuse || anyUser != allUser ||
            (!hasNormals && std::any_of(node.streamMesh.vertices.begin(), node.streamMesh.vertices.end(),
                [](const auto& vertex) { return vertex.hasNormal; }))) {
            addDiagnostic(diagnostics, "GOBJ vertex chunk attributes must be present on every vertex or no vertices.");
            return false;
        }
        if (anyDiffuse && anyUser) {
            addDiagnostic(diagnostics, "GOBJ vertices cannot combine diffuse colors with raw user attributes.");
            return false;
        }
        if ((anyDiffuse || anyUser) && !hasNormals) {
            addDiagnostic(diagnostics, "GOBJ diffuse and user-attribute layouts require normals on every vertex.");
            return false;
        }
        const std::uint8_t recordWords = (anyDiffuse || anyUser) ? 7U : (hasNormals ? 6U : 3U);
        if (node.streamMesh.vertices.size() > (std::numeric_limits<std::uint16_t>::max() - 1U) / recordWords) {
            addDiagnostic(diagnostics, "GOBJ mesh has too many vertices for its selected chunk layout.");
            return false;
        }
        if (!node.attach.has_value()) {
            node.attach.emplace();
        }
        auto& attach = *node.attach;
        attach.vertexChunk.chunkType = anyDiffuse ? 0x2AU : (anyUser ? 0x2BU : (hasNormals ? 0x29U : 0x22U));
        attach.vertexChunk.recordWords = recordWords;
        attach.vertexChunk.verticesByFloatIndex.clear();
        for (std::size_t vertex = 0; vertex < node.streamMesh.vertices.size(); ++vertex) {
            attach.vertexChunk.verticesByFloatIndex.emplace(
                static_cast<std::uint16_t>(2U + vertex * recordWords), node.streamMesh.vertices[vertex]);
        }
        attach.streamEntries.clear();
        const auto triangleCount = node.streamMesh.indices.size() / 3U;
        for (std::size_t triangle = 0; triangle < triangleCount; ++triangle) {
            const auto metadata = metadataAt(node.streamMesh, triangle);
            std::array<std::uint32_t, 3> indices{
                node.streamMesh.indices[triangle * 3U + 0U],
                node.streamMesh.indices[triangle * 3U + 1U],
                node.streamMesh.indices[triangle * 3U + 2U],
            };
            if ((metadata.rawU16[2] & 0x8000U) != 0U) {
                std::swap(indices[0], indices[2]);
            }
            if (triangle != 0U) {
                attach.streamEntries.push_back({3U, static_cast<std::uint16_t>(
                    (metadata.rawU16[2] & 0x8000U) ? 0xffffU : 0U), true});
            }
            for (std::size_t corner = 0; corner < 3U; ++corner) {
                attach.streamEntries.push_back(GobjStreamEntry{
                    .floatIndex = static_cast<std::uint16_t>(2U + indices[corner] * recordWords),
                    .flags = metadata.rawU16[corner],
                });
            }
        }
    }
    return true;
}

} // namespace spice::mld::model
