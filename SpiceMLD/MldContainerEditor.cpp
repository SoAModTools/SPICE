#include "MldContainerEditor.h"
#include "MldDocumentValidator.h"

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
    MldObjectResource object{ .id = document.allocateObjectId(), .payload = std::move(package.payload),
        .nativeSource = std::move(package.nativeSource), .wrapperEndian = package.wrapperEndian };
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

MldEntryPackageResult MldContainerEditor::packageEntry(const MldDocument& document, const MldEntryId id) {
    MldEntryPackageResult result;
    MldEntryPackage package;
    auto& contents = package.contents_;
    const auto entry = std::find_if(document.entries.begin(), document.entries.end(),
        [&](const auto& item) { return item.id == id; });
    const auto fail = [&](std::string message) {
        result.diagnostics.push_back({ MldDiagnosticSeverity::Error, std::move(message) });
    };
    if (entry == document.entries.end()) { fail("Entry does not exist."); return result; }
    if (std::count_if(document.entries.begin(), document.entries.end(), [&](const auto& item) { return item.id == id; }) != 1) {
        fail("Entry identity is ambiguous."); return result;
    }
    if (!entry->sourceListsComplete) {
        fail("Entry has incomplete source lists; explicitly repair their values before packaging.");
        return result;
    }
    contents.entries.push_back(*entry);
    contents.layout.push_back(id);
    const auto collect = [&](const auto& slots, const auto& source, auto& destination) {
        for (const auto slot : slots) {
            if (!slot) continue;
            if (std::any_of(destination.begin(), destination.end(), [&](const auto& item) { return item.id == *slot; })) continue;
            const auto count = std::count_if(source.begin(), source.end(), [&](const auto& item) { return item.id == *slot; });
            if (count != 1) { fail("Entry package has a missing or ambiguous resource identity."); continue; }
            const auto found = std::find_if(source.begin(), source.end(), [&](const auto& item) { return item.id == *slot; });
            destination.push_back(*found);
            contents.layout.push_back(*slot);
        }
    };
    collect(entry->objectSlots, document.objects, contents.objects);
    collect(entry->motionSlots, document.motions, contents.motions);
    collect(entry->groundSlots, document.grounds, contents.grounds);
    std::vector<std::optional<MldTextureListId>> lists{entry->textureList};
    for (const auto& object : contents.objects) lists.push_back(object.textureList);
    collect(lists, document.textureLists, contents.textureLists);
    std::set<std::string> names;
    for (const auto& list : contents.textureLists) for (const auto& name : list.names) names.insert(name);
    MldTextureArchive images{ .id = MldTextureArchiveId{1U} };
    for (const auto& name : names) {
        const MldTexture* found = nullptr;
        std::size_t count = 0;
        for (const auto& archive : document.textureArchives) for (const auto& image : archive.textures)
            if (image.name == name) { found = &image; ++count; }
        if (count != 1U) { fail("Entry texture dependency '" + name + "' is missing or ambiguous."); continue; }
        if (found->encodedBytes.empty()) { fail("Entry texture dependency '" + name + "' has no encoded bytes."); continue; }
        images.textures.push_back(*found);
    }
    if (!images.textures.empty()) {
        contents.layout.push_back(images.id);
        contents.textureArchives.push_back(std::move(images));
    }
    const auto validation = MldDocumentValidator::validate(contents,
        { MldPlatform::GameCube, MldWrapper::Raw, MldContainerLayout::Rebuild, MldNativeWriteMode::Preserve });
    result.diagnostics.insert(result.diagnostics.end(), validation.diagnostics.begin(), validation.diagnostics.end());
    if (std::any_of(result.diagnostics.begin(), result.diagnostics.end(), [](const auto& diagnostic) {
        return diagnostic.severity == MldDiagnosticSeverity::Error;
    })) return result;
    if (contents.hasOpaqueContent() || std::any_of(contents.objects.begin(), contents.objects.end(), [](const auto& object) {
        return object.nativeSource && !object.nativeSource->opaqueAttachments.empty();
    }) || std::any_of(entry->nativeOpaqueBytes.begin(), entry->nativeOpaqueBytes.end(), [](auto byte) { return byte != 0U; }))
        result.diagnostics.push_back({ MldDiagnosticSeverity::Warning,
            "Entry package retains owned opaque content; unknown references and dependencies cannot be inferred." });
    if (!entry->groundLinks.empty() || !entry->functionParameters.empty() || !entry->parameterList2.empty())
        result.diagnostics.push_back({ MldDiagnosticSeverity::Warning,
            "Entry parameters and ground links are retained as values; external relationships are not inferred or remapped." });
    result.package = std::move(package);
    return result;
}

