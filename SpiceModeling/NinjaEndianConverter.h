#pragma once

#include "Animation/MotionTargetLayout.h"
#include "Structs/Endian.h"
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace spice::modeling {

enum class NinjaEndianStatus { Converted, AlreadyTarget, Incomplete, Invalid };
enum class NinjaEndianSeverity { Warning, Error };
enum class NinjaEndianDiagnosticCode {
    UnsupportedTag, MissingMotionContext, UnresolvedField, ConflictingFieldLayout,
    InvalidLength, OutOfBounds, InvalidRelocation, InvalidStructure, VerificationFailed
};

struct NinjaEndianRange {
    std::size_t offset{};
    std::size_t length{};
    bool operator==(const NinjaEndianRange&) const = default;
};

struct NinjaEndianDiagnostic {
    NinjaEndianDiagnosticCode code{};
    NinjaEndianSeverity severity{ NinjaEndianSeverity::Error };
    NinjaEndianRange range{};
    std::string description;
};

struct NinjaMotionInterpretation {
    Animation::MotionTargetLayout targetLayout;
    Animation::EulerRecordWidth eulerWidth{ Animation::EulerRecordWidth::Full32 };
};

struct NinjaEndianContext {
    // Source order is required; detection and container policy are outside this API.
    explicit NinjaEndianContext(Structs::Endian source) : sourceEndian(source) {}
    Structs::Endian sourceEndian;
    std::vector<NinjaMotionInterpretation> motionInterpretations;
};

struct NinjaEndianInspection {
    bool complete{};
    bool valid{ true };
    std::size_t numericFieldCount{};
    std::size_t numericByteCount{};
    std::size_t preservedByteCount{};
    std::vector<NinjaEndianRange> unresolvedRanges;
    std::vector<NinjaEndianDiagnostic> diagnostics;
};

struct NinjaEndianConversionResult {
    NinjaEndianStatus status{ NinjaEndianStatus::Invalid };
    std::vector<std::uint8_t> bytes;
    NinjaEndianInspection inspection;
    [[nodiscard]] bool ok() const noexcept {
        return status == NinjaEndianStatus::Converted || status == NinjaEndianStatus::AlreadyTarget;
    }
};

class NinjaEndianConverter {
public:
    // Exactly one tagged unit at offset zero, optionally followed by its POF0.
    [[nodiscard]] static NinjaEndianInspection inspect(std::span<const std::uint8_t> bytes,
                                                       const NinjaEndianContext& context);
    [[nodiscard]] static NinjaEndianConversionResult convert(std::span<const std::uint8_t> bytes,
        const NinjaEndianContext& context, Structs::Endian targetEndian);
};

} // namespace spice::modeling
