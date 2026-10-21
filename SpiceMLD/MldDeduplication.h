#pragma once

#include "MldDocument.h"

namespace spice::mld {

// Output-only optimization. Source document identities and assignments are never changed.
// Enabling any category requests fresh container assembly, even with an import receipt.
struct MldDeduplicationOptions {
    bool objects{};
    bool motions{};
    bool textureLists{};
    // Removes equivalent archive records and remaps known entry/model list names.
    bool textures{};
    [[nodiscard]] bool enabled() const noexcept {
        return objects || motions || textureLists || textures;
    }
};

template <typename Id>
struct MldPackagingAlias {
    Id resource{};
    Id representative{};
    // Redundant encoded payload only; excludes container records, alignment and compression.
    std::uint64_t payloadBytes{};
};

struct MldDeduplicationReport {
    std::vector<MldPackagingAlias<MldObjectId>> objects{};
    std::vector<MldPackagingAlias<MldMotionId>> motions{};
    std::vector<MldPackagingAlias<MldTextureListId>> textureLists{};
    std::vector<MldPackagingAlias<MldTextureId>> textures{};
};

} // namespace spice::mld
