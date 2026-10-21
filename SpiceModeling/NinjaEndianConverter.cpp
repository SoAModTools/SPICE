#include "NinjaEndianConverter.h"

#include "Animation/Motion.h"
#include "File/NinjaPof0.h"
#include "File/NinjaTextureList.h"
#include "ObjectData/Node.h"

#include <algorithm>
#include <map>
#include <optional>
#include <set>
#include <stdexcept>
#include <utility>

namespace spice::modeling {
namespace {
using Code = NinjaEndianDiagnosticCode;
using Endian = Structs::Endian;

struct Failure : std::runtime_error {
    Code code;
    NinjaEndianRange range;
    bool invalid;
    Failure(Code c, std::size_t offset, std::size_t length, const char* message, bool bad = true)
        : std::runtime_error(message), code(c), range{offset, length}, invalid(bad) {}
};
struct Field {
    std::uint8_t width;
    Endian endian;
    bool operator==(const Field&) const = default;
};
struct Pointer {
    std::uint32_t raw{}, imageBase{};
    bool add{}, allOnesNull{};
    bool operator==(const Pointer&) const = default;
};

class FieldMap final : public detail::NativeFieldCollector {
public:
    std::size_t payloadEnd{};
    std::map<std::uint32_t, Field> fields;
    std::map<std::uint32_t, std::size_t> fixed;
    std::map<std::uint32_t, Pointer> pointers;
    std::map<std::uint32_t, std::uint8_t> records;

