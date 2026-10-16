#include "MldDocument.h"

#include <algorithm>

namespace spice::mld {
namespace {

template <typename Id, typename Collection>
[[nodiscard]] Id nextId(const Collection& collection, std::uint64_t highest) noexcept {
    for (const auto& item : collection) highest = std::max(highest, item.id.value);
    return Id{ highest + 1U };
}

} // namespace

MldEntryId MldDocument::allocateEntryId() const noexcept { return nextId<MldEntryId>(entries, retainedIds_[0]); }
MldObjectId MldDocument::allocateObjectId() const noexcept { return nextId<MldObjectId>(objects, retainedIds_[1]); }
MldMotionId MldDocument::allocateMotionId() const noexcept { return nextId<MldMotionId>(motions, retainedIds_[2]); }
MldMotionVariantId MldDocument::allocateMotionVariantId() const noexcept {
    std::uint64_t maximum = retainedIds_[3];
    for (const auto& motion : motions) {
        const auto* decoded = std::get_if<MldDecodedMotion>(&motion.payload);
        if (decoded == nullptr) continue;
        for (const auto& variant : decoded->variants) maximum = std::max(maximum, variant.id.value);
    }
    return MldMotionVariantId{ maximum + 1U };
}
MldGroundId MldDocument::allocateGroundId() const noexcept { return nextId<MldGroundId>(grounds, retainedIds_[4]); }
MldTextureListId MldDocument::allocateTextureListId() const noexcept { return nextId<MldTextureListId>(textureLists, retainedIds_[5]); }
MldTextureId MldDocument::allocateTextureId() const noexcept {
    std::uint64_t maximum = retainedIds_[6];
    for (const auto& archive : textureArchives)
        for (const auto& texture : archive.textures) maximum = std::max(maximum, texture.id.value);
    return MldTextureId{ maximum + 1U };
}
MldTextureArchiveId MldDocument::allocateTextureArchiveId() const noexcept { return nextId<MldTextureArchiveId>(textureArchives, retainedIds_[7]); }
MldOpaqueMemberId MldDocument::allocateOpaqueMemberId() const noexcept { return nextId<MldOpaqueMemberId>(opaqueMembers, retainedIds_[8]); }

void MldDocument::retainIds() noexcept {
    retainedIds_ = { allocateEntryId().value - 1U, allocateObjectId().value - 1U,
        allocateMotionId().value - 1U, allocateMotionVariantId().value - 1U,
        allocateGroundId().value - 1U, allocateTextureListId().value - 1U,
        allocateTextureId().value - 1U, allocateTextureArchiveId().value - 1U,
        allocateOpaqueMemberId().value - 1U };
}

bool MldDocument::hasOpaqueContent() const noexcept {
    if (!opaqueMembers.empty()) return true;
    if (std::any_of(objects.begin(), objects.end(), [](const auto& item) {
            return std::holds_alternative<MldOpaquePayload>(item.payload);
        })) return true;
    if (std::any_of(motions.begin(), motions.end(), [](const auto& item) {
            return std::holds_alternative<MldOpaquePayload>(item.payload);
        })) return true;
    return std::any_of(grounds.begin(), grounds.end(), [](const auto& item) {
        return std::holds_alternative<MldOpaquePayload>(item.payload);
    });
}

} // namespace spice::mld
