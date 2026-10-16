#pragma once

#include "MldDocumentImporter.h"

namespace spice::mld {

template <typename Id>
struct MldContainerEditResult {
    std::optional<Id> id{};
    std::vector<MldDocumentDiagnostic> diagnostics{};
    [[nodiscard]] bool ok() const noexcept { return id.has_value(); }
};

struct MldObjectPackage {
    MldObjectPayload payload{};
    std::optional<MldTextureList> textureList{};
    std::vector<MldTexture> textures{};
};

// Edits entry assignments. Appending or replacing always creates a new asset
// identity; other entries keep their selected resource and dependencies.
class MldContainerEditor {
public:
    [[nodiscard]] static MldContainerEditResult<MldEntryId> insertEntry(
        MldDocument& document, MldEntry entry, std::size_t position);
    [[nodiscard]] static MldContainerEditResult<MldEntryId> removeEntry(
        MldDocument& document, MldEntryId entry);
    [[nodiscard]] static MldContainerEditResult<MldEntryId> moveEntry(
        MldDocument& document, MldEntryId entry, std::size_t position);

    [[nodiscard]] static std::optional<MldObjectPackage> packageObject(
        const MldDocument& document, MldObjectId object);
    [[nodiscard]] static MldContainerEditResult<MldObjectId> appendObject(
        MldDocument& document, MldEntryId entry, MldObjectPackage package);
    [[nodiscard]] static MldContainerEditResult<MldObjectId> replaceObject(
        MldDocument& document, MldEntryId entry, std::size_t slot, MldObjectPackage package);
    [[nodiscard]] static MldContainerEditResult<MldMotionId> appendMotion(
        MldDocument& document, MldEntryId entry, MldMotionPayload payload);
    [[nodiscard]] static MldContainerEditResult<MldMotionId> replaceMotion(
        MldDocument& document, MldEntryId entry, std::size_t slot, MldMotionPayload payload);
    [[nodiscard]] static MldContainerEditResult<MldGroundId> appendGround(
        MldDocument& document, MldEntryId entry, MldGroundResource resource);
    [[nodiscard]] static MldContainerEditResult<MldGroundId> replaceGround(
        MldDocument& document, MldEntryId entry, std::size_t slot, MldGroundResource resource);
};

} // namespace spice::mld