    void bounds(std::size_t offset, std::size_t length) const {
        if (offset < 8U || offset > payloadEnd || length > payloadEnd - offset)
            throw Failure(Code::OutOfBounds, offset, length, "Field or record crosses the owning native payload.");
    }
    void numeric(std::uint32_t offset, std::uint8_t width, Endian endian) override {
        if (offset != 4U) bounds(offset, width);
        auto next = fields.lower_bound(offset);
        if (next != fields.end() && next->first == offset && next->second == Field{width, endian}) return;
        if ((next != fields.end() && static_cast<std::uint64_t>(offset) + width > next->first)
            || (next != fields.begin() && static_cast<std::uint64_t>(std::prev(next)->first) + std::prev(next)->second.width > offset))
            throw Failure(Code::ConflictingFieldLayout, offset, width, "Overlapping numeric fields disagree on width or byte order.");
        auto byte = fixed.upper_bound(offset);
        if ((byte != fixed.end() && static_cast<std::uint64_t>(offset) + width > byte->first)
            || (byte != fixed.begin() && std::prev(byte)->first + std::prev(byte)->second > offset))
            throw Failure(Code::ConflictingFieldLayout, offset, width, "Numeric field overlaps fixed-order bytes.");
        fields.emplace(offset, Field{width, endian});
    }
    void bytes(std::uint32_t offset, std::size_t length, std::string_view) override {
        if (!length) return;
        auto next = fields.lower_bound(offset);
        if ((next != fields.end() && offset + length > next->first)
            || (next != fields.begin() && std::prev(next)->first + std::prev(next)->second.width > offset))
            throw Failure(Code::ConflictingFieldLayout, offset, length, "Fixed-order bytes overlap a numeric field.");
        auto begin = fixed.lower_bound(offset);
        if (begin != fixed.begin() && std::prev(begin)->first + std::prev(begin)->second >= offset) --begin;
        auto end = begin;
        std::size_t first = offset, last = offset + length;
        while (end != fixed.end() && end->first <= last) {
            if (end->first + end->second < first) { ++end; begin = end; continue; }
            first = std::min<std::size_t>(first, end->first);
            last = std::max(last, end->first + end->second);
            ++end;
        }
        fixed.erase(begin, end);
        fixed.emplace(static_cast<std::uint32_t>(first), last - first);
    }
    void record(std::uint32_t offset, std::size_t length, std::uint8_t alignment) override {
        bounds(offset, length);
        records[offset] = std::max(records[offset], alignment);
    }
    void unresolved(std::uint32_t offset, std::size_t length, std::string_view reason) override {
        const std::string message(reason);
        throw Failure(Code::UnresolvedField, offset, length, message.c_str(), false);
    }
    void pointer(std::uint32_t offset, std::uint32_t raw, std::uint32_t imageBase,
                 bool addBase, bool allOnesNull) override {
        const Pointer info{raw, imageBase, addBase, allOnesNull};
        const auto [it, added] = pointers.emplace(offset, info);
        if (!added && it->second != info)
            throw Failure(Code::ConflictingFieldLayout, offset, 4U, "Pointer interpretations disagree.");
        if (raw == 0 || (allOnesNull && raw == UINT32_MAX)) return;
        // Tagged payload bases are represented by the existing readers as -base.
        const std::uint64_t base = addBase ? imageBase : (0U - imageBase);
        const std::uint64_t target = raw + base;
        if (target < 8U || target > payloadEnd)
            throw Failure(Code::InvalidRelocation, offset, 4U, "Native pointer targets outside its owning payload.");
    }
};

struct Analysis { NinjaEndianInspection report; FieldMap map; };

void issue(Analysis& result, Code code, NinjaEndianRange range, const std::string& text, bool invalid) {
    result.report.valid &= !invalid;
    result.report.diagnostics.push_back({code, NinjaEndianSeverity::Error, range, text});
}

[[nodiscard]] Analysis analyze(std::span<const std::uint8_t> bytes, const NinjaEndianContext& context) {
    Analysis result;
    try {
        if (context.sourceEndian != Endian::Little && context.sourceEndian != Endian::Big)
            throw Failure(Code::InvalidStructure, 0, 0, "Invalid source endian selection.");
        if (bytes.size() < 8U || bytes.size() > UINT32_MAX)
            throw Failure(Code::InvalidLength, 0, bytes.size(), "Input must contain one native tagged unit within 32-bit bounds.");
        const auto data = std::span<const std::byte>(reinterpret_cast<const std::byte*>(bytes.data()), bytes.size());
        const Structs::EndianStackReader header(data, context.sourceEndian);
        const std::string tag(reinterpret_cast<const char*>(bytes.data()), 4U);
        const auto payloadSize = header.read_u32(4U);
        if (payloadSize > bytes.size() - 8U)
            throw Failure(Code::InvalidLength, 4, 4, "Tagged length overruns the input.");
        const auto end = static_cast<std::size_t>(payloadSize) + 8U;
        result.map.payloadEnd = end;
        result.map.bytes(0U, 4U, "tag");
        result.map.numeric(4U, 4U, context.sourceEndian);
        const Structs::EndianStackReader reader(data.first(end), context.sourceEndian, &result.map);
        if (tag == "NJCM") {
            ObjectData::NodeReadContext nodes;
            nodes.image_base = 0U - 8U;
            nodes.read_attach = true;
            (void)ObjectData::Node::read(reader, 8U, ObjectData::Enums::ModelFormat::SA2, nodes);
        } else if (tag == "NMDM" || tag == "NSSM" || tag == "NCAM") {
            reader.require_range(8U, 16U);
            const auto mask = reader.read_u16(16U);
            if (mask & 0xC000U)
                throw Failure(Code::UnresolvedField, 16, 2, "Unknown motion channel bits.", false);
            if ((reader.read_u16(18U) & 15U) != Animation::channel_count(static_cast<Animation::KeyframeAttributes>(mask)))
                throw Failure(Code::InvalidStructure, 18, 2, "Style channel count disagrees with the channel mask.");
            if (context.motionInterpretations.empty())
                throw Failure(Code::MissingMotionContext, 8, payloadSize, "Motion target layout and Euler width are required.", false);
            for (const auto& interpretation : context.motionInterpretations) {
                if (interpretation.eulerWidth != Animation::EulerRecordWidth::Full32
                    && interpretation.eulerWidth != Animation::EulerRecordWidth::Short16)
                    throw Failure(Code::InvalidStructure, 8, 16, "Invalid Euler record width.");
                for (const auto& lane : interpretation.targetLayout.lanes) {
                    if (((mask & 16U) && !lane.vertex_count) || ((mask & 32U) && !lane.normal_count))
                        throw Failure(Code::MissingMotionContext, 8, payloadSize, "Shape conversion requires explicit target array counts.", false);
                }
                (void)Animation::Motion::read(reader, 8U, interpretation.targetLayout, 0U - 8U, interpretation.eulerWidth);
            }
        } else if (tag == "NJTL" || tag == "GJTL") {
            File::describeNinjaTextureList(reader, 8U);
        } else {
            throw Failure(Code::UnsupportedTag, 0, 4, tag == "NJBM"
                ? "NJBM basic-attach storage is not described by the native parser."
                : "This tagged native structure has no field description.", false);
        }

        // The sole permitted trailing block is the primary unit's POF0.
        if (end != bytes.size()) {
            if (bytes.size() - end < 8U || std::string(reinterpret_cast<const char*>(bytes.data() + end), 4U) != "POF0"
                || header.read_u32(static_cast<std::uint32_t>(end + 4U)) != bytes.size() - end - 8U)
                throw Failure(Code::InvalidLength, end, bytes.size() - end, "Unexpected trailing content or invalid POF0 extent.");
            // POF0 header lies outside the primary payload's pointer domain.
            result.map.bytes(static_cast<std::uint32_t>(end), 4U, "POF0 tag");
            result.map.fields.emplace(static_cast<std::uint32_t>(end + 4U), Field{4U, context.sourceEndian});
            result.map.bytes(static_cast<std::uint32_t>(end + 8U), bytes.size() - end - 8U, "POF0 stream");
            const auto pof = File::decodeNinjaPof0(data.subspan(end + 8U));
            if (!pof.issues.empty())
                throw Failure(Code::InvalidRelocation, end + 8U + pof.issues.front().offset, 1U, pof.issues.front().message.c_str());
            for (const auto& relocation : pof.entries) {
                const auto field64 = static_cast<std::uint64_t>(8U) + relocation.pointerOffset;
                if (field64 + 4U > end)
                    throw Failure(Code::InvalidRelocation, end + 8U + relocation.encodedOffset, relocation.encodedSize, "POF0 field crosses the native payload.");
                const auto field = static_cast<std::uint32_t>(field64);
                if (!result.map.pointers.contains(field))
                    throw Failure(Code::UnresolvedField, field, 4U, "POF0 identifies a field not described as a native pointer.", false);
            }
        }

        std::map<std::size_t, std::size_t> coverage;
        for (const auto& [offset, field] : result.map.fields) {
            coverage.emplace(offset, field.width);
        }
        for (const auto& [offset, length] : result.map.fixed) coverage.emplace(offset, length);
        std::size_t cursor = 0;
        for (const auto& [offset, length] : coverage) {
            if (offset > cursor) {
                // A declared native record may be preceded by its alignment bytes.
                const auto record = result.map.records.find(static_cast<std::uint32_t>(offset));
                if (record != result.map.records.end() && offset - cursor < record->second
                    && offset % record->second == 0U) {
                    result.map.bytes(static_cast<std::uint32_t>(cursor), offset - cursor, "record alignment");
                } else result.report.unresolvedRanges.push_back({cursor, offset - cursor});
            }
            cursor = offset + length;
        }
        if (cursor < bytes.size()) {
            if (bytes.size() == end && bytes.size() - cursor < 4U && end % 4U == 0U)
                result.map.bytes(static_cast<std::uint32_t>(cursor), bytes.size() - cursor, "tagged payload alignment");
            else result.report.unresolvedRanges.push_back({cursor, bytes.size() - cursor});
        }
        // Payload alignment before an attached POF0 follows the same four-byte rule.
        for (auto it = result.report.unresolvedRanges.begin(); it != result.report.unresolvedRanges.end();) {
            if (it->offset + it->length == end && it->length < 4U && end % 4U == 0U) {
                result.map.bytes(static_cast<std::uint32_t>(it->offset), it->length, "tagged payload alignment");
                it = result.report.unresolvedRanges.erase(it);
            } else ++it;
        }
        for (const auto& range : result.report.unresolvedRanges)
            issue(result, Code::UnresolvedField, range, "Payload storage has no field or established padding description.", false);
    } catch (const Failure& failure) {
        issue(result, failure.code, failure.range, failure.what(), failure.invalid);
        if (failure.code == Code::UnresolvedField) result.report.unresolvedRanges.push_back(failure.range);
    } catch (const std::out_of_range& failure) {
        issue(result, Code::OutOfBounds, {8U, bytes.size() > 8U ? bytes.size() - 8U : 0U}, failure.what(), true);
    } catch (const std::exception& failure) {
        issue(result, Code::InvalidStructure, {0U, bytes.size()}, failure.what(), true);
    }
    result.report.numericFieldCount = result.map.fields.size();
    for (const auto& [_, field] : result.map.fields) result.report.numericByteCount += field.width;
    for (const auto& [_, length] : result.map.fixed) result.report.preservedByteCount += length;
    result.report.complete = result.report.valid && result.report.diagnostics.empty();
    return result;
}
} // namespace

NinjaEndianInspection NinjaEndianConverter::inspect(std::span<const std::uint8_t> bytes, const NinjaEndianContext& context) {
    return analyze(bytes, context).report;
}

NinjaEndianConversionResult NinjaEndianConverter::convert(std::span<const std::uint8_t> bytes,
    const NinjaEndianContext& context, Endian targetEndian) {
    auto source = analyze(bytes, context);
    NinjaEndianConversionResult result;
    result.inspection = source.report;
    if (!source.report.complete) {
        result.status = source.report.valid ? NinjaEndianStatus::Incomplete : NinjaEndianStatus::Invalid;
        return result;
    }
    if (targetEndian != Endian::Little && targetEndian != Endian::Big) {
        result.inspection.complete = result.inspection.valid = false;
        result.inspection.diagnostics.push_back({Code::InvalidStructure, NinjaEndianSeverity::Error, {}, "Invalid target endian selection."});
        return result;
    }
    std::vector<std::uint8_t> output(bytes.begin(), bytes.end());
    if (context.sourceEndian != targetEndian) {
        for (const auto& [offset, field] : source.map.fields)
            std::reverse(output.begin() + offset, output.begin() + offset + field.width);
    }
    auto targetContext = context;
    targetContext.sourceEndian = targetEndian;
    const auto target = analyze(output, targetContext);
    bool verified = target.report.complete && target.map.fixed == source.map.fixed
        && target.map.pointers == source.map.pointers && target.map.fields.size() == source.map.fields.size();
    for (const auto& [offset, field] : source.map.fields) {
        const auto found = target.map.fields.find(offset);
        verified &= found != target.map.fields.end() && found->second == Field{field.width, targetEndian};
        for (std::uint8_t i = 0; i < field.width; ++i)
            verified &= bytes[offset + i] == output[offset + (context.sourceEndian == targetEndian ? i : field.width - 1U - i)];
    }
    for (const auto& [offset, length] : source.map.fixed)
        verified &= std::equal(bytes.begin() + offset, bytes.begin() + offset + length, output.begin() + offset);
    if (!verified) {
        result.inspection.complete = result.inspection.valid = false;
        result.inspection.diagnostics.push_back({Code::VerificationFailed, NinjaEndianSeverity::Error,
            {0U, bytes.size()}, "Explicit target-endian inspection or raw field verification failed."});
        return result;
    }
    result.status = context.sourceEndian == targetEndian ? NinjaEndianStatus::AlreadyTarget : NinjaEndianStatus::Converted;
    result.bytes = std::move(output);
    return result;
}
} // namespace spice::modeling
