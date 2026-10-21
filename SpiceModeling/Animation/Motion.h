#pragma once

#include "Animation/Enums.h"
#include "Animation/Keyframes.h"
#include "Animation/MotionTargetLayout.h"
#include "Structs/EndianStackReader.h"
#include "Structs/BaseLUT.h"

#include <algorithm>
#include <cstdint>
#include <map>
#include <optional>
#include <vector>

namespace spice::modeling::Animation {

struct Motion {
    static constexpr std::uint32_t StructSize = 16;

    std::uint32_t node_count = 0;
    std::uint32_t declared_frame_count = 0;
    InterpolationMode interpolation_mode = InterpolationMode::Linear;
    bool short_rot = false;
    KeyframeAttributes manual_keyframe_types = KeyframeAttributes::None;
    std::map<int, Keyframes> keyframes;

    [[nodiscard]] KeyframeAttributes keyframe_types() const {
        KeyframeAttributes result = manual_keyframe_types;
        for (const auto& [_, frames] : keyframes) {
            result |= frames.type;
        }
        return result;
    }

    [[nodiscard]] std::uint32_t frame_count() const {
        std::uint32_t result = 0;
        for (const auto& [_, frames] : keyframes) {
            result = std::max(result, frames.keyframe_count);
        }
        return result;
    }

    [[nodiscard]] bool has_any_attributes(KeyframeAttributes attributes) const {
        return (keyframe_types() & attributes) != KeyframeAttributes::None;
    }

    [[nodiscard]] bool is_shape_motion() const {
        return has_any_attributes(KeyframeAttributes::Vertex | KeyframeAttributes::Normal);
    }

    [[nodiscard]] bool is_camera_motion() const {
        return has_any_attributes(KeyframeAttributes::Angle | KeyframeAttributes::Roll | KeyframeAttributes::Target);
    }

    [[nodiscard]] bool is_spot_light_motion() const {
        return has_any_attributes(KeyframeAttributes::Spot);
    }

    [[nodiscard]] bool is_light_motion() const {
        return has_any_attributes(KeyframeAttributes::Intensity | KeyframeAttributes::LightColor | KeyframeAttributes::Vector);
    }

    [[nodiscard]] bool is_node_motion() const {
        return !is_shape_motion() && !is_camera_motion() && !is_spot_light_motion() && !is_light_motion();
    }

    [[nodiscard]] static Motion read(const Structs::EndianStackReader& reader,
                                     std::uint32_t address,
                                     std::uint32_t modelCount,
                                     std::uint32_t imageBase,
                                     bool shortRot = false) {
        MotionTargetLayout layout{};
        layout.lanes.reserve(modelCount);
        for (std::uint32_t node = 0; node < modelCount; ++node) {
            layout.lanes.push_back(MotionTargetLane{.node_index = node});
        }
        return read(
            reader,
            address,
            layout,
            imageBase,
            shortRot ? EulerRecordWidth::Short16 : EulerRecordWidth::Full32);
    }

    [[nodiscard]] static Motion read(const Structs::EndianStackReader& reader,
                                     std::uint32_t address,
                                     const MotionTargetLayout& targetLayout,
                                     std::uint32_t imageBase,
                                     EulerRecordWidth eulerWidth = EulerRecordWidth::Full32) {
        reader.describe_record(address, StructSize);
        if (reader.collecting()) reader.describe_numeric(address + 12U, 4U);
        std::uint32_t keyframeAddress = read_motion_pointer(reader, address, imageBase).value_or(0);
        const std::uint32_t declaredFrameCount = reader.read_u32(address + 4);
        const auto keyframeType = static_cast<KeyframeAttributes>(reader.read_u16(address + 8));
        const std::uint16_t tmp = reader.read_u16(address + 10);
        const auto mode = static_cast<InterpolationMode>((tmp >> 6) & 0x3u);
        const bool shortRot = eulerWidth == EulerRecordWidth::Short16;

        Motion result;
        result.declared_frame_count = declaredFrameCount;
        result.interpolation_mode = mode;
        result.node_count = targetLayout.lane_count();
        result.short_rot = shortRot;
        result.manual_keyframe_types = keyframeType;

        Structs::BaseLUT lut;
        for (const auto& lane : targetLayout.lanes) {
            result.keyframes.emplace(
                static_cast<int>(lane.node_index),
                read_keyframes(
                    reader,
                    keyframeAddress,
                    keyframeType,
                    imageBase,
                    shortRot,
                    lut,
                    lane.vertex_count,
                    lane.normal_count));
        }

        return result;
    }
};

} // namespace spice::modeling::Animation
