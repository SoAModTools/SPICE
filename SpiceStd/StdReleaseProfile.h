#pragma once

#include "../SpiceRoot/Binary/Endian.h"
#include <optional>

namespace spice::stdfile
{

// Caller supplied executable identity. Neither compression nor byte order
// identifies a region; profiles are evidence in receipts, not document locale.
enum class StdReleaseProfile
{
    GameCubeUS,
    GameCubeEU,
    GameCubeJP,
    DreamcastUS,
    DreamcastEU,
    DreamcastJP,
    DreamcastEUDebugOriginal,
};

[[nodiscard]] inline bool isGameCube(StdReleaseProfile profile) noexcept
{
    return profile == StdReleaseProfile::GameCubeUS || profile == StdReleaseProfile::GameCubeEU ||
           profile == StdReleaseProfile::GameCubeJP;
}
[[nodiscard]] inline bool isValid(StdReleaseProfile profile) noexcept
{
    return static_cast<unsigned>(profile) <= static_cast<unsigned>(StdReleaseProfile::DreamcastEUDebugOriginal);
}
[[nodiscard]] inline spice::root::Endian byteOrderFor(StdReleaseProfile profile) noexcept
{
    return isGameCube(profile) ? spice::root::Endian::Big : spice::root::Endian::Little;
}
[[nodiscard]] inline const char *toString(StdReleaseProfile profile) noexcept
{
    switch (profile)
    {
    case StdReleaseProfile::GameCubeUS:
        return "gamecube-us";
    case StdReleaseProfile::GameCubeEU:
        return "gamecube-eu";
    case StdReleaseProfile::GameCubeJP:
        return "gamecube-jp";
    case StdReleaseProfile::DreamcastUS:
        return "dreamcast-us";
    case StdReleaseProfile::DreamcastEU:
        return "dreamcast-eu";
    case StdReleaseProfile::DreamcastJP:
        return "dreamcast-jp";
    case StdReleaseProfile::DreamcastEUDebugOriginal:
        return "dreamcast-eu-debug-original";
    }
    return "invalid";
}
} // namespace spice::stdfile
