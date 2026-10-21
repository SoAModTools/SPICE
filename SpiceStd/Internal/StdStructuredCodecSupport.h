#pragma once

#include "../../SpiceRoot/Binary/EndianWriter.h"
#include "StdStructuredCodecs.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <limits>
#include <tuple>
#include <type_traits>

namespace spice::stdfile::detail
{
enum class ProfileFieldPolicy
{
    Common,
    Cleanup,
    FpCleanup,
    UnsignedByteOnDc,
    SignedByteOnDc
};
enum class HalfwordRepresentation
{
    Raw,
    Unsigned,
    Signed,
    Byte
};
inline HalfwordRepresentation representation(ProfileFieldPolicy policy, std::optional<StdReleaseProfile> p)
{
    if (!p || !isValid(*p))
        return HalfwordRepresentation::Raw;
    if (policy == ProfileFieldPolicy::Cleanup)
        return *p == StdReleaseProfile::DreamcastJP ? HalfwordRepresentation::Raw : HalfwordRepresentation::Unsigned;
    if (policy == ProfileFieldPolicy::FpCleanup)
        return *p == StdReleaseProfile::DreamcastUS || *p == StdReleaseProfile::DreamcastEU
                   ? HalfwordRepresentation::Unsigned
                   : HalfwordRepresentation::Raw;
    if (policy == ProfileFieldPolicy::UnsignedByteOnDc || policy == ProfileFieldPolicy::SignedByteOnDc)
        return !isGameCube(*p)                                ? HalfwordRepresentation::Byte
               : policy == ProfileFieldPolicy::SignedByteOnDc ? HalfwordRepresentation::Signed
                                                              : HalfwordRepresentation::Unsigned;
    return HalfwordRepresentation::Raw;
}

template <typename T> struct ArrayTraits
{
    static constexpr bool value = false;
};
template <typename T, std::size_t N> struct ArrayTraits<std::array<T, N>>
{
    static constexpr bool value = true;
};
template <typename T> struct PreservedTraits
{
    static constexpr bool value = false;
};
template <std::size_t N> struct PreservedTraits<StdPreservedBytes<N>>
{
    static constexpr bool value = true;
};

template <typename T> constexpr std::size_t wireSize()
{
    if constexpr (ArrayTraits<T>::value)
        return std::tuple_size_v<T> * wireSize<typename T::value_type>();
    else if constexpr (PreservedTraits<T>::value)
        return std::tuple_size_v<decltype(T::bytes)>;
    else if constexpr (std::is_same_v<T, StdProfiledHalfword>)
        return 2U;
    else if constexpr (std::is_same_v<T, StdPointLightWave>)
        return 12U;
    else if constexpr (std::is_same_v<T, StdPointLightRamp>)
        return 8U;
    else if constexpr (std::is_same_v<T, StdSelectorDurationEntry> || std::is_same_v<T, StdModelTimelineEntry>)
        return 4U;
    else
        return sizeof(T);
}

template <typename T>
void readValue(T &v, const spice::root::EndianReader &r, std::size_t o, std::optional<StdReleaseProfile> profile = {},
               ProfileFieldPolicy policy = ProfileFieldPolicy::Common)
{
    if constexpr (ArrayTraits<T>::value)
    {
        for (auto &item : v)
        {
            readValue(item, r, o, profile, policy);
            o += wireSize<typename T::value_type>();
        }
    }
    else if constexpr (PreservedTraits<T>::value)
    {
        std::copy_n(r.bytes().begin() + o, v.bytes.size(), v.bytes.begin());
    }
    else if constexpr (std::is_same_v<T, StdProfiledHalfword>)
    {
        switch (representation(policy, profile))
        {
        case HalfwordRepresentation::Unsigned:
            v.value = r.read_u16(o);
            break;
        case HalfwordRepresentation::Signed:
            v.value = r.read_i16(o);
            break;
        case HalfwordRepresentation::Byte:
            v.value = StdByteWithPreservedTail{r.read_u8(o), r.read_u8(o + 1)};
            break;
        default:
            v.value = StdPreservedBytes<2U>{{r.read_u8(o), r.read_u8(o + 1)}};
            break;
        }
    }
    else if constexpr (std::is_same_v<T, StdFloat32>)
        v.bits = r.read_u32(o);
    else if constexpr (std::is_same_v<T, StdSelectorDurationEntry>)
    {
        v.selectorValue = r.read_i16(o);
        v.durationTicks = r.read_i16(o + 2);
    }
    else if constexpr (std::is_same_v<T, StdModelTimelineEntry>)
    {
        v.modelIndex = r.read_i16(o);
        v.durationTicks = r.read_i16(o + 2);
    }
    else if constexpr (std::is_same_v<T, StdPointLightWave>)
    {
        v = {r.read_i16(o), r.read_i16(o + 2), StdFloat32{r.read_u32(o + 4)}, r.read_i16(o + 8), r.read_i16(o + 10)};
    }
    else if constexpr (std::is_same_v<T, StdPointLightRamp>)
        v = {StdFloat32{r.read_u32(o)}, r.read_i16(o + 4), r.read_i16(o + 6)};
    else if constexpr (std::is_same_v<T, std::uint8_t>)
        v = r.read_u8(o);
    else if constexpr (std::is_same_v<T, std::int8_t>)
        v = r.read_i8(o);
    else if constexpr (std::is_same_v<T, std::uint16_t>)
        v = r.read_u16(o);
    else if constexpr (std::is_same_v<T, std::int16_t>)
        v = r.read_i16(o);
    else if constexpr (std::is_same_v<T, std::uint32_t>)
        v = r.read_u32(o);
    else if constexpr (std::is_same_v<T, std::int32_t>)
        v = r.read_i32(o);
    else
        static_assert(sizeof(T) == 0, "Missing STD field reader");
}
template <typename T> void writeValue(spice::root::EndianWriter &w, const T &v)
{
    if constexpr (ArrayTraits<T>::value)
        for (const auto &i : v)
            writeValue(w, i);
    else if constexpr (PreservedTraits<T>::value)
        w.write_bytes(v.bytes);
    else if constexpr (std::is_same_v<T, StdProfiledHalfword>)
        std::visit([&](const auto &i) { writeValue(w, i); }, v.value);
    else if constexpr (std::is_same_v<T, StdByteWithPreservedTail>)
    {
        w.write_u8(v.value);
        w.write_u8(v.preservedTail);
    }
    else if constexpr (std::is_same_v<T, StdFloat32>)
        w.write_u32(v.bits);
    else if constexpr (std::is_same_v<T, StdSelectorDurationEntry>)
    {
        w.write_i16(v.selectorValue);
        w.write_i16(v.durationTicks);
    }
    else if constexpr (std::is_same_v<T, StdModelTimelineEntry>)
    {
        w.write_i16(v.modelIndex);
        w.write_i16(v.durationTicks);
    }
    else if constexpr (std::is_same_v<T, StdPointLightWave>)
    {
        w.write_i16(v.startFrame);
        w.write_i16(v.endFrame);
        writeValue(w, v.amplitude);
        w.write_i16(v.phaseStep);
        w.write_i16(v.phaseBase);
    }
    else if constexpr (std::is_same_v<T, StdPointLightRamp>)
    {
        writeValue(w, v.slope);
        w.write_i16(v.startFrame);
        w.write_i16(v.endFrame);
    }
    else if constexpr (std::is_same_v<T, std::uint8_t>)
        w.write_u8(v);
    else if constexpr (std::is_same_v<T, std::int8_t>)
        w.write_i8(v);
    else if constexpr (std::is_same_v<T, std::uint16_t>)
        w.write_u16(v);
    else if constexpr (std::is_same_v<T, std::int16_t>)
        w.write_i16(v);
    else if constexpr (std::is_same_v<T, std::uint32_t>)
        w.write_u32(v);
    else if constexpr (std::is_same_v<T, std::int32_t>)
        w.write_i32(v);
    else
        static_assert(sizeof(T) == 0, "Missing STD field writer");
}
inline bool validProfileField(const StdProfiledHalfword &v, std::optional<StdReleaseProfile> p,
                              ProfileFieldPolicy policy)
{
    const auto expected = representation(policy, p);
    return (expected == HalfwordRepresentation::Raw && v.value.index() == 0) ||
           (expected == HalfwordRepresentation::Byte && v.value.index() == 1) ||
           (expected == HalfwordRepresentation::Signed && v.value.index() == 2) ||
           (expected == HalfwordRepresentation::Unsigned && v.value.index() == 3);
}
template <typename Range> void jsonHex(std::ostream &out, const Range &bytes)
{
    constexpr char hex[] = "0123456789abcdef";
    out << '"';
    for (auto byte : bytes)
        out << hex[byte >> 4] << hex[byte & 15];
    out << '"';
}
template <typename T> void jsonValue(std::ostream &out, const T &v)
{
    if constexpr (ArrayTraits<T>::value)
    {
        out << '[';
        bool first = true;
        for (const auto &i : v)
        {
            if (!first)
                out << ',';
            first = false;
            jsonValue(out, i);
        }
        out << ']';
    }
    else if constexpr (PreservedTraits<T>::value)
    {
        out << "{\"bytesHex\":";
        jsonHex(out, v.bytes);
        out << '}';
    }
    else if constexpr (std::is_same_v<T, StdProfiledHalfword>)
    {
        constexpr const char *names[] = {"preserved", "byte-with-preserved-tail", "s16", "u16"};
        out << "{\"representation\":\"" << names[v.value.index()] << "\",\"value\":";
        std::visit([&](const auto &i) { jsonValue(out, i); }, v.value);
        out << '}';
    }
    else if constexpr (std::is_same_v<T, StdByteWithPreservedTail>)
        out << "{\"value\":" << +v.value << ",\"preservedTail\":" << +v.preservedTail << '}';
    else if constexpr (std::is_same_v<T, StdFloat32>)
    {
        out << "{\"bits\":" << v.bits << ",\"value\":";
        if (std::isfinite(v.value()))
            out << std::setprecision(std::numeric_limits<float>::max_digits10) << v.value();
        else if (std::isnan(v.value()))
            out << "\"nan\"";
        else
            out << (v.value() < 0 ? "\"-infinity\"" : "\"infinity\"");
        out << '}';
    }
    else if constexpr (std::is_same_v<T, StdSelectorDurationEntry>)
        out << "{\"selectorValue\":" << v.selectorValue << ",\"durationTicks\":" << v.durationTicks << '}';
    else if constexpr (std::is_same_v<T, StdModelTimelineEntry>)
        out << "{\"modelIndex\":" << v.modelIndex << ",\"durationTicks\":" << v.durationTicks << '}';
    else if constexpr (std::is_same_v<T, StdPointLightWave>)
    {
        out << "{\"startFrame\":" << v.startFrame << ",\"endFrame\":" << v.endFrame << ",\"amplitude\":";
        jsonValue(out, v.amplitude);
        out << ",\"phaseStep\":" << v.phaseStep << ",\"phaseBase\":" << v.phaseBase << '}';
    }
    else if constexpr (std::is_same_v<T, StdPointLightRamp>)
    {
        out << "{\"slope\":";
        jsonValue(out, v.slope);
        out << ",\"startFrame\":" << v.startFrame << ",\"endFrame\":" << v.endFrame << '}';
    }
    else
        out << +v;
}
} // namespace spice::stdfile::detail
