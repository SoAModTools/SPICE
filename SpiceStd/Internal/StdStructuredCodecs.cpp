#include "StdStructuredCodecSupport.h"
#include "StdStructuredPartitions.h"

namespace spice::stdfile::detail
{
std::optional<StdEntryPayloadContent> parseStructured1(std::uint32_t, const spice::root::EndianReader &, std::size_t,
                                                       std::optional<StdReleaseProfile>);
std::optional<std::vector<std::uint8_t>> encodeStructured1(const StdEntryPayloadContent &, spice::root::Endian);
std::optional<StructuredPayloadInfo> infoStructured1(const StdEntryPayloadContent &, std::optional<StdReleaseProfile>);
bool jsonStructured1(std::ostream &, const StdEntryPayloadContent &);
std::optional<StdEntryPayloadContent> parseStructured2(std::uint32_t, const spice::root::EndianReader &, std::size_t,
                                                       std::optional<StdReleaseProfile>);
std::optional<std::vector<std::uint8_t>> encodeStructured2(const StdEntryPayloadContent &, spice::root::Endian);
std::optional<StructuredPayloadInfo> infoStructured2(const StdEntryPayloadContent &, std::optional<StdReleaseProfile>);
bool jsonStructured2(std::ostream &, const StdEntryPayloadContent &);
std::optional<StdEntryPayloadContent> parseStructured3(std::uint32_t, const spice::root::EndianReader &, std::size_t,
                                                       std::optional<StdReleaseProfile>);
std::optional<std::vector<std::uint8_t>> encodeStructured3(const StdEntryPayloadContent &, spice::root::Endian);
std::optional<StructuredPayloadInfo> infoStructured3(const StdEntryPayloadContent &, std::optional<StdReleaseProfile>);
bool jsonStructured3(std::ostream &, const StdEntryPayloadContent &);
std::optional<StdEntryPayloadContent> parseStructured4(std::uint32_t, const spice::root::EndianReader &, std::size_t,
                                                       std::optional<StdReleaseProfile>);
std::optional<std::vector<std::uint8_t>> encodeStructured4(const StdEntryPayloadContent &, spice::root::Endian);
std::optional<StructuredPayloadInfo> infoStructured4(const StdEntryPayloadContent &, std::optional<StdReleaseProfile>);
bool jsonStructured4(std::ostream &, const StdEntryPayloadContent &);
std::optional<StdEntryPayloadContent> parseStructured5(std::uint32_t, const spice::root::EndianReader &, std::size_t,
                                                       std::optional<StdReleaseProfile>);
std::optional<std::vector<std::uint8_t>> encodeStructured5(const StdEntryPayloadContent &, spice::root::Endian);
std::optional<StructuredPayloadInfo> infoStructured5(const StdEntryPayloadContent &, std::optional<StdReleaseProfile>);
bool jsonStructured5(std::ostream &, const StdEntryPayloadContent &);
std::optional<StdEntryPayloadContent> parseStructured6(std::uint32_t, const spice::root::EndianReader &, std::size_t,
                                                       std::optional<StdReleaseProfile>);
std::optional<std::vector<std::uint8_t>> encodeStructured6(const StdEntryPayloadContent &, spice::root::Endian);
std::optional<StructuredPayloadInfo> infoStructured6(const StdEntryPayloadContent &, std::optional<StdReleaseProfile>);
bool jsonStructured6(std::ostream &, const StdEntryPayloadContent &);
std::optional<StdEntryPayloadContent> parseStructuredPayload(std::uint32_t key, const spice::root::EndianReader &r,
                                                             std::size_t offset,
                                                             std::optional<StdReleaseProfile> profile)
{
    if (key >= 0x30000U && key <= 0x30018U)
        return parseStructured1(key, r, offset, profile);
    if (key >= 0x30019U && key <= 0x3002bU)
        return parseStructured2(key, r, offset, profile);
    if (key >= 0x3002cU && key <= 0x3003fU)
        return parseStructured3(key, r, offset, profile);
    if (key >= 0x30040U && key <= 0x30051U)
        return parseStructured4(key, r, offset, profile);
    if (key >= 0x30052U && key <= 0x50007U)
        return parseStructured5(key, r, offset, profile);
    if (key >= 0x50008U && key <= 0x50012U)
        return parseStructured6(key, r, offset, profile);
    return std::nullopt;
}
std::optional<std::vector<std::uint8_t>> encodeStructuredPayload(const StdEntryPayloadContent &content,
                                                                 spice::root::Endian endian)
{
    if (auto value = encodeStructured1(content, endian))
        return value;
    if (auto value = encodeStructured2(content, endian))
        return value;
    if (auto value = encodeStructured3(content, endian))
        return value;
    if (auto value = encodeStructured4(content, endian))
        return value;
    if (auto value = encodeStructured5(content, endian))
        return value;
    if (auto value = encodeStructured6(content, endian))
        return value;
    return std::nullopt;
}
std::optional<StructuredPayloadInfo> structuredPayloadInfo(const StdEntryPayloadContent &content,
                                                           std::optional<StdReleaseProfile> profile)
{
    if (auto value = infoStructured1(content, profile))
        return value;
    if (auto value = infoStructured2(content, profile))
        return value;
    if (auto value = infoStructured3(content, profile))
        return value;
    if (auto value = infoStructured4(content, profile))
        return value;
    if (auto value = infoStructured5(content, profile))
        return value;
    if (auto value = infoStructured6(content, profile))
        return value;
    return std::nullopt;
}
bool writeStructuredPayloadJson(std::ostream &out, const StdEntryPayloadContent &content)
{
    return jsonStructured1(out, content) || jsonStructured2(out, content) || jsonStructured3(out, content) ||
           jsonStructured4(out, content) || jsonStructured5(out, content) || jsonStructured6(out, content);
}
} // namespace spice::stdfile::detail
