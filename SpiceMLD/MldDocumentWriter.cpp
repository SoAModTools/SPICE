#include "MldDocumentWriter.h"

#include "Export/MldFileWriter.h"
#include "Internal/MldDocumentReceiptState.h"
#include "Internal/MldGroundDocumentConversion.h"
#include "Internal/MldResourceEncoding.h"
#include "Internal/MldNativeAssetLayout.h"
#include "../SpiceModeling/NinjaEndianConverter.h"
#include "../SpiceModeling/NinjaTextureListCodec.h"
#include "../SpicePvm/Decoding/PvrDecoder.h"
#include "../SpicePvm/Parsing/PvmParser.h"
#include "../SpiceRoot/Binary/EndianWriter.h"
#include "../SpiceRoot/Binary/EndianReader.h"

#include <algorithm>
#include <array>
#include <bit>
#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <type_traits>
#include <unordered_map>

namespace spice::mld {
namespace {

template <typename Id>
[[nodiscard]] std::unordered_map<std::uint64_t, std::uint32_t> addresses(
    const std::vector<MldReceiptLayoutItem>& layout) {
    std::unordered_map<std::uint64_t, std::uint32_t> result{};
    for (const auto& item : layout) if (const auto* id = std::get_if<Id>(&item.item))
        result.emplace(id->value, static_cast<std::uint32_t>(item.encodedReference));
    return result;
}

template <typename Id>
[[nodiscard]] std::vector<std::uint32_t> encodeSlots(
    const std::vector<std::optional<Id>>& slots,
    const std::unordered_map<std::uint64_t, std::uint32_t>& addressById) {
    std::vector<std::uint32_t> result{};
    result.reserve(slots.size());
    for (const auto& slot : slots) {
        if (!slot.has_value()) result.push_back(0U);
        else if (const auto found = addressById.find(slot->value); found != addressById.end()) result.push_back(found->second);
        else result.push_back(0U);
    }
    return result;
}

void assignList(const std::shared_ptr<model::U32List>& list, std::vector<std::uint32_t> values) {
    if (list) list->values = std::move(values);
}

void copyAt(std::vector<std::uint8_t>& destination, const std::size_t offset,
    const std::span<const std::uint8_t> source) {
    if (offset > destination.size() || source.size() > destination.size() - offset) return;
    std::copy(source.begin(), source.end(), destination.begin() + static_cast<std::ptrdiff_t>(offset));
}

void writeU32(std::vector<std::uint8_t>& bytes, const std::size_t offset,
    const std::uint32_t value, const spice::root::Endian endian) {
    if (offset > bytes.size() || 4U > bytes.size() - offset) return;
    spice::root::EndianSpanWriter(bytes, endian).write_u32_at(offset, value);
}

[[nodiscard]] std::uint32_t appendAligned(std::vector<std::uint8_t>& bytes,
    const std::span<const std::uint8_t> source, const std::size_t alignment = 4U) {
    const auto aligned = (bytes.size() + alignment - 1U) & ~(alignment - 1U);
    if (aligned > std::numeric_limits<std::uint32_t>::max()
        || source.size() > std::numeric_limits<std::uint32_t>::max() - aligned)
        return std::numeric_limits<std::uint32_t>::max();
    bytes.resize(aligned, 0U);
    const auto offset = static_cast<std::uint32_t>(aligned);
    bytes.insert(bytes.end(), source.begin(), source.end());
    return offset;
}

[[nodiscard]] std::optional<std::vector<std::uint8_t>> buildTextureList(
    const MldTextureList& list, const spice::root::Endian targetEndian) {
    std::vector<modeling::NinjaTextureListRecord> records;
    for (std::size_t i = 0; i < list.names.size(); ++i)
        records.push_back({list.names[i], i < list.nativeRecordWords.size()
            ? list.nativeRecordWords[i] : std::array<std::uint32_t, 2U>{}});
    const auto encoded = modeling::NinjaTextureListCodec::encode(records, targetEndian);
    if (!encoded.ok()) return std::nullopt;
    return encoded.bytes;
}

// Entry handlers receive a counted NJS texture list with MLD-absolute
// pointers. Model wrappers receive tagged, payload-relative Ninja chunks.
[[nodiscard]] std::optional<std::vector<std::uint8_t>> buildEntryTextureList(
    const MldTextureList& list, const spice::root::Endian endian, const std::size_t address) {
    const auto chunk = buildTextureList(list, endian);
    if (!chunk) return std::nullopt;
    const auto size = spice::root::EndianReader(*chunk, endian).read_u32(4U);
    if (address > std::numeric_limits<std::uint32_t>::max()
        || size > std::numeric_limits<std::uint32_t>::max() - address) return std::nullopt;
    std::vector<std::uint8_t> bytes(chunk->begin() + 8U, chunk->begin() + 8U + size);
    writeU32(bytes, 0U, static_cast<std::uint32_t>(address + 8U), endian);
    for (std::size_t slot = 0U; slot < list.names.size(); ++slot) {
        const auto offset = 8U + slot * 12U;
        const auto relative = spice::root::EndianReader(bytes, endian).read_u32(offset);
        writeU32(bytes, offset, static_cast<std::uint32_t>(address + relative), endian);
    }
    return bytes;
}

template <typename Value, typename Id>
[[nodiscard]] const Value* findById(const std::vector<Value>& values, const Id id) {
    const auto found = std::find_if(values.begin(), values.end(), [&](const auto& value) { return value.id == id; });
    return found == values.end() ? nullptr : &*found;
}

struct EncodedObject {
    std::vector<std::uint8_t> bytes{};
    std::optional<std::uint32_t> textureOffset{};
    bool movedOpaqueAttachments{};
    bool shareable{};
};

// Hashes only select candidates. Every hit must pass complete byte and metadata comparison.
[[nodiscard]] std::uint64_t packageHash(const std::span<const std::uint8_t> bytes) {
    std::uint64_t hash = 14695981039346656037ULL;
    for (const auto byte : bytes) { hash ^= byte; hash *= 1099511628211ULL; }
    return hash;
}

template <typename Id>
using PackageCandidates = std::map<std::uint64_t, std::vector<Id>>;

template <typename Id, typename Equivalent>
[[nodiscard]] std::optional<Id> equivalentPackage(const std::span<const std::uint8_t> bytes,
    const PackageCandidates<Id>& candidates, Equivalent equivalent) {
    const auto found = candidates.find(packageHash(bytes));
    if (found != candidates.end())
        for (const auto id : found->second) if (equivalent(id)) return id;
    return std::nullopt;
}

[[nodiscard]] bool sameMotionInterpretations(const MldMotionResource& a, const MldMotionResource& b) {
    const auto* first = std::get_if<MldDecodedMotion>(&a.payload);
    const auto* second = std::get_if<MldDecodedMotion>(&b.payload);
    if (!first || !second || first->kind != second->kind) return false;
    const auto includes = [](const auto& left, const auto& right) {
        return std::all_of(right.variants.begin(), right.variants.end(), [&](const auto& variant) {
            return std::any_of(left.variants.begin(), left.variants.end(), [&](const auto& candidate) {
                return candidate.document->targetLayout() == variant.document->targetLayout()
                    && candidate.document->eulerWidth() == variant.document->eulerWidth();
            });
        });
    };
    // Order and duplicate semantic variants do not affect native interpretation.
    return includes(*first, *second) && includes(*second, *first);
}

[[nodiscard]] bool sameTexturePackage(const MldTexture& a, const MldTexture& b) {
    return a.encodedBytes == b.encodedBytes && a.encoding == b.encoding
        && a.hasGlobalIndex == b.hasGlobalIndex && a.globalIndex == b.globalIndex
        && a.pixelFormat == b.pixelFormat && a.dataFormat == b.dataFormat
        && a.width == b.width && a.height == b.height && a.hasMipmaps == b.hasMipmaps
        && a.hasInternalPalette == b.hasInternalPalette && a.paletteFormat == b.paletteFormat
        && a.nativeRecordWords == b.nativeRecordWords;
}

[[nodiscard]] bool completeTextureStorage(const MldTexture& texture) {
    if (texture.encoding == model::MldTextureEncoding::Gvr)
        return gvm::parsing::decodeGvrMipChain(texture.encodedBytes).valid;
    if (texture.encoding == model::MldTextureEncoding::Pvr) {
        const auto parsed = pvm::parsing::parsePvrTexture(texture.encodedBytes);
        return parsed.sourceRange.size == texture.encodedBytes.size()
            && pvm::decoding::decodePvrTexture(parsed).status == pvm::model::ParseStatus::Complete;
    }
    return false;
}

void consolidateTextures(MldDocument& document, const std::map<MldTextureId, MldTexture>& prepared,
    MldDeduplicationReport& report, std::vector<MldDocumentDiagnostic>& diagnostics) {
    std::map<std::string, std::size_t> nameCounts;
    for (const auto& archive : document.textureArchives)
        for (const auto& texture : archive.textures) ++nameCounts[texture.name];
    PackageCandidates<MldTextureId> candidates;
    std::map<std::string, std::string> names;
    std::set<MldTextureId> removed;
    std::size_t skipped = 0U;
    for (const auto& archive : document.textureArchives) for (const auto& source : archive.textures) {
        const auto& texture = prepared.at(source.id);
        // Native archives are sequential: arbitrary image-address aliases cannot be emitted.
        // Unknown tails/controls might carry a distinct dependency, even when byte-equal.
        const bool knownPrefix = texture.alignmentPrefixBytes.empty()
            || (texture.nativeRecordWords[1] == 0x80000000U
                && std::all_of(texture.alignmentPrefixBytes.begin(), texture.alignmentPrefixBytes.end(),
                    [](auto byte) { return byte == 0U; }));
        if (texture.name.empty() || nameCounts[texture.name] != 1U
            || !texture.trailingBlockBytes.empty() || !knownPrefix
            || (texture.nativeRecordWords[1] != 0U && texture.nativeRecordWords[1] != 0x80000000U)) {
            ++skipped;
            continue;
        }
        const auto representative = equivalentPackage(texture.encodedBytes, candidates, [&](auto id) {
            if (!sameTexturePackage(texture, prepared.at(id))) return false;
            if (completeTextureStorage(texture)) return true;
            ++skipped;
            return false;
        });
        if (representative) {
            names.emplace(texture.name, prepared.at(*representative).name);
            removed.insert(texture.id);
            report.textures.push_back({texture.id, *representative, texture.encodedBytes.size()});
        } else candidates[packageHash(texture.encodedBytes)].push_back(texture.id);
    }
    for (auto& list : document.textureLists) for (auto& name : list.names)
        if (const auto found = names.find(name); found != names.end()) name = found->second;
    for (auto& archive : document.textureArchives)
        std::erase_if(archive.textures, [&](const auto& texture) { return removed.contains(texture.id); });
    if (skipped) diagnostics.push_back({MldDiagnosticSeverity::Warning,
        "Texture deduplication left " + std::to_string(skipped)
        + " record(s) separate: names are empty/ambiguous, decoded image context is unavailable, or opaque attachments/controls are retained."});
    if (!removed.empty()) diagnostics.push_back({MldDiagnosticSeverity::Warning,
        "Texture deduplication remaps known entry/model list names and removes redundant sequential archive records; external name or archive-ordinal references are not inferred."});
}

// Endian detection uses the bounded unit and explicit inspections, never the
// containing MLD's platform. Endian-symmetric lengths require one valid physical
// interpretation; an ambiguous result is not evidence of source byte order.
[[nodiscard]] std::optional<std::vector<std::uint8_t>> prepareUnit(
    const std::span<const std::uint8_t> unit, const spice::root::Endian target,
    const std::vector<modeling::NinjaMotionInterpretation>& interpretations,
    std::vector<MldDocumentDiagnostic>& diagnostics, const std::string& label) {
    std::vector<modeling::NinjaEndianConversionResult> candidates;
    for (const auto order : {spice::root::Endian::Little, spice::root::Endian::Big}) {
        if (unit.size() < 8U) break;
        const auto size = spice::root::EndianReader(unit, order).read_u32(4U);
        if (size > unit.size() - 8U) continue;
        const auto end = std::size_t{8U} + size;
        if (end != unit.size()) {
            if (unit.size() - end < 8U || std::string(reinterpret_cast<const char*>(unit.data() + end), 4U) != "POF0") continue;
            if (spice::root::EndianReader(unit, order).read_u32(end + 4U) != unit.size() - end - 8U) continue;
        }
        modeling::NinjaEndianContext context(order);
        context.motionInterpretations = interpretations;
        candidates.push_back(modeling::NinjaEndianConverter::convert(unit, context, target));
    }
    const auto count = std::count_if(candidates.begin(), candidates.end(), [](const auto& candidate) { return candidate.ok(); });
    if (count == 1) {
        auto found = std::find_if(candidates.begin(), candidates.end(), [](const auto& candidate) { return candidate.ok(); });
        return std::move(found->bytes);
    }
    diagnostics.push_back({ MldDiagnosticSeverity::Error,
        label + (count > 1 ? ": native source byte order is ambiguous." : ": native target preparation failed.") });
    if (count == 0) for (const auto& candidate : candidates) for (const auto& diagnostic : candidate.inspection.diagnostics)
        diagnostics.push_back({ MldDiagnosticSeverity::Error, label + ": native range "
            + std::to_string(diagnostic.range.offset) + "+" + std::to_string(diagnostic.range.length)
            + ": " + diagnostic.description });
    return std::nullopt;
}

[[nodiscard]] bool prepareChunks(std::vector<std::uint8_t>& source,
    const model::MldNativeAssetSource& ownership, const spice::root::Endian target,
    const std::vector<modeling::NinjaMotionInterpretation>& interpretations,
    std::vector<MldDocumentDiagnostic>& diagnostics, const std::string& label) {
    if (!ownership.owned || ownership.owned->offset != 0U || ownership.owned->size != source.size()
        || ownership.chunks.empty()) {
        diagnostics.push_back({ MldDiagnosticSeverity::Error, label + ": complete native ownership is unresolved." });
        return false;
    }
    // All changes are confined to this local copy; a later failure emits none.
    for (const auto& chunk : ownership.chunks) {
        const auto end = chunk.pof0 ? chunk.pof0->end() : chunk.block.end();
        if (chunk.block.offset > source.size() || end < chunk.block.offset || end > source.size()) return false;
        const auto prepared = prepareUnit(std::span<const std::uint8_t>(source).subspan(
            static_cast<std::size_t>(chunk.block.offset), static_cast<std::size_t>(end - chunk.block.offset)),
            target, chunk.role == model::MldNativeChunkRole::Motion ? interpretations
                : std::vector<modeling::NinjaMotionInterpretation>{}, diagnostics, label + " " + chunk.tag);
        if (!prepared) return false;
        copyAt(source, static_cast<std::size_t>(chunk.block.offset), *prepared);
    }
    return true;
}

struct PreparedResources {
    std::map<MldObjectId, EncodedObject> objects;
    std::map<MldMotionId, std::vector<std::uint8_t>> motions;
    std::map<MldTextureId, MldTexture> textures;
    // Needed only when image consolidation remaps names and removes archive records.
    std::optional<MldDocument> packagingDocument;
};

[[nodiscard]] bool matchesNativeTextureList(const std::vector<std::uint8_t>& bytes,
    const std::size_t offset, const MldTextureList& list) {
    if (offset > bytes.size() || bytes.size() - offset < 16U) return false;
    const std::string tag(reinterpret_cast<const char*>(bytes.data() + offset), 4U);
    if (tag != "NJTL" && tag != "GJTL") return false;
    for (const auto endian : { spice::root::Endian::Little, spice::root::Endian::Big }) {
        const spice::root::EndianReader reader(bytes, endian);
        const auto size = reader.read_u32(offset + 4U);
        if (size < 8U || size > bytes.size() - offset - 8U) continue;
        const auto base = offset + 8U;
        const auto count = reader.read_u32(base + 4U);
        const auto relativeRecords = reader.read_u32(base);
        if (count != list.names.size() || relativeRecords > size || count > (size - relativeRecords) / 12U)
            continue;
        bool matches = true;
        for (std::size_t slot = 0; slot < count && matches; ++slot) {
            const auto record = base + relativeRecords + slot * 12U;
            const auto name = reader.read_u32(record);
            const auto words = slot < list.nativeRecordWords.size()
                ? list.nativeRecordWords[slot] : std::array<std::uint32_t, 2U>{};
            if (name >= size || reader.read_u32(record + 4U) != words[0]
                || reader.read_u32(record + 8U) != words[1]) { matches = false; break; }
            const auto begin = bytes.begin() + static_cast<std::ptrdiff_t>(base + name);
            const auto end = bytes.begin() + static_cast<std::ptrdiff_t>(base + size);
            const auto terminator = std::find(begin, end, 0U);
            matches = terminator != end && std::string(begin, terminator) == list.names[slot];
        }
        if (matches) return true;
    }
    return false;
}

[[nodiscard]] std::optional<EncodedObject> encodeObject(const MldObjectResource& object,
    const MldDocument& document, const spice::root::Endian endian, const MldNativeWriteMode mode,
    std::vector<MldDocumentDiagnostic>& diagnostics) {
    std::vector<std::uint8_t> source{};
    if (const auto* decoded = std::get_if<std::shared_ptr<const modeling::ModelDocument>>(&object.payload)) {
        if (!*decoded) return std::nullopt;
        const auto result = modeling::ModelDocumentCodec::encode(**decoded);
        if (!result.ok()) return std::nullopt;
        source = result.bytes;
    } else source = std::get<MldOpaquePayload>(object.payload).bytes;
    const auto modelTag = [&](std::size_t offset) {
        if (offset > source.size() || 4U > source.size() - offset) return false;
        const std::string tag(reinterpret_cast<const char*>(source.data() + offset), 4U);
        return tag == "NJCM" || tag == "NJBM" || tag == "GJCM" || tag == "GJBM";
    };
    std::size_t modelOffset = 0U;
    std::size_t end = source.size();
    std::uint32_t wrapperFlags = 0U;
    std::optional<spice::root::Endian> wrapperEndian{};
    bool recognized = modelTag(0U);
    if (!recognized && source.size() >= 16U) {
        for (const auto order : {object.wrapperEndian.value_or(endian), object.wrapperEndian.value_or(endian) == spice::root::Endian::Big
            ? spice::root::Endian::Little : spice::root::Endian::Big}) {
            const spice::root::EndianReader reader(source, order);
            const auto offset = reader.read_u32(0U);
            if (offset < 16U || !modelTag(offset)) continue;
            modelOffset = offset;
            const auto size = reader.read_u32(4U);
            if (size >= offset + 8U && size <= source.size()) end = size;
            wrapperFlags = reader.read_u32(12U);
            wrapperEndian = order;
            recognized = true;
            break;
        }
    }
    if (!recognized) {
        // A legacy extracted object may begin with a texture-list chunk rather
        // than an MLD wrapper. Walk complete prefix chunks; never scan geometry.
        std::size_t offset = 0U;
        while (offset + 8U <= source.size()) {
            if (modelTag(offset)) { modelOffset = offset; recognized = true; break; }
            const std::string tag(reinterpret_cast<const char*>(source.data() + offset), 4U);
            if (tag != "NJTL" && tag != "GJTL" && tag != "POF0") break;
            std::optional<std::uint32_t> size;
            for (const auto order : {spice::root::Endian::Little, spice::root::Endian::Big}) {
                const auto candidate = spice::root::EndianReader(source, order).read_u32(offset + 4U);
                if (candidate <= source.size() - offset - 8U) {
                    if (size && *size != candidate) { size.reset(); break; }
                    size = candidate;
                }
            }
            if (!size) break;
            offset += 8U + *size;
        }
    }
    if (!recognized) {
        if (mode == MldNativeWriteMode::MatchTarget) {
            diagnostics.push_back({ MldDiagnosticSeverity::Error, "Object has no recognized bounded Ninja encoding; use explicit preservation to retain opaque bytes." });
            return std::nullopt;
        }
        if (object.textureList) return std::nullopt;
        return EncodedObject{ std::move(source) };
    }
    const auto priorListOffset = wrapperEndian
        ? spice::root::EndianReader(source, *wrapperEndian).read_u32(8U) : 0U;
    std::optional<std::uint32_t> priorList;
    if (priorListOffset != 0U) priorList = priorListOffset;
    else if (!wrapperEndian && modelOffset != 0U) priorList = 0U;
    const auto ownership = detail::describeNativeAsset(source, {0U, source.size()}, false,
        static_cast<std::uint32_t>(modelOffset), priorList, wrapperEndian.has_value(), wrapperEndian.value_or(endian));
    if (mode == MldNativeWriteMode::MatchTarget
        && !prepareChunks(source, ownership, endian, {}, diagnostics, "Object " + std::to_string(object.id.value))) return std::nullopt;
    const bool shareable = mode == MldNativeWriteMode::MatchTarget && ownership.owned
        && ownership.owned->size == source.size();
    // A raw native model without an explicit texture dependency needs no new
    // wrapper. Retaining it also keeps no-edit output at its source extent.
    if (modelOffset == 0U && !object.textureList)
        return EncodedObject{ std::move(source), {}, !ownership.opaqueAttachments.empty(), shareable };
    // A bounded native wrapper owns its uninterpreted prefix/gaps/tail too.
    // Retain them when the requested binding already matches the encoded list;
    // rebuilding an unchanged wrapper would otherwise discard those bytes.
    if (wrapperEndian == endian && end == source.size()
        && spice::root::EndianReader(source, endian).read_u32(4U) == source.size()) {
        const auto listOffset = spice::root::EndianReader(source, endian).read_u32(8U);
        const auto* list = object.textureList ? findById(document.textureLists, *object.textureList) : nullptr;
        if ((!object.textureList && listOffset == 0U)
            || (list != nullptr && listOffset >= 16U && matchesNativeTextureList(source, listOffset, *list))) {
            return EncodedObject{ std::move(source), listOffset == 0U ? std::nullopt
                : std::optional<std::uint32_t>{listOffset}, !ownership.opaqueAttachments.empty(), shareable };
        }
    }
    EncodedObject result{ std::vector<std::uint8_t>(16U, 0U) };
    if (object.textureList) {
        const auto* list = findById(document.textureLists, *object.textureList);
        if (!list) return std::nullopt;
        auto encoded = buildTextureList(*list, endian);
        if (!encoded) return std::nullopt;
        // Chunk family follows the model, not the container byte order.
        (*encoded)[0] = source[modelOffset];
        result.textureOffset = 16U;
        result.bytes.insert(result.bytes.end(), encoded->begin(), encoded->end());
    }
    result.bytes.resize((result.bytes.size() + 3U) & ~std::size_t{3U}, 0U);
    auto newModelOffset = result.bytes.size();
    if (ownership.owned && ownership.owned->size == source.size()) {
        auto pieces = ownership.opaqueAttachments;
        for (const auto& chunk : ownership.chunks) if (chunk.role == model::MldNativeChunkRole::Model)
            pieces.push_back({ chunk.block.offset, (chunk.pof0 ? chunk.pof0->end() : chunk.block.end()) - chunk.block.offset });
        std::sort(pieces.begin(), pieces.end(), [](auto a, auto b) { return a.offset < b.offset; });
        for (const auto piece : pieces) {
            if (piece.offset == modelOffset) newModelOffset = result.bytes.size();
            if (piece.size > std::numeric_limits<std::uint32_t>::max() - result.bytes.size()) return std::nullopt;
            result.bytes.insert(result.bytes.end(), source.begin() + piece.offset, source.begin() + piece.end());
        }
        result.movedOpaqueAttachments = !ownership.opaqueAttachments.empty();
    } else {
        // Unresolved wrapper contents cannot be split safely. Keep its whole
        // body, including an old list or prefix that could not be classified.
        const auto copyOffset = wrapperEndian ? 16U : 0U;
        if (end - copyOffset > std::numeric_limits<std::uint32_t>::max() - newModelOffset) return std::nullopt;
        newModelOffset += modelOffset - copyOffset;
        result.bytes.insert(result.bytes.end(), source.begin() + copyOffset, source.begin() + end);
        result.movedOpaqueAttachments = true;
    }
    writeU32(result.bytes, 0U, static_cast<std::uint32_t>(newModelOffset), endian);
    writeU32(result.bytes, 4U, static_cast<std::uint32_t>(result.bytes.size()), endian);
    writeU32(result.bytes, 8U, result.textureOffset.value_or(0U), endian);
    writeU32(result.bytes, 12U, wrapperFlags, endian);
    result.shareable = shareable;
    return result;
}

[[nodiscard]] std::optional<std::vector<std::uint8_t>> encodeMotion(const MldMotionPayload& payload) {
    if (const auto* opaque = std::get_if<MldOpaquePayload>(&payload))
        return opaque->bytes.empty() ? std::nullopt : std::optional{opaque->bytes};
    const auto& decoded = std::get<MldDecodedMotion>(payload);
    std::optional<std::vector<std::uint8_t>> bytes;
    for (const auto& variant : decoded.variants) {
        if (!variant.document) return std::nullopt;
        const auto encoded = modeling::MotionDocumentCodec::encode(*variant.document);
        if (!encoded.ok() || encoded.bytes.empty() || (bytes && *bytes != encoded.bytes)) return std::nullopt;
        bytes = encoded.bytes;
    }
    return bytes;
}

[[nodiscard]] std::optional<PreparedResources> prepareResources(const MldDocument& sourceDocument,
    const MldWriteTarget& target, std::vector<MldDocumentDiagnostic>& diagnostics,
    std::vector<MldTexturePreparationReport>& textureReports, MldDeduplicationReport& deduplication) {
    PreparedResources prepared;
    const auto endian = target.platform == MldPlatform::Dreamcast ? spice::root::Endian::Little : spice::root::Endian::Big;
    // Compare target images after preparation, then apply output-only name remaps
    // before encoding model wrappers and their independent texture lists.
    for (const auto& archive : sourceDocument.textureArchives) for (const auto& texture : archive.textures) {
        const auto override = target.textureOverrides.find(texture.id);
        auto converted = MldTexturePreparer::prepare(texture, target.platform,
            override == target.textureOverrides.end() ? target.textureOptions : override->second);
        for (const auto& diagnostic : converted.diagnostics)
            diagnostics.push_back({diagnostic.severity, "Texture " + texture.name + " [" + diagnostic.code + "]: " + diagnostic.message});
        textureReports.push_back(std::move(converted.report));
        if (!converted.ok()) return std::nullopt;
        prepared.textures.emplace(texture.id, std::move(*converted.texture));
    }
    if (target.deduplication.textures) {
        prepared.packagingDocument = sourceDocument;
        consolidateTextures(*prepared.packagingDocument, prepared.textures, deduplication, diagnostics);
    }
    const auto& document = prepared.packagingDocument ? *prepared.packagingDocument : sourceDocument;
    std::set<MldObjectId> objects;
    std::set<MldMotionId> motions;
    for (const auto& entry : document.entries) {
        for (auto slot : entry.objectSlots) if (slot) objects.insert(*slot);
        for (auto slot : entry.motionSlots) if (slot) motions.insert(*slot);
    }
    if (target.nativeMode == MldNativeWriteMode::Preserve && (!objects.empty() || !motions.empty()))
        diagnostics.push_back({ MldDiagnosticSeverity::Warning,
            "Explicit native preservation retains source model/motion encoding; target platform selection does not convert those units." });
    for (const auto id : objects) {
        const auto encoded = encodeObject(*findById(document.objects, id), document, endian, target.nativeMode, diagnostics);
        if (!encoded) return std::nullopt;
        prepared.objects.emplace(id, *encoded);
    }
    for (const auto id : motions) {
        const auto& resource = *findById(document.motions, id);
        auto bytes = encodeMotion(resource.payload);
        if (!bytes) return std::nullopt;
        if (target.nativeMode == MldNativeWriteMode::MatchTarget) {
            std::vector<modeling::NinjaMotionInterpretation> interpretations;
            if (const auto* decoded = std::get_if<MldDecodedMotion>(&resource.payload))
                for (const auto& variant : decoded->variants)
                    interpretations.push_back({ variant.document->targetLayout(), variant.document->eulerWidth() });
            bytes = prepareUnit(*bytes, endian, interpretations, diagnostics, "Motion " + std::to_string(id.value));
            if (!bytes) return std::nullopt;
        }
        prepared.motions.emplace(id, std::move(*bytes));
    }
    return prepared;
}

[[nodiscard]] bool onlyModelsOwnList(const MldDocument& document, const MldTextureListId id) {
    const bool objectOwns = std::any_of(document.objects.begin(), document.objects.end(),
        [&](const auto& object) { return object.textureList == id; });
    const bool entryOwns = std::any_of(document.entries.begin(), document.entries.end(),
        [&](const auto& entry) { return entry.textureList == id; });
    return objectOwns && !entryOwns;
}

[[nodiscard]] std::optional<model::MldFile> buildConstructiveFile(
    const MldDocument& document,
    const MldWriteTarget& target,
    std::string& reason, const detail::MldImportState* state,
    std::vector<MldDocumentDiagnostic>& diagnostics, const PreparedResources& prepared,
    MldDeduplicationReport& deduplication) {
    constexpr std::size_t headerSize = 0x14U;
    constexpr std::size_t entrySize = 0x68U;
    if (document.entries.size() > (std::numeric_limits<std::uint32_t>::max() - headerSize) / entrySize) {
        reason = "The MLD entry count exceeds the format limit.";
        return std::nullopt;
    }

    model::MldFile file{};
    file.parseStatus = model::MldParseStatus::Complete;
    file.sourcePlatform = target.platform == MldPlatform::Dreamcast
        ? model::TargetPlatform::Dreamcast : model::TargetPlatform::GameCube;
    file.endian = target.platform == MldPlatform::Dreamcast
        ? spice::root::Endian::Little : spice::root::Endian::Big;
    file.sourceWasCompressedAklz = false;
    file.header.entryCount = static_cast<std::uint32_t>(document.entries.size());
    file.header.indexTableOffset = static_cast<std::uint32_t>(headerSize);
    file.decodedBytes.resize(headerSize + document.entries.size() * entrySize, 0U);

    std::unordered_map<std::uint64_t, std::uint32_t> objectAddresses{};
    std::unordered_map<std::uint64_t, std::uint32_t> motionAddresses{};
    std::unordered_map<std::uint64_t, std::uint32_t> groundAddresses{};
    std::unordered_map<std::uint64_t, std::uint32_t> textureListAddresses{};
    std::optional<std::uint32_t> textureArchiveAddress{};
    std::optional<std::uint32_t> firstResourceAddress{};
    PackageCandidates<MldObjectId> objectCandidates;
    PackageCandidates<MldMotionId> motionCandidates;
    PackageCandidates<MldTextureListId> listCandidates;
    std::map<MldTextureListId, std::vector<std::uint8_t>> listPackages;
    std::size_t unsharedObjects = 0U, unsharedMotions = 0U;

    const auto selected = [&](const auto id) {
        using Id = std::decay_t<decltype(id)>;
        for (const auto& entry : document.entries) {
            if constexpr (std::is_same_v<Id, MldObjectId>) {
                if (std::find(entry.objectSlots.begin(), entry.objectSlots.end(), id) != entry.objectSlots.end()) return true;
            } else if constexpr (std::is_same_v<Id, MldMotionId>) {
                if (std::find(entry.motionSlots.begin(), entry.motionSlots.end(), id) != entry.motionSlots.end()) return true;
            } else if constexpr (std::is_same_v<Id, MldGroundId>) {
                if (std::find(entry.groundSlots.begin(), entry.groundSlots.end(), id) != entry.groundSlots.end()) return true;
            }
        }
        return false;
    };
    const auto noteResource = [&](const std::uint32_t address) {
        if (!firstResourceAddress.has_value()) firstResourceAddress = address;
    };
    for (const auto& item : document.layout) {
        bool ok = true;
        std::visit([&](const auto id) {
            using Id = std::decay_t<decltype(id)>;
            if constexpr (std::is_same_v<Id, MldObjectId>) {
                if (!selected(id)) return;
                const auto* resource = findById(document.objects, id);
                if (resource == nullptr) { ok = false; return; }
                const auto* encoded = &prepared.objects.at(id);
                if (encoded->bytes.empty()) { ok = false; return; }
                if (target.deduplication.objects && !encoded->shareable) ++unsharedObjects;
                if (target.deduplication.objects && encoded->shareable) {
                    const auto representative = equivalentPackage(encoded->bytes, objectCandidates, [&](auto other) {
                        const auto& candidate = prepared.objects.at(other);
                        return candidate.bytes == encoded->bytes && candidate.textureOffset == encoded->textureOffset;
                    });
                    if (representative) {
                        if (encoded->movedOpaqueAttachments) diagnostics.push_back({MldDiagnosticSeverity::Warning,
                            "Object deduplication shares a complete byte-equal package with retained opaque attachments; unknown embedded references are not interpreted."});
                        objectAddresses.emplace(id.value, objectAddresses.at(representative->value));
                        deduplication.objects.push_back({id, *representative, encoded->bytes.size()});
                        return;
                    }
                    objectCandidates[packageHash(encoded->bytes)].push_back(id);
                }
                if (encoded->movedOpaqueAttachments) diagnostics.push_back({ MldDiagnosticSeverity::Warning,
                    "Repacked object retains opaque attachments; unknown embedded references are not repaired." });
                const auto address = appendAligned(file.decodedBytes, encoded->bytes);
                if (address == std::numeric_limits<std::uint32_t>::max()) { ok = false; return; }
                objectAddresses.emplace(id.value, address);
                model::MldObjectResource output{};
                output.status = model::MldResourceStatus::Complete;
                output.sourceAddress = address;
                output.blockOffset = address;
                output.blockSize = encoded->bytes.size();
                output.rawBytes = encoded->bytes;
                file.objectResources.emplace(address, std::move(output));
                noteResource(address);
            } else if constexpr (std::is_same_v<Id, MldMotionId>) {
                if (!selected(id)) return;
                const auto* resource = findById(document.motions, id);
                if (!resource) { ok = false; return; }
                const auto* encoded = &prepared.motions.at(id);
                if (target.deduplication.motions && (target.nativeMode != MldNativeWriteMode::MatchTarget
                    || !std::holds_alternative<MldDecodedMotion>(resource->payload))) ++unsharedMotions;
                if (target.deduplication.motions && target.nativeMode == MldNativeWriteMode::MatchTarget
                    && std::holds_alternative<MldDecodedMotion>(resource->payload)) {
                    const auto representative = equivalentPackage(*encoded, motionCandidates, [&](auto other) {
                        return prepared.motions.at(other) == *encoded
                            && sameMotionInterpretations(*resource, *findById(document.motions, other));
                    });
                    if (representative) {
                        motionAddresses.emplace(id.value, motionAddresses.at(representative->value));
                        deduplication.motions.push_back({id, *representative, encoded->size()});
                        return;
                    }
                    motionCandidates[packageHash(*encoded)].push_back(id);
                }
                const auto address = appendAligned(file.decodedBytes, *encoded);
                if (address == std::numeric_limits<std::uint32_t>::max()) { ok = false; return; }
                motionAddresses.emplace(id.value, address);
                model::MldMotionResource output{};
                output.status = model::MldResourceStatus::Complete;
                output.sourceAddress = address;
                output.blockOffset = address;
                output.blockSize = encoded->size();
                output.rawBytes = *encoded;
                file.motionResources.emplace(address, std::move(output));
                noteResource(address);
            } else if constexpr (std::is_same_v<Id, MldGroundId>) {
                if (!selected(id)) return;
                const auto* resource = findById(document.grounds, id);
                if (!resource) { ok = false; return; }
                model::MldGroundResource output{};
                output.status = model::MldResourceStatus::Complete;
                std::optional<std::vector<std::uint8_t>> bytes;
                if (const auto* grnd = std::get_if<MldGrndDocument>(&resource->payload)) {
                    output.kind = model::MldGroundResource::Kind::Grnd;
                    output.tag = "GRND";
                    output.grnd = detail::fromDocument(*grnd);
                    output.originalSemanticHash = model::semanticHash(*output.grnd);
                    bytes = exporting::detail::encodeGround(output, file.endian, reason);
                } else if (const auto* gobj = std::get_if<MldGobjDocument>(&resource->payload)) {
                    output.kind = model::MldGroundResource::Kind::Gobj;
                    output.tag = "GOBJ";
                    output.gobj = detail::fromDocument(*gobj);
                    output.originalSemanticHash = model::semanticHash(*output.gobj);
                    bytes = exporting::detail::encodeGround(output, file.endian, reason);
                } else bytes = std::get<MldOpaquePayload>(resource->payload).bytes;
                if (!bytes || bytes->empty()) { ok = false; return; }
                const auto address = appendAligned(file.decodedBytes, *bytes);
                if (address == std::numeric_limits<std::uint32_t>::max()) { ok = false; return; }
                groundAddresses.emplace(id.value, address);
                output.sourceAddress = address;
                output.blockSize = bytes->size();
                output.rawBytes = *bytes;
                file.groundResources.emplace(address, std::move(output));
                noteResource(address);
            } else if constexpr (std::is_same_v<Id, MldTextureListId>) {
                if (std::none_of(document.entries.begin(), document.entries.end(),
                    [&](const auto& entry) { return entry.textureList == id; })) return;
                const auto* resource = findById(document.textureLists, id);
                if (resource == nullptr) { ok = false; return; }
                if (target.deduplication.textureLists) {
                    // Relative encoding is independent of placement; direct entry lists
                    // are compared here before absolute pointers are assigned below.
                    const auto package = buildTextureList(*resource, file.endian);
                    if (!package) { ok = false; return; }
                    const auto representative = equivalentPackage(*package, listCandidates,
                        [&](auto other) { return listPackages.at(other) == *package; });
                    if (representative) {
                        textureListAddresses.emplace(id.value, textureListAddresses.at(representative->value));
                        const auto payloadSize = spice::root::EndianReader(*package, file.endian).read_u32(4U);
                        deduplication.textureLists.push_back({id, *representative, payloadSize});
                        return;
                    }
                    listPackages.emplace(id, *package);
                    listCandidates[packageHash(*package)].push_back(id);
                }
                const auto encoded = buildEntryTextureList(*resource, file.endian,
                    (file.decodedBytes.size() + 3U) & ~std::size_t{3U});
                if (!encoded.has_value()) { ok = false; return; }
                const auto address = appendAligned(file.decodedBytes, *encoded);
                if (address == std::numeric_limits<std::uint32_t>::max()) { ok = false; return; }
                textureListAddresses.emplace(id.value, address);
                noteResource(address);
            } else if constexpr (std::is_same_v<Id, MldTextureArchiveId>) {
                const auto* resource = findById(document.textureArchives, id);
                if (resource == nullptr) { ok = false; return; }
                const auto alignment = file.endian == spice::root::Endian::Little ? 32U : 4U;
                const auto address = (file.decodedBytes.size() + alignment - 1U) & ~(std::size_t{alignment} - 1U);
                if (address > std::numeric_limits<std::uint32_t>::max()) { ok = false; return; }
                model::MldTextureArchive archive{};
                archive.status = model::MldResourceStatus::Complete;
                archive.tableOffset = address;
                archive.archiveStartOffset = address;
                archive.archiveEndOffset = address;
                for (const auto& selected : resource->textures) {
                    const auto& texture = prepared.textures.at(selected.id);
                    archive.entries.push_back({
                        .status = model::MldResourceStatus::Complete,
                        .archiveTextureIndex = static_cast<std::uint32_t>(archive.entries.size()),
                        .encoding = texture.encoding,
                        .rawRecordWord0 = texture.nativeRecordWords[0],
                        .rawRecordWord1 = texture.nativeRecordWords[1],
                        .declaredBlockSize = static_cast<std::uint32_t>(texture.encodedBytes.size() + texture.trailingBlockBytes.size()),
                        .alignmentPrefixBytes = texture.alignmentPrefixBytes,
                        .trailingBlockBytes = texture.trailingBlockBytes,
                        .hasGlobalIndex = texture.hasGlobalIndex,
                        .globalIndex = texture.globalIndex,
                        .textureName = texture.name,
                        .pixelFormat = texture.pixelFormat,
                        .dataFormat = texture.dataFormat,
                        .sourceFormat = texture.format,
                        .sourcePaletteFormat = texture.paletteFormat,
                        .hasMipmaps = texture.hasMipmaps,
                        .hasInternalPalette = texture.hasInternalPalette,
                        .width = texture.width,
                        .height = texture.height,
                        .encodedData = texture.encodedBytes,
                        .decoded = texture.decoded,
                        .rgba8 = texture.rgba8,
                    });
                }
                const auto bytes = exporting::detail::encodeTextureArchive(archive, file.endian, address);
                if (bytes.empty() || appendAligned(file.decodedBytes, bytes, alignment)
                    == std::numeric_limits<std::uint32_t>::max()) { ok = false; return; }
                archive.archiveEndOffset = static_cast<std::uint32_t>(address + bytes.size());
                file.textureArchive = std::move(archive);
                textureArchiveAddress = static_cast<std::uint32_t>(address);
                noteResource(static_cast<std::uint32_t>(address));
            } else if constexpr (std::is_same_v<Id, MldOpaqueMemberId>) {
                const auto* member = findById(document.opaqueMembers, id);
                if (!member) { ok = false; return; }
                if (!member->payload.bytes.empty())
                    ok = appendAligned(file.decodedBytes, member->payload.bytes) != std::numeric_limits<std::uint32_t>::max();
            }
        }, item);
        if (!ok) {
            reason = "The document contains a resource that cannot be constructively encoded.";
            return std::nullopt;
        }
    }

    if (unsharedObjects || unsharedMotions) diagnostics.push_back({MldDiagnosticSeverity::Warning,
        "Native deduplication left " + std::to_string(unsharedObjects) + " object(s) and "
        + std::to_string(unsharedMotions)
        + " motion(s) separate: complete native ownership, target verification and decoded motion context are required."});
    bool listsFit = true;
    const auto appendList = [&](std::vector<std::uint32_t> values, const bool presentEmpty) -> std::shared_ptr<model::U32List> {
        if (values.empty() && !presentEmpty) return {};
        if (values.size() > (std::numeric_limits<std::uint32_t>::max() - 4U) / 4U) { listsFit = false; return {}; }
        std::vector<std::uint8_t> encoded(4U + values.size() * 4U, 0U);
        writeU32(encoded, 0U, static_cast<std::uint32_t>(values.size()), file.endian);
        for (std::size_t index = 0U; index < values.size(); ++index)
            writeU32(encoded, 4U + index * 4U, values[index], file.endian);
        const auto address = appendAligned(file.decodedBytes, encoded);
        if (address == std::numeric_limits<std::uint32_t>::max()) { listsFit = false; return {}; }
        auto list = std::make_shared<model::U32List>();
        list->pointer = address;
        list->valid = true;
        list->values = std::move(values);
        file.u32Lists.emplace(address, list);
        return list;
    };
    for (std::size_t index = 0U; index < document.entries.size(); ++index) {
        const auto& source = document.entries[index];
        model::MldIndexEntryRecord record{};
        if (state) {
            const auto original = std::find(state->entryOrder.begin(), state->entryOrder.end(), source.id);
            if (original != state->entryOrder.end()) {
                const auto& prior = state->encodingSkeleton.entries[original - state->entryOrder.begin()];
                const auto oldOffset = state->encodingSkeleton.header.indexTableOffset + prior.entry.tableIndex * entrySize;
                const auto fragment = std::find_if(state->preservedFragments.begin(), state->preservedFragments.end(),
                    [&](const auto& value) { return value.decodedOffset == oldOffset && value.bytes.size() == entrySize; });
                if (fragment != state->preservedFragments.end()) {
                    record.rawBytes = fragment->bytes;
                    copyAt(file.decodedBytes, headerSize + index * entrySize, record.rawBytes);
                    if (std::any_of(record.rawBytes.begin() + 0x38U, record.rawBytes.begin() + 0x44U,
                        [](auto byte) { return byte != 0U; }))
                        diagnostics.push_back({ MldDiagnosticSeverity::Warning,
                            "Rebuilt entry retains uninterpreted entry bytes; embedded references are not relocated." });
                }
            }
        }
        record.entry.tableIndex = index;
        std::copy(source.nativeOpaqueBytes.begin(), source.nativeOpaqueBytes.end(),
            file.decodedBytes.begin() + headerSize + index * entrySize + 0x38U);
        if (std::any_of(source.nativeOpaqueBytes.begin(), source.nativeOpaqueBytes.end(), [](auto byte) { return byte != 0U; }))
            diagnostics.push_back({ MldDiagnosticSeverity::Warning,
                "Entry retains owned opaque bytes; unknown references and byte order are not repaired." });
        record.entry.entryId = source.entryId;
        record.entry.tblId = source.tableId;
        record.entry.fxnName = source.functionName;
        record.entry.transform = source.transform;
        record.entry.groundLinks = appendList(source.groundLinks, source.presentEmptyLists.groundLinks);
        record.entry.paramList2 = appendList(source.parameterList2, source.presentEmptyLists.parameterList2);
        record.entry.functionParameters = appendList(source.functionParameters, source.presentEmptyLists.functionParameters);
        record.entry.objectAddresses = appendList(encodeSlots(source.objectSlots, objectAddresses), source.presentEmptyLists.objectSlots);
        record.entry.groundAddresses = appendList(encodeSlots(source.groundSlots, groundAddresses), source.presentEmptyLists.groundSlots);
        record.entry.motionAddresses = appendList(encodeSlots(source.motionSlots, motionAddresses), source.presentEmptyLists.motionSlots);
        record.entry.texturesPointer = source.textureList.has_value()
            ? textureListAddresses.at(source.textureList->value) : 0U;
        record.groundLinksPointer = record.entry.groundLinks ? record.entry.groundLinks->pointer : 0U;
        record.paramList2Pointer = record.entry.paramList2 ? record.entry.paramList2->pointer : 0U;
        record.functionParametersPointer = record.entry.functionParameters ? record.entry.functionParameters->pointer : 0U;
        record.objectAddressesPointer = record.entry.objectAddresses ? record.entry.objectAddresses->pointer : 0U;
        record.groundAddressesPointer = record.entry.groundAddresses ? record.entry.groundAddresses->pointer : 0U;
        record.motionAddressesPointer = record.entry.motionAddresses ? record.entry.motionAddresses->pointer : 0U;
        file.entries.push_back(std::move(record));
    }
    if (!listsFit) { reason = "Counted lists exceed the MLD address space."; return std::nullopt; }
    file.header.functionParametersOffset = file.entries.empty() ? 0U : file.entries.front().functionParametersPointer;
    file.header.realDataOffset = firstResourceAddress.value_or(static_cast<std::uint32_t>(file.decodedBytes.size()));
    if (textureArchiveAddress.has_value()) file.header.textureTableOffset = *textureArchiveAddress;
    else {
        const std::array<std::uint8_t, 4U> sentinel{};
        file.header.textureTableOffset = appendAligned(file.decodedBytes, sentinel);
    }
    return file;
}

// Source preservation is only a layout optimization. Changed entry bindings,
// identities, collection order, or native extents require fresh assembly.
[[nodiscard]] bool canPreserve(const MldDocument& document, const MldImportReceipt& receipt,
    const detail::MldImportState& state, const PreparedResources& prepared) {
    if (document.entries.size() != state.entryOrder.size()) return false;
    for (std::size_t i = 0; i < document.entries.size(); ++i)
        if (document.entries[i].id != state.entryOrder[i]
            || detail::entryBindingHash(document.entries[i]) != state.entryHashes[i]) return false;
    auto ordered = receipt.layout;
    std::stable_sort(ordered.begin(), ordered.end(), [](const auto& a, const auto& b) { return a.decodedOffset < b.decodedOffset; });
    if (ordered.size() != document.layout.size()) return false;
    for (std::size_t i = 0; i < ordered.size(); ++i) if (ordered[i].item != document.layout[i]) return false;
    const auto matches = [&](const auto& collection) {
        using Id = std::decay_t<decltype(collection.front().id)>;
        std::size_t index = 0U;
        for (const auto& layout : receipt.layout) if (const auto* id = std::get_if<Id>(&layout.item)) {
            if (index >= collection.size() || collection[index++].id != *id) return false;
        }
        return index == collection.size();
    };
    if (!matches(document.objects) || !matches(document.motions) || !matches(document.grounds)
        || !matches(document.textureLists) || !matches(document.textureArchives) || !matches(document.opaqueMembers)) return false;
    for (const auto& layout : receipt.layout) {
        if (const auto* id = std::get_if<MldObjectId>(&layout.item)) {
            const auto found = prepared.objects.find(*id);
            if (found == prepared.objects.end() || found->second.bytes.size() != layout.encodedSize) return false;
        } else if (const auto* id = std::get_if<MldMotionId>(&layout.item)) {
            const auto found = prepared.motions.find(*id);
            if (found == prepared.motions.end() || found->second.size() != layout.encodedSize) return false;
        } else if (const auto* id = std::get_if<MldOpaqueMemberId>(&layout.item)) {
            if (findById(document.opaqueMembers, *id)->payload.bytes.size() != layout.encodedSize) return false;
        }
    }
    for (const auto& record : state.encodingSkeleton.entries)
        for (const auto& list : {record.entry.groundLinks, record.entry.paramList2, record.entry.functionParameters,
            record.entry.objectAddresses, record.entry.groundAddresses, record.entry.motionAddresses})
            if (list && !list->valid) return false;
    if (!document.textureArchives.empty()) {
        if (!state.encodingSkeleton.textureArchive) return false;
        const auto& old = state.encodingSkeleton.textureArchive->entries;
        const auto& current = document.textureArchives.front().textures;
        if (old.size() != current.size()) return false;
        for (std::size_t i = 0; i < old.size(); ++i)
            if (old[i].encodedDataSize != prepared.textures.at(current[i].id).encodedBytes.size()) return false;
    }
    return true;
}

[[nodiscard]] MldDocumentDiagnostic convertDiagnostic(const model::MldDiagnostic& diagnostic) {
    MldDiagnosticSeverity severity = MldDiagnosticSeverity::Info;
    if (diagnostic.severity == model::MldDiagnostic::Severity::Warning) severity = MldDiagnosticSeverity::Warning;
    if (diagnostic.severity == model::MldDiagnostic::Severity::Error) severity = MldDiagnosticSeverity::Error;
    return { severity, diagnostic.message, diagnostic.sourceOffset };
}

} // namespace

bool MldDocumentWriteResult::ok() const noexcept {
    return !bytes.empty() && std::none_of(diagnostics.begin(), diagnostics.end(), [](const auto& item) {
        return item.severity == MldDiagnosticSeverity::Error;
    });
}

MldDocumentWriteResult MldDocumentWriter::write(
    const MldDocument& sourceDocument,
    const MldWriteTarget& target,
    const MldImportReceipt* receipt) {
    MldDocumentWriteResult result{};
    const auto validation = MldDocumentValidator::validate(sourceDocument, target, receipt);
    result.diagnostics = validation.diagnostics;
    if (!validation.ok()) return result;
    MldDeduplicationReport deduplication;
    const auto prepared = prepareResources(sourceDocument, target, result.diagnostics, result.textures, deduplication);
    if (!prepared) {
        result.diagnostics.push_back({ MldDiagnosticSeverity::Error, "Failed to prepare selected native MLD resources or textures." });
        return result;
    }
    const auto& document = prepared->packagingDocument ? *prepared->packagingDocument : sourceDocument;
    if (target.deduplication.enabled() || target.layout == MldContainerLayout::Rebuild || receipt == nullptr || !receipt->state_
        || !canPreserve(document, *receipt, *receipt->state_, *prepared)) {
        if (document.hasOpaqueContent()) result.diagnostics.push_back({ MldDiagnosticSeverity::Warning,
            "Rebuild copies retained opaque bytes verbatim at new locations; unknown embedded references and byte order are not repaired." });
        if (receipt && receipt->state_) {
            for (const auto& record : receipt->state_->encodingSkeleton.entries)
                for (const auto& list : {record.entry.groundLinks, record.entry.paramList2, record.entry.functionParameters,
                    record.entry.objectAddresses, record.entry.groundAddresses, record.entry.motionAddresses})
                    if (list && !list->valid) result.diagnostics.push_back({ MldDiagnosticSeverity::Warning,
                        "A malformed source list has no complete semantic values; rebuilt entries emit their current list values." });
        }
        std::string reason{};
        auto output = buildConstructiveFile(document, target, reason,
            receipt && receipt->state_ ? receipt->state_.get() : nullptr, result.diagnostics, *prepared, deduplication);
        if (!output.has_value()) {
            result.diagnostics.push_back({ MldDiagnosticSeverity::Error, std::move(reason) });
            return result;
        }
        const auto platform = target.platform == MldPlatform::Dreamcast
            ? model::TargetPlatform::Dreamcast : model::TargetPlatform::GameCube;
        const auto written = exporting::MldFileWriter{}.write(*output, exporting::MldWriteOptions{
            .platform = platform,
            .compressAklz = target.wrapper == MldWrapper::Aklz,
            .nativeUnitsPreparedForTarget = target.nativeMode == MldNativeWriteMode::MatchTarget,
        });
        for (const auto& diagnostic : written.diagnostics) result.diagnostics.push_back(convertDiagnostic(diagnostic));
        if (written.ok()) {
            result.bytes = written.bytes;
            result.deduplication = std::move(deduplication);
            if (!result.deduplication.objects.empty() || !result.deduplication.motions.empty()
                || !result.deduplication.textureLists.empty() || !result.deduplication.textures.empty())
                result.diagnostics.push_back({MldDiagnosticSeverity::Warning,
                    "Deduplicated output shares physical resources; native runtime mutation or external ordinal/name dependencies may observe sharing. Disable the relevant optimization to retain separate storage."});
        }
        return result;
    }

    auto output = receipt->state_->encodingSkeleton;
    // The skeleton contains shared lists. Clone them before assigning edited
    // values so writing cannot mutate immutable source evidence in the receipt.
    std::unordered_map<const model::U32List*, std::shared_ptr<model::U32List>> clonedLists;
    const auto cloneList = [&](std::shared_ptr<model::U32List>& list) {
        if (!list) return;
        auto& clone = clonedLists[list.get()];
        if (!clone) clone = std::make_shared<model::U32List>(*list);
        list = clone;
    };
    for (auto& [offset, list] : output.u32Lists) cloneList(list);
    for (auto& record : output.entries) {
        cloneList(record.entry.groundLinks);
        cloneList(record.entry.paramList2);
        cloneList(record.entry.functionParameters);
        cloneList(record.entry.objectAddresses);
        cloneList(record.entry.groundAddresses);
        cloneList(record.entry.motionAddresses);
    }
    if (receipt->decodedSize > std::numeric_limits<std::size_t>::max()) {
        result.diagnostics.push_back({ MldDiagnosticSeverity::Error, "The imported decoded MLD size is not representable." });
        return result;
    }
    output.decodedBytes.assign(static_cast<std::size_t>(receipt->decodedSize), 0U);
    for (const auto& fragment : receipt->state_->preservedFragments)
        copyAt(output.decodedBytes, fragment.decodedOffset, fragment.bytes);

    // Recreate list payloads from semantic values. Entry updates below replace
    // their values before the legacy encoder performs any relocation.
    for (const auto& [offset, list] : output.u32Lists) {
        if (!list) continue;
        writeU32(output.decodedBytes, offset, static_cast<std::uint32_t>(list->values.size()), output.endian);
        for (std::size_t index = 0U; index < list->values.size(); ++index)
            writeU32(output.decodedBytes, offset + 4U + index * 4U, list->values[index], output.endian);
    }
    auto objectAddresses = addresses<MldObjectId>(receipt->layout);
    const auto motionAddresses = addresses<MldMotionId>(receipt->layout);
    const auto groundAddresses = addresses<MldGroundId>(receipt->layout);
    auto textureListAddresses = addresses<MldTextureListId>(receipt->layout);

    const auto targetEndian = target.platform == MldPlatform::Dreamcast
        ? spice::root::Endian::Little : spice::root::Endian::Big;
    // Object encodings own their embedded lists. Resolve all final addresses
    // before assigning entry references, including models that grow and relocate.
    std::map<std::uint32_t, model::MldObjectResource> encodedObjects{};
    for (const auto& object : document.objects) {
        const auto* encoded = &prepared->objects.at(object.id);
        if (encoded->movedOpaqueAttachments) result.diagnostics.push_back({ MldDiagnosticSeverity::Warning,
            "Repacked object retains opaque attachments; unknown embedded references are not repaired." });
        const auto layout = std::find_if(receipt->layout.begin(), receipt->layout.end(), [&](const auto& item) {
            const auto* id = std::get_if<MldObjectId>(&item.item);
            return id && *id == object.id;
        });
        if (layout == receipt->layout.end()) {
            result.diagnostics.push_back({ MldDiagnosticSeverity::Error, "Object has no source allocation." });
            return result;
        }
        std::uint32_t address = static_cast<std::uint32_t>(layout->decodedOffset);
        if (encoded->bytes.size() <= layout->encodedSize) copyAt(output.decodedBytes, address, encoded->bytes);
        else address = appendAligned(output.decodedBytes, encoded->bytes);
        if (address == std::numeric_limits<std::uint32_t>::max()) {
            result.diagnostics.push_back({ MldDiagnosticSeverity::Error, "Encoded object exceeds the MLD address space." });
            return result;
        }
        objectAddresses[object.id.value] = address;
        model::MldObjectResource native{};
        native.sourceAddress = address;
        native.blockOffset = address;
        native.blockSize = encoded->bytes.size();
        native.rawBytes = encoded->bytes;
        encodedObjects.emplace(address, std::move(native));
    }
    output.objectResources = std::move(encodedObjects);
    for (const auto& source : document.textureLists) {
        if (onlyModelsOwnList(document, source.id)) continue;
        const auto layout = std::find_if(receipt->layout.begin(), receipt->layout.end(), [&](const auto& item) {
            const auto* id = std::get_if<MldTextureListId>(&item.item);
            return id && *id == source.id;
        });
        const bool wasEmbedded = layout != receipt->layout.end()
            && std::any_of(receipt->state_->encodingSkeleton.objectResources.begin(), receipt->state_->encodingSkeleton.objectResources.end(),
                [&](const auto& item) { return item.second.textureListOffset == layout->decodedOffset; });
        if (layout != receipt->layout.end() && targetEndian == output.endian && !wasEmbedded) {
            const auto original = output.textureListResources.find(static_cast<std::uint32_t>(layout->encodedReference));
            if (original != output.textureListResources.end()) {
                // Preserve unchanged native entry lists, including counted/absolute layouts.
                std::vector<std::string> names{};
                for (const auto& entry : original->second.entries) names.push_back(entry.name);
                bool wordsMatch = true;
                for (std::size_t i = 0U; i < original->second.entries.size(); ++i) {
                    const auto& entry = original->second.entries[i];
                    const auto words = i < source.nativeRecordWords.size() ? source.nativeRecordWords[i] : std::array<std::uint32_t, 2U>{};
                    const spice::root::EndianReader reader(output.decodedBytes, output.endian);
                    if (entry.recordRange.offset + 12U > output.decodedBytes.size()
                        || words[0] != reader.read_u32(entry.recordRange.offset + 4U)
                        || words[1] != reader.read_u32(entry.recordRange.offset + 8U)) wordsMatch = false;
                }
                if (names == source.names && wordsMatch) continue;
            }
        }
        const auto encoded = buildEntryTextureList(source, targetEndian,
            (output.decodedBytes.size() + 3U) & ~std::size_t{3U});
        if (!encoded) {
            result.diagnostics.push_back({ MldDiagnosticSeverity::Error, "Cannot encode texture list." });
            return result;
        }
        const auto address = appendAligned(output.decodedBytes, *encoded);
        if (address == std::numeric_limits<std::uint32_t>::max()) {
            result.diagnostics.push_back({ MldDiagnosticSeverity::Error, "Texture list exceeds the MLD address space." });
            return result;
        }
        textureListAddresses[source.id.value] = address;
    }

    for (std::size_t i = 0; i < document.entries.size(); ++i) {
        const auto& source = document.entries[i];
        auto& destination = output.entries[i].entry;
        destination.entryId = source.entryId;
        destination.tblId = source.tableId;
        destination.fxnName = source.functionName;
        destination.transform = source.transform;
        copyAt(output.decodedBytes, output.header.indexTableOffset + i * 0x68U + 0x38U, source.nativeOpaqueBytes);
        assignList(destination.groundLinks, source.groundLinks);
        assignList(destination.paramList2, source.parameterList2);
        assignList(destination.functionParameters, source.functionParameters);
        assignList(destination.objectAddresses, encodeSlots(source.objectSlots, objectAddresses));
        assignList(destination.groundAddresses, encodeSlots(source.groundSlots, groundAddresses));
        assignList(destination.motionAddresses, encodeSlots(source.motionSlots, motionAddresses));
        destination.texturesPointer = source.textureList.has_value()
            ? textureListAddresses.at(source.textureList->value) : 0U;
    }

    for (const auto& member : document.opaqueMembers) {
        const auto found = std::find_if(receipt->layout.begin(), receipt->layout.end(), [&](const auto& item) {
            const auto* id = std::get_if<MldOpaqueMemberId>(&item.item);
            return id != nullptr && *id == member.id;
        });
        if (found != receipt->layout.end()) copyAt(output.decodedBytes,
            static_cast<std::size_t>(found->decodedOffset), member.payload.bytes);
    }

    for (const auto& source : document.motions) {
        const auto address = motionAddresses.at(source.id.value);
        const auto& bytes = prepared->motions.at(source.id);
        auto& destination = output.motionResources.at(address);
        destination.rawBytes = bytes;
        destination.blockSize = bytes.size();
        copyAt(output.decodedBytes, address, bytes);
    }

    std::size_t groundIndex = 0U;
    for (auto& [address, destination] : output.groundResources) {
        const auto& source = document.grounds[groundIndex++];
        if (const auto* grnd = std::get_if<MldGrndDocument>(&source.payload)) destination.grnd = detail::fromDocument(*grnd);
        if (const auto* gobj = std::get_if<MldGobjDocument>(&source.payload)) destination.gobj = detail::fromDocument(*gobj);
        if (const auto* opaque = std::get_if<MldOpaquePayload>(&source.payload)) {
            destination.rawBytes = opaque->bytes;
            destination.blockSize = opaque->bytes.size();
            copyAt(output.decodedBytes, address, opaque->bytes);
        }
    }
    if (document.textureArchives.empty() && output.textureArchive)
        output.textureArchive->entries.clear();
    if (!document.textureArchives.empty() && !output.textureArchive) {
        const std::array<std::uint8_t, 4U> empty{};
        const auto address = appendAligned(output.decodedBytes, empty, 32U);
        if (address == std::numeric_limits<std::uint32_t>::max()) {
            result.diagnostics.push_back({ MldDiagnosticSeverity::Error, "Texture archive exceeds the MLD address space." });
            return result;
        }
        output.header.textureTableOffset = address;
        output.textureArchive = model::MldTextureArchive{};
        output.textureArchive->tableOffset = address;
        output.textureArchive->archiveStartOffset = address;
        output.textureArchive->archiveEndOffset = address + 4U;
    }
    if (!document.textureArchives.empty() && output.textureArchive.has_value()) {
        const auto& sourceTextures = document.textureArchives.front().textures;
        const auto originalEntries = output.textureArchive->entries;
        output.textureArchive->entries.clear();
        for (const auto& selected : sourceTextures) {
            const auto& source = prepared->textures.at(selected.id);
            model::MldTextureEntry destination{};
            if (source.id.value > 0U && source.id.value <= originalEntries.size())
                destination = originalEntries[static_cast<std::size_t>(source.id.value - 1U)];
            destination.encoding = source.encoding;
            destination.rawRecordWord0 = source.nativeRecordWords[0];
            destination.rawRecordWord1 = source.nativeRecordWords[1];
            destination.alignmentPrefixBytes = source.alignmentPrefixBytes;
            destination.trailingBlockBytes = source.trailingBlockBytes;
            destination.textureName = source.name;
            destination.encodedData = source.encodedBytes;
            destination.encodedDataSize = source.encodedBytes.size();
            destination.declaredBlockSize = static_cast<std::uint32_t>(source.encodedBytes.size() + source.trailingBlockBytes.size());
            destination.hasGlobalIndex = source.hasGlobalIndex;
            destination.globalIndex = source.globalIndex;
            destination.pixelFormat = source.pixelFormat;
            destination.dataFormat = source.dataFormat;
            destination.sourceFormat = source.format;
            destination.sourcePaletteFormat = source.paletteFormat;
            destination.hasMipmaps = source.hasMipmaps;
            destination.hasInternalPalette = source.hasInternalPalette;
            destination.width = source.width;
            destination.height = source.height;
            destination.decoded = source.decoded;
            destination.rgba8 = source.rgba8;
            output.textureArchive->entries.push_back(std::move(destination));
        }
    }

    const auto platform = target.platform == MldPlatform::Dreamcast
        ? model::TargetPlatform::Dreamcast : model::TargetPlatform::GameCube;
    const auto written = exporting::MldFileWriter{}.write(output, exporting::MldWriteOptions{
        .platform = platform,
        .compressAklz = target.wrapper == MldWrapper::Aklz,
        .nativeUnitsPreparedForTarget = target.nativeMode == MldNativeWriteMode::MatchTarget,
    });
    for (const auto& diagnostic : written.diagnostics) result.diagnostics.push_back(convertDiagnostic(diagnostic));
    if (written.ok()) result.bytes = written.bytes;
    return result;
}

} // namespace spice::mld
