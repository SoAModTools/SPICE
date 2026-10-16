#include "MldContainerEditor.h"

#include <algorithm>
#include <map>
#include <set>

namespace spice::mld {
namespace {

template <typename Id>
MldContainerEditResult<Id> failure(const char* message) {
    return { .diagnostics = {{ MldDiagnosticSeverity::Error, message }} };
}

auto findEntry(MldDocument& document, const MldEntryId id) {
    return std::find_if(document.entries.begin(), document.entries.end(),
        [&](const auto& entry) { return entry.id == id; });
}

void positionEntryLayout(MldDocument& document, const MldEntryId id, const std::size_t position) {
    std::erase(document.layout, MldLayoutItem{id});
    auto before = document.layout.end();
    if (position + 1U < document.entries.size()) {
        const auto next = document.entries[position + 1U].id;
        before = std::find(document.layout.begin(), document.layout.end(), MldLayoutItem{next});
    }
    document.layout.insert(before, id);
}

MldContainerEditResult<MldObjectId> putObject(MldDocument& document, const MldEntryId entryId,
    const std::optional<std::size_t> slot, MldObjectPackage package) {
    auto entry = findEntry(document, entryId);
    if (entry == document.entries.end() || (slot && *slot >= entry->objectSlots.size()))
        return failure<MldObjectId>("Object assignment requires an existing entry and, for replacement, an existing slot.");
    MldContainerEditResult<MldObjectId> result{};
    MldObjectResource object{ .id = document.allocateObjectId(), .payload = std::move(package.payload) };
    std::map<std::string, std::size_t> incomingCounts;
    std::set<std::string> existingNames, usedNames;
    for (const auto& archive : document.textureArchives)
        for (const auto& texture : archive.textures) existingNames.insert(texture.name);
    usedNames = existingNames;
    for (const auto& texture : package.textures) {
        ++incomingCounts[texture.name];
        usedNames.insert(texture.name);
    }
    for (auto& texture : package.textures) {
        if (incomingCounts.at(texture.name) > 1U) {
            result.diagnostics.push_back({ MldDiagnosticSeverity::Warning,
                "Imported package contains duplicate image names; its name-based bindings remain ambiguous." });
        } else if (existingNames.contains(texture.name) && package.textureList) {
            std::string name;
            for (std::uint64_t index = 1U;; ++index) {
                const auto suffix = "_mld" + std::to_string(index);
                name = texture.name.substr(0U, 32U - suffix.size()) + suffix;
                if (!usedNames.contains(name)) break;
            }
            usedNames.insert(name);
            for (auto& slot : package.textureList->names) if (slot == texture.name) slot = name;
            result.diagnostics.push_back({ MldDiagnosticSeverity::Warning,
                "Imported texture '" + texture.name + "' was renamed to '" + name + "' to keep its model binding independent." });
            texture.name = std::move(name);
        } else if (existingNames.contains(texture.name)) {
            result.diagnostics.push_back({ MldDiagnosticSeverity::Warning,
                "Imported image name collides and has no explicit model list to remap; both images are retained and name resolution may be ambiguous." });
        }
    }
    if (package.textureList) {
        package.textureList->id = document.allocateTextureListId();
        object.textureList = package.textureList->id;
        document.layout.push_back(package.textureList->id);
        document.textureLists.push_back(std::move(*package.textureList));
    }
    if (!package.textures.empty()) {
        if (document.textureArchives.empty()) {
            const auto id = document.allocateTextureArchiveId();
            document.textureArchives.push_back({ .id = id });
            document.layout.push_back(id);
        }
        auto& archive = document.textureArchives.front();
        for (auto& texture : package.textures) {
            texture.id = document.allocateTextureId();
            archive.textures.push_back(std::move(texture));
        }
    }
    result.id = object.id;
    if (slot) entry->objectSlots[*slot] = object.id;
    else entry->objectSlots.push_back(object.id);
    document.layout.push_back(object.id);
    document.objects.push_back(std::move(object));
    return result;
}

MldContainerEditResult<MldMotionId> putMotion(MldDocument& document, const MldEntryId entryId,
    const std::optional<std::size_t> slot, MldMotionPayload payload) {
    auto entry = findEntry(document, entryId);
    if (entry == document.entries.end() || (slot && *slot >= entry->motionSlots.size()))
        return failure<MldMotionId>("Motion assignment requires an existing entry and, for replacement, an existing slot.");
    if (auto* decoded = std::get_if<MldDecodedMotion>(&payload)) {
        auto next = document.allocateMotionVariantId().value;
        for (auto& variant : decoded->variants) variant.id = MldMotionVariantId{next++};
    }
    const auto id = document.allocateMotionId();
    if (slot) entry->motionSlots[*slot] = id;
    else entry->motionSlots.push_back(id);
    document.layout.push_back(id);
    document.motions.push_back({ id, std::move(payload) });
    return { .id = id };
}

MldContainerEditResult<MldGroundId> putGround(MldDocument& document, const MldEntryId entryId,
    const std::optional<std::size_t> slot, MldGroundResource resource) {
    auto entry = findEntry(document, entryId);
    if (entry == document.entries.end() || (slot && *slot >= entry->groundSlots.size()))
        return failure<MldGroundId>("Ground assignment requires an existing entry and, for replacement, an existing slot.");
    resource.id = document.allocateGroundId();
    const auto id = resource.id;
    if (slot) entry->groundSlots[*slot] = id;
    else entry->groundSlots.push_back(id);
    document.layout.push_back(id);
    document.grounds.push_back(std::move(resource));
    return { .id = id };
}

} // namespace

MldContainerEditResult<MldEntryId> MldContainerEditor::insertEntry(MldDocument& document,
    MldEntry entry, const std::size_t position) {
    if (position > document.entries.size()) return failure<MldEntryId>("Entry insertion position is out of bounds.");
    entry.id = document.allocateEntryId();
    const auto id = entry.id;
    document.entries.insert(document.entries.begin() + position, std::move(entry));
    positionEntryLayout(document, id, position);
    return { .id = id };
}

MldContainerEditResult<MldEntryId> MldContainerEditor::removeEntry(MldDocument& document, const MldEntryId id) {
    const auto entry = findEntry(document, id);
    if (entry == document.entries.end()) return failure<MldEntryId>("Entry does not exist.");
    document.retainIds();
    document.entries.erase(entry);
    std::erase(document.layout, MldLayoutItem{id});
    return { .id = id };
}

MldContainerEditResult<MldEntryId> MldContainerEditor::moveEntry(MldDocument& document,
    const MldEntryId id, const std::size_t position) {
    const auto entry = findEntry(document, id);
    if (entry == document.entries.end() || position >= document.entries.size())
        return failure<MldEntryId>("Entry move requires an existing entry and a valid final position.");
    auto value = std::move(*entry);
    document.entries.erase(entry);
    document.entries.insert(document.entries.begin() + position, std::move(value));
    positionEntryLayout(document, id, position);
    return { .id = id };
}

std::optional<MldObjectPackage> MldContainerEditor::packageObject(const MldDocument& document, const MldObjectId id) {
    const auto object = std::find_if(document.objects.begin(), document.objects.end(), [&](const auto& item) { return item.id == id; });
    if (object == document.objects.end()) return std::nullopt;
    MldObjectPackage package{ .payload = object->payload };
    if (object->textureList) {
        const auto list = std::find_if(document.textureLists.begin(), document.textureLists.end(),
            [&](const auto& item) { return item.id == *object->textureList; });
        if (list == document.textureLists.end()) return std::nullopt;
        package.textureList = *list;
        for (const auto& archive : document.textureArchives)
            for (const auto& texture : archive.textures)
                if (std::find(list->names.begin(), list->names.end(), texture.name) != list->names.end())
                    package.textures.push_back(texture);
    }
    return package;
}

MldContainerEditResult<MldObjectId> MldContainerEditor::appendObject(MldDocument& d, MldEntryId e, MldObjectPackage p) {
    return putObject(d, e, std::nullopt, std::move(p));
}
MldContainerEditResult<MldObjectId> MldContainerEditor::replaceObject(MldDocument& d, MldEntryId e, std::size_t s, MldObjectPackage p) {
    return putObject(d, e, s, std::move(p));
}
MldContainerEditResult<MldMotionId> MldContainerEditor::appendMotion(MldDocument& d, MldEntryId e, MldMotionPayload p) {
    return putMotion(d, e, std::nullopt, std::move(p));
}
MldContainerEditResult<MldMotionId> MldContainerEditor::replaceMotion(MldDocument& d, MldEntryId e, std::size_t s, MldMotionPayload p) {
    return putMotion(d, e, s, std::move(p));
}
MldContainerEditResult<MldGroundId> MldContainerEditor::appendGround(MldDocument& d, MldEntryId e, MldGroundResource r) {
    return putGround(d, e, std::nullopt, std::move(r));
}
MldContainerEditResult<MldGroundId> MldContainerEditor::replaceGround(MldDocument& d, MldEntryId e, std::size_t s, MldGroundResource r) {
    return putGround(d, e, s, std::move(r));
}

} // namespace spice::mld
