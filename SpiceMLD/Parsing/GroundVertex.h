#pragma once

#include "../Model/Types.h"
#include "../../SpiceRoot/Binary/EndianReader.h"

namespace spice::mld::parsing {

struct GroundVertexLayout {
    std::uint8_t chunkType = 0;
    std::uint8_t recordWords = 0;
    bool hasNormal = false;
    bool hasDiffuseColor = false;
    bool hasUserAttributes = false;
};

[[nodiscard]] inline std::optional<GroundVertexLayout> getGroundVertexLayout(const std::uint8_t chunkType) {
    switch (chunkType) {
    case 0x22U:
        return GroundVertexLayout{
            .chunkType = chunkType,
            .recordWords = 3U,
            .hasNormal = false,
            .hasDiffuseColor = false,
            .hasUserAttributes = false,
        };
    case 0x29U:
        return GroundVertexLayout{
            .chunkType = chunkType,
            .recordWords = 6U,
            .hasNormal = true,
            .hasDiffuseColor = false,
            .hasUserAttributes = false,
        };
    case 0x2AU:
        return GroundVertexLayout{
            .chunkType = chunkType,
            .recordWords = 7U,
            .hasNormal = true,
            .hasDiffuseColor = true,
            .hasUserAttributes = false,
        };
    case 0x2BU:
        return GroundVertexLayout{
            .chunkType = chunkType,
            .recordWords = 7U,
            .hasNormal = true,
            .hasDiffuseColor = false,
            .hasUserAttributes = true,
        };
    default:
        return std::nullopt;
    }
}

[[nodiscard]] inline bool isAlignedGroundFloatIndex(
    const std::uint16_t floatIndex,
    const std::uint16_t vertexCount,
    const std::uint8_t recordWords) {
    if (recordWords == 0U || floatIndex < 2U || ((floatIndex - 2U) % recordWords) != 0U) {
        return false;
    }
    return ((floatIndex - 2U) / recordWords) < vertexCount;
}

[[nodiscard]] inline std::optional<model::MeshVertex> readGroundStreamVertex(
    std::span<const std::uint8_t> bytes,
    spice::root::Endian endian,
    const std::size_t vertexOffset,
    const std::uint16_t floatIndex,
    const std::uint16_t vertexCount,
    const GroundVertexLayout& layout) {
    if (!isAlignedGroundFloatIndex(floatIndex, vertexCount, layout.recordWords)) {
        return std::nullopt;
    }

    const std::size_t positionOffset = static_cast<std::size_t>(vertexOffset) + static_cast<std::size_t>(floatIndex) * 4U;
    const auto bucket = static_cast<std::size_t>((floatIndex - 2U) / layout.recordWords);
    if (positionOffset + 12U > bytes.size()) {
        return std::nullopt;
    }

    model::MeshVertex vertex{};
    const spice::root::EndianReader reader(bytes, endian);
    vertex.position = model::Vec3{
        reader.try_read_f32(positionOffset + 0U).value_or(0.0F),
        reader.try_read_f32(positionOffset + 4U).value_or(0.0F),
        reader.try_read_f32(positionOffset + 8U).value_or(0.0F),
    };
    vertex.hasNormal = layout.hasNormal;
    if (layout.hasNormal) {
        const std::size_t normalOffset = static_cast<std::size_t>(vertexOffset) +
            ((bucket * layout.recordWords) + 5U) * 4U;
        if (normalOffset + 12U > bytes.size()) {
            return std::nullopt;
        }
        vertex.normal = model::Vec3{
            reader.try_read_f32(normalOffset + 0U).value_or(0.0F),
            reader.try_read_f32(normalOffset + 4U).value_or(1.0F),
            reader.try_read_f32(normalOffset + 8U).value_or(0.0F),
        };
    }
    if (layout.hasDiffuseColor || layout.hasUserAttributes) {
        const std::size_t attributeOffset = static_cast<std::size_t>(vertexOffset) +
            ((bucket * layout.recordWords) + 8U) * 4U;
        const auto rawValue = reader.try_read_u32(attributeOffset);
        if (!rawValue.has_value()) {
            return std::nullopt;
        }
        if (layout.hasDiffuseColor) {
            vertex.diffuseColor = model::ColorRgba8{
                .r = static_cast<std::uint8_t>((*rawValue >> 16U) & 0xFFU),
                .g = static_cast<std::uint8_t>((*rawValue >> 8U) & 0xFFU),
                .b = static_cast<std::uint8_t>(*rawValue & 0xFFU),
                .a = static_cast<std::uint8_t>((*rawValue >> 24U) & 0xFFU),
            };
        } else {
            vertex.rawUserAttributesU32 = *rawValue;
        }
    }
    return vertex;
}

} // namespace spice::mld::parsing
