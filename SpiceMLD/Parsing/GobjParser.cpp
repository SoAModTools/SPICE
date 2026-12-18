#include "GroundVertex.h"
#include "GobjParser.h"

#include "../../SpiceRoot/Binary/EndianReader.h"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <string>
#include <unordered_set>

namespace spice::mld::parsing {
namespace {

constexpr std::uint32_t kGobjTag = 0x474F424AU; // "GOBJ"
constexpr std::uint32_t kRootNodeOffset = 0x10U;
constexpr std::uint32_t kNodeSize = 0x34U;
constexpr std::uint32_t kAttachPayloadOffset = 0x10U;
constexpr std::uint32_t kAttachPolyOffsetFromPayload = 76U;
constexpr float kPi = 3.14159265358979323846F;
constexpr float kTau = 2.0F * kPi;

struct GobjAttachLayout {
    std::uint32_t attachOffset = 0;
    std::uint32_t payloadOffset = 0;
    std::uint32_t vertexOffset = 0;
    std::uint32_t polyOffset = 0;
};

[[nodiscard]] std::string hexOffset(const std::uint32_t value) {
    constexpr char digits[] = "0123456789abcdef";
    std::string result = "0x00000000";
    auto v = value;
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

[[nodiscard]] std::uint32_t readTag(std::span<const std::uint8_t> bytes, const std::size_t offset) {
    return spice::root::EndianReader(bytes, spice::root::Endian::Big).try_read_u32(offset).value_or(0U);
}

[[nodiscard]] std::optional<std::uint32_t> addRelativeTarget(
    const std::uint32_t base,
    const std::int32_t relative,
    const std::size_t size) {
    if (relative == 0) {
        return std::nullopt;
    }
    const auto target = static_cast<std::int64_t>(base) + static_cast<std::int64_t>(relative);
    if (target < 0 || static_cast<std::uint64_t>(target) >= static_cast<std::uint64_t>(size)) {
        return std::nullopt;
    }
    return static_cast<std::uint32_t>(target);
}

[[nodiscard]] std::optional<GobjAttachLayout> readGobjAttachLayout(
    std::span<const std::uint8_t> bytes,
    spice::root::Endian endian,
    const std::uint32_t attachOffset,
    std::vector<std::string>& diagnostics) {
    if (static_cast<std::size_t>(attachOffset) + kAttachPayloadOffset + kAttachPolyOffsetFromPayload > bytes.size()) {
        diagnostics.push_back("GOBJ attach is truncated at " + hexOffset(attachOffset) + ".");
        return std::nullopt;
    }

    const std::uint32_t payloadOffset = attachOffset + kAttachPayloadOffset;
    const spice::root::EndianReader reader(bytes, endian);
    const auto vertexRel = reader.try_read_i32(payloadOffset);
    if (!vertexRel.has_value()) {
        diagnostics.push_back("GOBJ attach has no vertex pointer at " + hexOffset(attachOffset) + ".");
        return std::nullopt;
    }

    const auto vertexOffset = addRelativeTarget(payloadOffset, *vertexRel, bytes.size());
    if (!vertexOffset.has_value()) {
        diagnostics.push_back("GOBJ attach vertex pointer is out of bounds at " + hexOffset(attachOffset) + ".");
        return std::nullopt;
    }

    const std::uint32_t polyOffset = payloadOffset + kAttachPolyOffsetFromPayload;
    if (static_cast<std::size_t>(polyOffset) >= bytes.size() || polyOffset >= *vertexOffset) {
        diagnostics.push_back("GOBJ attach poly chunks are out of bounds at " + hexOffset(attachOffset) + ".");
        return std::nullopt;
    }

    return GobjAttachLayout{
        .attachOffset = attachOffset,
        .payloadOffset = payloadOffset,
        .vertexOffset = *vertexOffset,
        .polyOffset = polyOffset,
    };
}

[[nodiscard]] float readBams32Radians(std::span<const std::uint8_t> bytes, spice::root::Endian endian, const std::size_t offset) {
    const spice::root::EndianReader reader(bytes, endian);
    return static_cast<float>(reader.try_read_i32(offset).value_or(0)) * (kTau / 65536.0F);
}

[[nodiscard]] model::Vec3 readVec3F32(std::span<const std::uint8_t> bytes, spice::root::Endian endian, const std::size_t offset) {
    const spice::root::EndianReader reader(bytes, endian);
    return model::Vec3{
        reader.try_read_f32(offset + 0U).value_or(0.0F),
        reader.try_read_f32(offset + 4U).value_or(0.0F),
        reader.try_read_f32(offset + 8U).value_or(0.0F),
    };
}

[[nodiscard]] model::Vec3 readVec3Bams32(std::span<const std::uint8_t> bytes, spice::root::Endian endian, const std::size_t offset) {
    return model::Vec3{
        readBams32Radians(bytes, endian, offset + 0U),
        readBams32Radians(bytes, endian, offset + 4U),
        readBams32Radians(bytes, endian, offset + 8U),
    };
}

[[nodiscard]] model::Quat eulerRadiansToQuaternionXYZ(const model::Vec3& radians) {
    const float cx = std::cos(radians.x * 0.5f);
    const float sx = std::sin(radians.x * 0.5f);
    const float cy = std::cos(radians.y * 0.5f);
    const float sy = std::sin(radians.y * 0.5f);
    const float cz = std::cos(radians.z * 0.5f);
    const float sz = std::sin(radians.z * 0.5f);

    return model::Quat{
        sx * cy * cz + cx * sy * sz,
        cx * sy * cz - sx * cy * sz,
        cx * cy * sz + sx * sy * cz,
        cx * cy * cz - sx * sy * sz,
    };
}

[[nodiscard]] model::Transform readNodeTransform(
    std::span<const std::uint8_t> bytes,
    spice::root::Endian endian,
    const std::uint32_t nodeOffset) {
    model::Transform result{};
    result.position = readVec3F32(bytes, endian, nodeOffset + 8U);
    result.rotationRaw = readVec3Bams32(bytes, endian, nodeOffset + 0x14U);
    result.rotation = eulerRadiansToQuaternionXYZ(result.rotationRaw);
    result.scale = readVec3F32(bytes, endian, nodeOffset + 0x20U);
    return result;
}

[[nodiscard]] model::MeshData readGobjTriangleStreamMesh(
    std::span<const std::uint8_t> bytes,
    spice::root::Endian endian,
    const std::uint32_t sourceOffset,
    const GobjAttachLayout& layout,
    model::GobjAttach* sourceAttach,
    model::GobjNodeCoverage& coverage,
    std::vector<model::GobjTriangleSource>* triangleSources,
    std::vector<std::string>& diagnostics) {
    model::MeshData mesh{};
    using Status = model::GobjAttachmentStatus;
    coverage.attachment = Status::Invalid;
    if (static_cast<std::size_t>(layout.vertexOffset) + 8U > bytes.size()) {
        return mesh;
    }

    const spice::root::EndianReader reader(bytes, endian);
    const auto header1 = reader.try_read_u32(layout.vertexOffset);
    const auto header2 = reader.try_read_u32(static_cast<std::size_t>(layout.vertexOffset) + 4U);
    if (!header1.has_value() || !header2.has_value()) {
        return mesh;
    }

    coverage.declaredGroups = reader.try_read_i32(layout.attachOffset + 0x14U);
    const auto vertexChunkType = static_cast<std::uint8_t>(*header1 & 0xFFU);
    const auto vertexLayout = getGroundVertexLayout(vertexChunkType);
    if (!vertexLayout.has_value()) {
        coverage.attachment = Status::Unsupported;
        diagnostics.push_back("GOBJ stream parser skipped unsupported vertex chunk at " + hexOffset(layout.vertexOffset) + ".");
        return mesh;
    }

    const auto vertexCount = static_cast<std::uint16_t>(*header2 >> 16U);
    if (sourceAttach != nullptr) {
        sourceAttach->sourceAttachOffset = layout.attachOffset;
        sourceAttach->prefixBytes.assign(
            bytes.begin() + static_cast<std::ptrdiff_t>(layout.attachOffset),
            bytes.begin() + static_cast<std::ptrdiff_t>(layout.polyOffset));
        sourceAttach->vertexChunk.chunkType = vertexChunkType;
        sourceAttach->vertexChunk.recordWords = vertexLayout->recordWords;
        sourceAttach->vertexChunk.headerWord0 = *header1;
        sourceAttach->vertexChunk.headerWord1 = *header2;
    }
    struct Entry {
        std::uint16_t floatIndex = 0;
        std::uint16_t flags = 0;
        std::size_t streamIndex = 0;
        std::size_t flagSourceOffset = 0;
        model::MeshVertex vertex{};
    };

    std::vector<Entry> run{};
    std::size_t runCount = 0;
    std::size_t separatorCount = 0;
    std::size_t controlCount = 0;
    const auto appendRunTriangles = [&]() {
        if (run.size() < 3U) {
            run.clear();
            return;
        }
        ++runCount;
        for (std::size_t i = 0; i + 2U < run.size(); ++i) {
            const auto base = static_cast<std::uint32_t>(mesh.vertices.size());
            if ((run[i + 2U].flags & 0x8000U) != 0U) {
                mesh.vertices.push_back(run[i + 2U].vertex);
                mesh.vertices.push_back(run[i + 1U].vertex);
                mesh.vertices.push_back(run[i + 0U].vertex);
            } else {
                mesh.vertices.push_back(run[i + 0U].vertex);
                mesh.vertices.push_back(run[i + 1U].vertex);
                mesh.vertices.push_back(run[i + 2U].vertex);
            }
            mesh.indices.push_back(base + 0U);
            mesh.indices.push_back(base + 1U);
            mesh.indices.push_back(base + 2U);
            mesh.triangleMetadata.push_back(model::TriangleMetadata{
                .rawU16 = { run[i + 0U].flags, run[i + 1U].flags, run[i + 2U].flags },
            });
            if (triangleSources != nullptr) {
                triangleSources->push_back(model::GobjTriangleSource{
                    .streamIndex = run[i].streamIndex,
                    .flagSourceOffsets = {
                        run[i + 0U].flagSourceOffset,
                        run[i + 1U].flagSourceOffset,
                        run[i + 2U].flagSourceOffset,
                    },
                });
            }
        }
        run.clear();
    };

    // The first group header ends at polyOffset. Header words can also be
    // aligned vertex indices, so never infer native boundaries from alignment.
    const auto groups = coverage.declaredGroups.value_or(-1);
    const bool legacy = groups == 0 && reader.try_read_u32(layout.polyOffset - 4U) == 0U;
    const auto readPairs = [&](std::size_t begin, std::size_t end) {
        bool valid = true;
        for (std::size_t offset = begin; offset + 4U <= end; offset += 4U) {
            const auto floatIndex = reader.try_read_u16(offset);
            const auto flags = reader.try_read_u16(offset + 2U);
            if (!floatIndex.has_value() || !flags.has_value()) {
                valid = false;
                break;
            }
            if (legacy && (*floatIndex == 0xFFFFU || *flags == 0xFFFFU)) {
                if (sourceAttach != nullptr) {
                    sourceAttach->streamEntries.push_back(model::GobjStreamEntry{
                        .floatIndex = *floatIndex,
                        .flags = *flags,
                        .separator = true,
                    });
                }
                ++separatorCount;
                appendRunTriangles();
                continue;
            }

            const auto vertex = readGroundStreamVertex(
                bytes,
                endian,
                layout.vertexOffset,
                *floatIndex,
                vertexCount,
                *vertexLayout);
            if (!vertex.has_value()) {
                if (sourceAttach != nullptr) {
                    sourceAttach->streamEntries.push_back(model::GobjStreamEntry{
                        .floatIndex = *floatIndex,
                        .flags = *flags,
                    });
                }
                valid = false;
                ++controlCount;
                appendRunTriangles();
                continue;
            }

            const auto flagSourceOffset = absoluteSourceOffset(sourceOffset, offset + 2U);
            if (!flagSourceOffset.has_value()) {
                diagnostics.push_back("GOBJ triangle metadata source offset overflowed at " + hexOffset(layout.attachOffset) + ".");
                appendRunTriangles();
                valid = false;
                break;
            }

            if (sourceAttach != nullptr) {
                sourceAttach->streamEntries.push_back(model::GobjStreamEntry{
                    .floatIndex = *floatIndex,
                    .flags = *flags,
                });
                sourceAttach->vertexChunk.verticesByFloatIndex.emplace(*floatIndex, *vertex);
            }

            run.push_back(Entry{
                .floatIndex = *floatIndex,
                .flags = *flags,
                .streamIndex = (offset - layout.polyOffset) / 4U,
                .flagSourceOffset = *flagSourceOffset,
                .vertex = *vertex,
            });
        }
        appendRunTriangles();
        return valid;
    };

    if (legacy) {
        // Older SPICE output has a separator-delimited stream and no groups.
        // Preserve its mesh for editing without certifying native coverage.
        readPairs(layout.polyOffset, layout.vertexOffset);
        coverage.attachment = Status::Unsupported;
    } else {
        auto cursor = static_cast<std::size_t>(layout.polyOffset) - 4U;
        for (std::int32_t group = 0; group < groups; ++group) {
            if (cursor + 4U > layout.vertexOffset) break;
            const auto count = reader.read_u16(cursor);
            // The first header is in prefixBytes. Subsequent ones occupy
            // stream words and keep triangle stream indices addressable.
            if (group && sourceAttach)
                sourceAttach->streamEntries.push_back({count, reader.read_u16(cursor + 2U), true});
            cursor += 4U;
            if (count > (layout.vertexOffset - cursor) / 4U) break;
            const auto end = cursor + count * 4U;
            if (readPairs(cursor, end) && count >= 3U) ++coverage.decodedGroups;
            cursor = end;
        }
        const auto poolEnd = static_cast<std::size_t>(layout.vertexOffset) + 8U + vertexCount * vertexLayout->recordWords * 4U;
        coverage.attachment = groups > 0 && cursor == layout.vertexOffset && poolEnd <= bytes.size() &&
            coverage.decodedGroups == static_cast<std::size_t>(groups)
            ? Status::Complete : (mesh.indices.empty() ? Status::Unsupported : Status::Partial);
    }
    if (coverage.attachment != Status::Complete)
        diagnostics.push_back("GOBJ group coverage is incomplete at " + hexOffset(layout.attachOffset) + ".");

    if (!mesh.indices.empty()) {
        diagnostics.push_back("GOBJ stream parser produced " + std::to_string(mesh.indices.size() / 3U) +
            " triangle(s) across " + std::to_string(runCount) +
            " run(s) using vertex chunk " + hexOffset(vertexChunkType) +
            " at " + hexOffset(layout.attachOffset) +
            " after " + std::to_string(separatorCount) + " separator(s) and " +
            std::to_string(controlCount) + " control record(s).");
    }
    return mesh;
}

struct WalkContext {
    std::span<const std::uint8_t> bytes{};
    spice::root::Endian endian = spice::root::Endian::Big;
    GobjDecodeResult* result = nullptr;
    std::unordered_set<std::uint32_t> visited{};
};

// Use a work stack so a deep sibling chain cannot exhaust the C++ call stack.
void walkNodes(WalkContext& context) {
    struct Pending {
        std::uint32_t offset;
        std::optional<std::size_t> parent;
        std::optional<std::size_t> from;
        bool sibling{};
    };
    std::vector<Pending> pending{{kRootNodeOffset, {}, {}}};
    while (!pending.empty()) {
        const auto [nodeOffset, parentIndex, from, sibling] = pending.back();
        pending.pop_back();
        if (nodeOffset < kRootNodeOffset || static_cast<std::size_t>(nodeOffset) + kNodeSize > context.bytes.size()
            || !context.visited.insert(nodeOffset).second) {
            if (from) {
                auto& coverage = context.result->nodes[*from].coverage;
                (sibling ? coverage.badSibling : coverage.badChild) = true;
            }
            context.result->diagnostics.push_back("Invalid or repeated GOBJ node at " + hexOffset(nodeOffset) + ".");
            continue;
        }
        GobjNode node{};
        node.sourceNodeOffset = nodeOffset;
        node.sourceBytes.assign(
            context.bytes.begin() + static_cast<std::ptrdiff_t>(nodeOffset),
            context.bytes.begin() + static_cast<std::ptrdiff_t>(nodeOffset + kNodeSize));
        node.parentNodeIndex = parentIndex;
        node.transform = readNodeTransform(context.bytes, context.endian, nodeOffset);

        const spice::root::EndianReader reader(context.bytes, context.endian);
        const auto attachRel = reader.try_read_i32(nodeOffset);
        node.coverage.tag = reader.read_u16(nodeOffset + 6U);
        node.lookupTag = node.coverage.tag;
        if (attachRel.value_or(0) != 0) {
            node.coverage.attachment = model::GobjAttachmentStatus::Invalid;
            if (const auto attachOffset = addRelativeTarget(nodeOffset, *attachRel, context.bytes.size())) {
                if (const auto layout = readGobjAttachLayout(context.bytes, context.endian, *attachOffset, context.result->diagnostics)) {
                    node.sourceAttachOffset = layout->attachOffset;
                    node.attach.emplace();
                    node.streamMesh = readGobjTriangleStreamMesh(
                        context.bytes,
                        context.endian,
                        context.result->sourceOffset,
                        *layout,
                        &*node.attach,
                        node.coverage,
                        &node.streamTriangleSources,
                        context.result->diagnostics);
                }
            }
        }

        const std::size_t nodeIndex = context.result->nodes.size();
        context.result->nodes.push_back(std::move(node));
        if (parentIndex) {
            context.result->nodes[*parentIndex].childNodeIndices.push_back(nodeIndex);
        } else {
            context.result->rootNodeIndices.push_back(nodeIndex);
        }

        // Each displacement is relative to its own field. Push the sibling
        // first so traversal and source identities remain root, child, sibling.
        for (const auto field : {0x30U, 0x2cU}) {
            const auto relative = reader.read_i32(nodeOffset + field);
            if (!relative) continue;
            const auto target = addRelativeTarget(nodeOffset + field, relative, context.bytes.size());
            pending.push_back({target.value_or(0U), field == 0x30U ? parentIndex : std::optional{nodeIndex},
                nodeIndex, field == 0x30U});
        }
    }
}

} // namespace

GobjDecodeResult GobjParser::decode(std::span<const std::uint8_t> blockBytes, const std::uint32_t sourceOffset, const spice::root::Endian endian) const {
    GobjDecodeResult result{};
    result.data.coverage = model::GroundCoverage::Unreadable;
    result.sourceOffset = sourceOffset;

    if (blockBytes.size() < kRootNodeOffset + kNodeSize) {
        result.diagnostics.push_back("GOBJ block at " + hexOffset(sourceOffset) + " is too small.");
        return result;
    }

    if (readTag(blockBytes, 0U) != kGobjTag) {
        result.diagnostics.push_back("GOBJ block at " + hexOffset(sourceOffset) + " does not start with GOBJ magic.");
        return result;
    }

    const spice::root::EndianReader reader(blockBytes, endian);
    const auto declaredSize = reader.try_read_u32(4U);
    if (!declaredSize.has_value() || *declaredSize < kRootNodeOffset + kNodeSize || *declaredSize > blockBytes.size()) {
        result.diagnostics.push_back("GOBJ block at " + hexOffset(sourceOffset) + " has an invalid declared size.");
        return result;
    }

    const auto bytes = blockBytes.first(static_cast<std::size_t>(*declaredSize));
    result.data.outerHeaderBytes.assign(bytes.begin(), bytes.begin() + kRootNodeOffset);
    WalkContext context{
        .bytes = bytes,
        .endian = endian,
        .result = &result,
    };

    walkNodes(context);
    bool complete = !result.nodes.empty();
    std::size_t streamMeshCount = 0;
    for (const auto& node : result.nodes) {
        const auto& coverage = node.coverage;
        if (coverage.badChild || coverage.badSibling ||
            (coverage.attachment != model::GobjAttachmentStatus::Absent &&
             coverage.attachment != model::GobjAttachmentStatus::Complete)) complete = false;
        if (!node.streamMesh.indices.empty()) {
            ++streamMeshCount;
        }
    }

    result.data.nodes = result.nodes;
    result.data.rootNodeIndices = result.rootNodeIndices;

    result.data.coverage = !complete ? model::GroundCoverage::Partial :
        streamMeshCount ? model::GroundCoverage::Complete : model::GroundCoverage::Empty;
    result.decoded = complete || streamMeshCount > 0;
    result.diagnostics.push_back("GOBJ decoded at " + hexOffset(sourceOffset) +
        ": nodes=" + std::to_string(result.nodes.size()) +
        ", streamMeshes=" + std::to_string(streamMeshCount) + ".");
    return result;
}

} // namespace spice::mld::parsing