MldContainerEditResult<MldEntryId> MldContainerEditor::importEntry(MldDocument& document,
    const MldEntryPackage& package, const std::size_t position, const MldEntryImportOptions& options) {
    if (position > document.entries.size() || package.contents_.entries.size() != 1U)
        return failure<MldEntryId>("Entry import requires one packaged entry and a valid insertion position.");
    // Revalidate the dependency closure before staging any destination changes.
    const auto checked = packageEntry(package.contents_, package.contents_.entries.front().id);
    if (!checked.ok()) return { .diagnostics = checked.diagnostics };
    const auto& source = checked.package->contents_;
    MldDocument staged = document;
    MldContainerEditResult<MldEntryId> result{ .diagnostics = checked.diagnostics };
    auto entry = source.entries.front();
    if (options.entryId) entry.entryId = *options.entryId;
    if (options.tableId) entry.tableId = *options.tableId;
    for (const auto& existing : document.entries) {
        if (existing.entryId == entry.entryId)
            result.diagnostics.push_back({ MldDiagnosticSeverity::Warning, "Imported native entry identifier collides; its value is preserved." });
        if (existing.tableId == entry.tableId)
            result.diagnostics.push_back({ MldDiagnosticSeverity::Warning, "Imported native table identifier collides; its value is preserved." });
    }
    std::set<std::string> usedNames;
    for (const auto& archive : staged.textureArchives) for (const auto& texture : archive.textures) usedNames.insert(texture.name);
    for (const auto& list : staged.textureLists) for (const auto& name : list.names) usedNames.insert(name);
    auto incomingLists = source.textureLists;
    if (!source.textureArchives.empty()) {
        auto incomingImages = source.textureArchives.front().textures;
        auto reserved = usedNames;
        for (const auto& image : incomingImages) reserved.insert(image.name);
        for (auto& image : incomingImages) if (usedNames.contains(image.name)) {
            std::string name;
            for (std::uint64_t index = 1U;; ++index) {
                const auto suffix = "_mld" + std::to_string(index);
                name = image.name.substr(0U, 32U - suffix.size()) + suffix;
                if (!reserved.contains(name)) break;
            }
            reserved.insert(name);
            for (auto& list : incomingLists) for (auto& slot : list.names) if (slot == image.name) slot = name;
            result.diagnostics.push_back({ MldDiagnosticSeverity::Warning,
                "Imported texture '" + image.name + "' was renamed to '" + name + "' across its entry and model bindings." });
            image.name = std::move(name);
        }
        if (staged.textureArchives.empty()) {
            const auto id = staged.allocateTextureArchiveId();
            staged.textureArchives.push_back({ .id = id });
            staged.layout.push_back(id);
        }
        for (auto& image : incomingImages) {
            image.id = staged.allocateTextureId();
            staged.textureArchives.front().textures.push_back(std::move(image));
        }
    }
    std::map<MldTextureListId, MldTextureListId> listIds;
    for (auto list : incomingLists) {
        const auto oldId = list.id;
        list.id = staged.allocateTextureListId();
        listIds.emplace(oldId, list.id);
        staged.layout.push_back(list.id);
        staged.textureLists.push_back(std::move(list));
    }
    const auto remapList = [&](auto& id) { if (id) id = listIds.at(*id); };
    remapList(entry.textureList);
    std::map<MldObjectId, MldObjectId> objectIds;
    for (auto object : source.objects) {
        const auto oldId = object.id;
        object.id = staged.allocateObjectId();
        objectIds.emplace(oldId, object.id);
        remapList(object.textureList);
        staged.layout.push_back(object.id);
        staged.objects.push_back(std::move(object));
    }
    std::map<MldMotionId, MldMotionId> motionIds;
    for (auto motion : source.motions) {
        const auto oldId = motion.id;
        motion.id = staged.allocateMotionId();
        motionIds.emplace(oldId, motion.id);
        if (auto* decoded = std::get_if<MldDecodedMotion>(&motion.payload)) {
            auto next = staged.allocateMotionVariantId().value;
            for (auto& variant : decoded->variants) variant.id = MldMotionVariantId{next++};
        }
        staged.layout.push_back(motion.id);
        staged.motions.push_back(std::move(motion));
    }
    std::map<MldGroundId, MldGroundId> groundIds;
    for (auto ground : source.grounds) {
        const auto oldId = ground.id;
        ground.id = staged.allocateGroundId();
        groundIds.emplace(oldId, ground.id);
        staged.layout.push_back(ground.id);
        staged.grounds.push_back(std::move(ground));
    }
    const auto remapSlots = [](auto& slots, const auto& ids) { for (auto& slot : slots) if (slot) slot = ids.at(*slot); };
    remapSlots(entry.objectSlots, objectIds);
    remapSlots(entry.motionSlots, motionIds);
    remapSlots(entry.groundSlots, groundIds);
    result.id = insertEntry(staged, std::move(entry), position).id;
    const auto validation = MldDocumentValidator::validate(staged,
        { MldPlatform::GameCube, MldWrapper::Raw, MldContainerLayout::Rebuild, MldNativeWriteMode::Preserve });
    result.diagnostics.insert(result.diagnostics.end(), validation.diagnostics.begin(), validation.diagnostics.end());
    if (!validation.ok()) { result.id.reset(); return result; }
    document = std::move(staged);
    return result;
}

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
    MldObjectPackage package{ .payload = object->payload,
        .nativeSource = object->nativeSource, .wrapperEndian = object->wrapperEndian };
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
