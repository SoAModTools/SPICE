#include "MldDocumentValidator.h"
#include "Internal/MldDocumentReceiptState.h"

#include <algorithm>
#include <set>
#include <limits>
#include <type_traits>

namespace spice::mld {
namespace {

void error(MldDocumentValidationResult& result, std::string message) {
    result.diagnostics.push_back({ MldDiagnosticSeverity::Error, std::move(message) });
}

template <typename Collection>
void validateIds(const Collection& values, const char* label, MldDocumentValidationResult& result) {
    std::set<std::uint64_t> ids{};
    for (const auto& value : values) {
        if (!value.id || !ids.insert(value.id.value).second) {
            error(result, std::string(label) + " contains a zero or duplicate stable ID.");
            return;
        }
    }
}

template <typename Id, typename Collection>
[[nodiscard]] bool contains(const Collection& values, const Id id) {
    return std::any_of(values.begin(), values.end(), [&](const auto& value) { return value.id == id; });
}

} // namespace

MldDocumentValidationResult MldDocumentValidator::validate(
    const MldDocument& document,
    const MldWriteTarget& target,
    const MldImportReceipt* receipt) {
    MldDocumentValidationResult result{};
    if (target.platform == MldPlatform::Dreamcast && target.wrapper != MldWrapper::Raw) {
        error(result, "Dreamcast MLD output must be raw.");
    }
    validateIds(document.entries, "Entry collection", result);
    validateIds(document.objects, "Object collection", result);
    validateIds(document.motions, "Motion collection", result);
    validateIds(document.grounds, "Ground collection", result);
    validateIds(document.textureLists, "Texture-list collection", result);
    validateIds(document.textureArchives, "Texture-archive collection", result);
    validateIds(document.opaqueMembers, "Opaque-member collection", result);

    if (document.textureArchives.size() > 1U)
        error(result, "Native MLD output has one texture archive; combine document archives explicitly before writing.");
    std::set<std::uint64_t> textureIds{};
    for (const auto& archive : document.textureArchives) for (const auto& texture : archive.textures) {
        if (!texture.id || !textureIds.insert(texture.id.value).second)
            error(result, "Textures contain a zero or duplicate stable ID.");
        if (texture.name.size() > 32U || std::any_of(texture.name.begin(), texture.name.end(), [](unsigned char ch) { return ch < 32U || ch > 126U; }))
            error(result, "Texture archive name must fit a 32-byte ASCII field.");
    }
    for (const auto& [id, options] : target.textureOverrides)
        if (!textureIds.contains(id.value)) error(result, "Texture preparation override refers to a missing texture.");
    for (const auto& list : document.textureLists) {
        if (!list.complete) error(result, "An incomplete imported texture list cannot be encoded as a complete list.");
        if (list.names.size() > std::numeric_limits<std::uint32_t>::max())
            error(result, "A texture-list count exceeds the native 32-bit field.");
        for (const auto& name : list.names)
            if (std::any_of(name.begin(), name.end(), [](unsigned char ch) { return ch < 32U || ch > 126U; }))
                error(result, "Texture-list names must be ASCII without embedded nulls.");
    }
    for (const auto& object : document.objects)
        if (object.textureList && !contains(document.textureLists, *object.textureList))
            error(result, "An object refers to a missing texture-list resource.");

    std::set<std::uint64_t> motionVariantIds{};
    for (const auto& motion : document.motions) {
        const auto* decoded = std::get_if<MldDecodedMotion>(&motion.payload);
        if (decoded == nullptr) continue;
        if (decoded->variants.empty()) error(result, "A decoded motion must contain at least one variant.");
        for (const auto& variant : decoded->variants) {
            if (!variant.id || !motionVariantIds.insert(variant.id.value).second)
                error(result, "Motion variants contain a zero or duplicate stable ID.");
            if (!variant.document) error(result, "A decoded motion variant has no motion document.");
        }
    }

    for (const auto& entry : document.entries) {
        if (entry.functionName.size() > 20U || std::any_of(entry.functionName.begin(), entry.functionName.end(), [](const unsigned char value) {
                return value < 0x20U || value > 0x7EU;
            })) error(result, "An entry function name is not representable as a 20-byte ASCII field.");
        for (const auto& id : entry.objectSlots) if (id.has_value() && !contains(document.objects, *id))
            error(result, "An entry refers to a missing object resource.");
        for (const auto& id : entry.motionSlots) if (id.has_value() && !contains(document.motions, *id))
            error(result, "An entry refers to a missing motion resource.");
        for (const auto& id : entry.groundSlots) if (id.has_value() && !contains(document.grounds, *id))
            error(result, "An entry refers to a missing ground resource.");
        if (entry.textureList.has_value() && !contains(document.textureLists, *entry.textureList))
            error(result, "An entry refers to a missing texture-list resource.");
    }

    std::set<std::pair<std::size_t, std::uint64_t>> layoutIds{};
    for (const auto& item : document.layout) {
        std::visit([&](const auto id) {
            using Id = std::decay_t<decltype(id)>;
            bool exists = false;
            if constexpr (std::is_same_v<Id, MldEntryId>) exists = contains(document.entries, id);
            else if constexpr (std::is_same_v<Id, MldObjectId>) exists = contains(document.objects, id);
            else if constexpr (std::is_same_v<Id, MldMotionId>) exists = contains(document.motions, id);
            else if constexpr (std::is_same_v<Id, MldGroundId>) exists = contains(document.grounds, id);
            else if constexpr (std::is_same_v<Id, MldTextureListId>) exists = contains(document.textureLists, id);
            else if constexpr (std::is_same_v<Id, MldTextureArchiveId>) exists = contains(document.textureArchives, id);
            else if constexpr (std::is_same_v<Id, MldOpaqueMemberId>) exists = contains(document.opaqueMembers, id);
            if (!exists) error(result, "The top-level layout contains a dangling resource ID.");
            if (!layoutIds.emplace(item.index(), id.value).second)
                error(result, "The top-level layout contains a duplicate resource ID.");
        }, item);
    }
    const auto expectedLayoutSize = document.entries.size() + document.objects.size() + document.motions.size()
        + document.grounds.size() + document.textureLists.size() + document.textureArchives.size()
        + document.opaqueMembers.size();
    if (document.layout.size() != expectedLayoutSize)
        error(result, "The top-level layout must contain every resource exactly once.");

    if (document.hasOpaqueContent() && target.layout != MldContainerLayout::Rebuild
        && (receipt == nullptr || !receipt->state_)) {
        error(result, "Preserving opaque MLD content requires the matching import receipt; explicit Rebuild copies opaque bytes with diagnostics.");
    }
    if (document.hasOpaqueContent() && target.layout != MldContainerLayout::Rebuild
        && receipt != nullptr && receipt->platform != target.platform) {
        result.diagnostics.push_back({MldDiagnosticSeverity::Warning,
            "Opaque MLD bytes are retained across platform preparation; unknown byte order and embedded references are not repaired."});
    }
    if (receipt != nullptr && receipt->state_) {
        const auto& state = *receipt->state_;
        if (target.layout == MldContainerLayout::Automatic)
            for (std::size_t i = 0; i < state.entryOrder.size(); ++i) {
                if (!contains(document.entries, state.entryOrder[i])) continue;
                const auto& source = state.encodingSkeleton.entries[i].entry;
                for (const auto& list : {source.groundLinks, source.paramList2, source.functionParameters,
                    source.objectAddresses, source.groundAddresses, source.motionAddresses})
                    if (list && !list->valid)
                        error(result, "An invalid source list cannot be rewritten implicitly; explicit Rebuild emits the current semantic values with diagnostics.");
            }
        if (document.sourceIdentity.token_ != state.token
            || receipt->sourceSha256 != state.sourceHash || receipt->sourceSize != state.sourceSize
            || receipt->decodedSize != state.decodedSize || receipt->platform != state.platform
            || receipt->wrapper != state.wrapper || receipt->endian != state.endian)
            error(result, "The import receipt does not match this document's source identity.");
    }
    result.readiness = std::any_of(result.diagnostics.begin(), result.diagnostics.end(), [](const auto& d) {
        return d.severity == MldDiagnosticSeverity::Error;
    }) ? MldWriteReadiness::Invalid : MldWriteReadiness::Ready;
    return result;
}

} // namespace spice::mld
