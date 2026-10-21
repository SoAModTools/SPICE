#pragma once

#include "../../SpiceRoot/Binary/EndianReader.h"
#include "../StdDocument.h"
#include "../StdReleaseProfile.h"
#include <ostream>

namespace spice::stdfile::detail
{
struct StructuredPayloadInfo
{
    std::uint32_t key{};
    std::size_t size{};
    bool preservationOnly{}, profileSensitive{}, profileValid{true};
};
[[nodiscard]] std::optional<StructuredPayloadInfo> structuredPayloadInfo(const StdEntryPayloadContent &,
                                                                         std::optional<StdReleaseProfile> = {});
[[nodiscard]] std::optional<StdEntryPayloadContent> parseStructuredPayload(std::uint32_t,
                                                                           const spice::root::EndianReader &,
                                                                           std::size_t,
                                                                           std::optional<StdReleaseProfile>);
[[nodiscard]] std::optional<std::vector<std::uint8_t>> encodeStructuredPayload(const StdEntryPayloadContent &,
                                                                               spice::root::Endian);
bool writeStructuredPayloadJson(std::ostream &, const StdEntryPayloadContent &);
} // namespace spice::stdfile::detail
