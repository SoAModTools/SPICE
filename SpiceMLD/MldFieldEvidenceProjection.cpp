#include "MldFieldEvidenceProjection.h"

#include "Internal/MldDocumentReceiptState.h"
#include "Internal/MldSha256.h"

#include <bit>
#include <map>
#include <set>

namespace spice::mld {
namespace detail {

// Encode the editable view only. No pointers, padding or retained mesh copies.
std::array<std::uint8_t, 32U> groundBindingHash(const MldGroundResource& ground) {
    std::vector<std::uint8_t> bytes;
    const auto word = [&](std::uint64_t value) {
        for (unsigned i = 0; i < 8; ++i) bytes.push_back(static_cast<std::uint8_t>(value >> (8 * i)));
    };
    const auto real = [&](float value) { word(std::bit_cast<std::uint32_t>(value)); };
    const auto vec = [&](const model::Vec3& v) { real(v.x); real(v.y); real(v.z); };
    const auto blob = [&](const auto& data) {
        word(data.size());
        bytes.insert(bytes.end(), data.begin(), data.end());
    };
    const auto indices = [&](const auto& data) {
        word(data.size());
        for (const auto index : data) word(index);
    };
    const auto mesh = [&](const model::MeshData& data) {
        word(data.vertices.size());
        for (const auto& vertex : data.vertices) {
            vec(vertex.position);
            vec(vertex.normal);
            word(vertex.hasNormal);
            real(vertex.u);
            real(vertex.v);
            word(vertex.diffuseColor.has_value());
            if (const auto& c = vertex.diffuseColor) {
                word(c->r); word(c->g); word(c->b); word(c->a);
            }
            word(vertex.rawUserAttributesU32.has_value());
            if (vertex.rawUserAttributesU32) word(*vertex.rawUserAttributesU32);
        }
        indices(data.indices);
        word(data.triangleMetadata.size());
        for (const auto& triangle : data.triangleMetadata)
            for (auto flag : triangle.rawU16) word(flag);
    };
    word(static_cast<unsigned>(ground.kind));
    word(ground.payload.index());
    if (const auto* grid = std::get_if<MldGrndDocument>(&ground.payload)) {
        blob(grid->outerHeaderOpaque);
        blob(grid->innerHeaderOpaque);
        real(grid->gridOriginX); real(grid->gridOriginZ);
        word(grid->gridX); word(grid->gridZ);
        word(grid->cellSizeX); word(grid->cellSizeZ);
        mesh(grid->mesh);
        word(grid->cells.size());
        for (const auto& cell : grid->cells) indices(cell.triangleIndices);
    } else if (const auto* tree = std::get_if<MldGobjDocument>(&ground.payload)) {
        blob(tree->outerHeaderOpaque);
        indices(tree->rootNodes);
        word(tree->nodes.size());
        for (const auto& node : tree->nodes) {
            blob(node.nodeOpaque); blob(node.attachPrefixOpaque);
            word(node.lookupTag.has_value()); word(node.lookupTag.value_or(0));
            word(node.vertexHeaderWord0); word(node.vertexHeaderWord1);
            const auto& t = node.transform;
            vec(t.position); vec(t.rotationRaw); vec(t.scale);
            real(t.rotation.x); real(t.rotation.y); real(t.rotation.z); real(t.rotation.w);
            word(node.parentNode.has_value()); word(node.parentNode.value_or(0));
            indices(node.childNodes);
            mesh(node.mesh);
        }
    } else {
        blob(std::get<MldOpaquePayload>(ground.payload).bytes);
    }
    return sha256(bytes);
}

} // namespace detail

namespace {

bool validIdentities(const MldDocument& doc) {
    const auto unique = [](const auto& resources) {
        std::set<std::uint64_t> ids;
        for (const auto& resource : resources)
            if (!resource.id || !ids.insert(resource.id.value).second) return false;
        return true;
    };
    if (!unique(doc.entries) || !unique(doc.objects) || !unique(doc.motions) || !unique(doc.grounds) ||
        !unique(doc.textureLists) || !unique(doc.textureArchives) || !unique(doc.opaqueMembers)) return false;
    const auto hasInvalidSlot = [](const auto& values) {
        for (const auto& id : values)
            if (id && !*id) return true;
        return false;
    };
    for (const auto& entry : doc.entries)
        if (hasInvalidSlot(entry.groundSlots) || hasInvalidSlot(entry.objectSlots) ||
            hasInvalidSlot(entry.motionSlots)) return false;
    std::set<MldMotionVariantId> variants;
    for (const auto& motion : doc.motions)
        if (const auto* decoded = std::get_if<MldDecodedMotion>(&motion.payload))
            for (const auto& variant : decoded->variants)
                if (!variant.id || !variants.insert(variant.id).second) return false;
    std::set<MldTextureId> textures;
    for (const auto& archive : doc.textureArchives)
        for (const auto& texture : archive.textures)
            if (!texture.id || !textures.insert(texture.id).second) return false;
    return true;
}

void observe(MldFieldListEvidence& out, const std::shared_ptr<model::U32List>& list, bool stale) {
    if (!list) return;
    out.pointer = list->pointer;
    out.declaredCount = list->declaredCount;
    out.words = list->valid ? list->values : list->validatedPrefix;
    out.stale = stale;
    using Raw = model::U32ListStatus;
    using Status = MldFieldListStatus;
    switch (list->status) {
    case Raw::Absent: out.status = Status::Absent; break;
    case Raw::Present: out.status = out.words.empty() ? Status::PresentEmpty : Status::PresentNonempty; break;
    case Raw::PointerOutOfBounds: out.status = Status::PointerOutOfBounds; break;
    case Raw::TruncatedCount: out.status = Status::TruncatedCount; break;
    case Raw::ExcessiveCount: out.status = Status::ExcessiveCount; break;
    case Raw::TruncatedValues: out.status = Status::TruncatedValues; break;
    case Raw::Unqualified: break;
    }
}

void qualify(MldFieldEntryEvidence& out, const MldEntry& current, const detail::MldImportState& state, std::size_t row) {
    const auto& source = state.encodingSkeleton.entries[row].entry;
    const auto& original = state.slotsByRow[row];
    out.sourceOrdinal = source.tableIndex;
    out.sourceEntryId = source.entryId;
    out.sourceTableId = source.tblId;
    out.moved = out.currentOrdinal != source.tableIndex;
    out.contentChanged = detail::entryBindingHash(current) != state.entryHashes[row];
    const auto& then = original.presence;
    const auto& now = current.presentEmptyLists;
    const auto slotsFor = [](auto& target, const auto& raw, const auto& saved, const auto& edited, bool changed) {
        observe(target, raw, changed || edited != saved);
        target.sourceSlots = saved;
        target.sourceSlots.resize(target.words.size());
    };
    slotsFor(out.groundSlots, source.groundAddresses, original.grounds, current.groundSlots, then.groundSlots != now.groundSlots);
    slotsFor(out.motionSlots, source.motionAddresses, original.motions, current.motionSlots, then.motionSlots != now.motionSlots);
    slotsFor(out.objectSlots, source.objectAddresses, original.objects, current.objectSlots, then.objectSlots != now.objectSlots);
    const auto values = [](auto& target, const auto& raw, const auto& edited, bool changed) {
        observe(target, raw, changed || (raw && edited != raw->values));
    };
    values(out.groundLinks, source.groundLinks, current.groundLinks, then.groundLinks != now.groundLinks);
    values(out.functionParameters, source.functionParameters, current.functionParameters, then.functionParameters != now.functionParameters);
    values(out.parameterList2, source.paramList2, current.parameterList2, then.parameterList2 != now.parameterList2);
}

} // namespace

MldFieldEvidenceProjection MldFieldEvidenceProjector::project(const MldDocument& document, const MldImportReceipt& receipt) {
    if (!validIdentities(document)) return {.bindingStatus = MldSourceBindingStatus::InvalidIdentity};
    MldFieldEvidenceProjection out;
    const auto& state = receipt.state_;
    std::map<MldEntryId, std::size_t> rows;
    if (state) {
        if (document.sourceIdentity.token_ != state->token || receipt.sourceSha256 != state->sourceHash ||
            receipt.sourceSize != state->sourceSize || receipt.decodedSize != state->decodedSize ||
            receipt.platform != state->platform || receipt.wrapper != state->wrapper || receipt.endian != state->endian)
            return {.bindingStatus = MldSourceBindingStatus::ReceiptMismatch};
        out.bindingStatus = MldSourceBindingStatus::Matched;
        for (std::size_t i = 0; i < state->entryOrder.size(); ++i) rows.emplace(state->entryOrder[i], i);
    }
    out.entries.reserve(document.entries.size());
    for (const auto& entry : document.entries) {
        MldFieldEntryEvidence evidence{entry.id, out.entries.size()};
        if (const auto row = rows.find(entry.id); row != rows.end()) qualify(evidence, entry, *state, row->second);
        out.entries.push_back(std::move(evidence));
    }
    out.grounds.reserve(document.grounds.size());
    for (const auto& ground : document.grounds) {
        auto& evidence = out.grounds.emplace_back();
        evidence.id = ground.id;
        if (!state) continue;
        if (const auto found = state->grounds.find(ground.id); found != state->grounds.end()) {
            evidence = found->second.evidence;
            evidence.stale = detail::groundBindingHash(ground) != found->second.hash;
        }
    }
    return out;
}

} // namespace spice::mld
