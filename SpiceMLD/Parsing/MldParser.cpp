#include "MldParser.h"

#include "Sa3dBlenderIrBuilder.h"
#include "../../Compression/Aklz.h"
#include "../Model/IndexEntry.h"
#include "../common/ByteUtils.h"
#include "EntryHandlers.h"
#include "GobjParser.h"
#include "GrndParser.h"
#include "MldTextureArchiveParser.h"
#include "../Internal/MldNativeAssetLayout.h"

#include "../../SpiceRoot/Binary/EndianReader.h"
#include "../../SpiceModeling/File/AnimationFile.h"
#include "../../SpiceModeling/File/ModelFile.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <iomanip>
#include <limits>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <unordered_map>
#include <unordered_set>

namespace spice::mld::parsing {

namespace {

using spice::mld::model::EncounterOrTriggerRegion;
using spice::mld::model::GrndSurface;
using spice::mld::model::UnknownEntry;
using spice::mld::model::Vec3;
using spice::mld::model::WalkSurfaceNode;
using spice::root::Endian;
using spice::root::EndianReader;

constexpr std::uint32_t makeTag(const char a, const char b, const char c, const char d) {
    return static_cast<std::uint32_t>(a) |
        (static_cast<std::uint32_t>(b) << 8) |
        (static_cast<std::uint32_t>(c) << 16) |
        (static_cast<std::uint32_t>(d) << 24);
}

[[nodiscard]] std::string tagToString(const std::uint32_t tag) {
    std::array<char, 5> out{};
    out[0] = static_cast<char>(tag & 0xFFU);
    out[1] = static_cast<char>((tag >> 8) & 0xFFU);
    out[2] = static_cast<char>((tag >> 16) & 0xFFU);
    out[3] = static_cast<char>((tag >> 24) & 0xFFU);
    out[4] = '\0';

    for (std::size_t i = 0; i < 4; ++i) {
        const unsigned char c = static_cast<unsigned char>(out[i]);
        if (c < 32U || c > 126U) {
            out[i] = '?';
        }
    }
    return std::string(out.data());
}

[[nodiscard]] std::span<const std::byte> asByteSpan(const std::vector<std::uint8_t>& bytes) {
    return std::span<const std::byte>(
        reinterpret_cast<const std::byte*>(bytes.data()),
        bytes.size());
}

[[nodiscard]] Vec3 applyCoordinates(const Vec3& value, const CoordinatePolicy& policy) {
    Vec3 out = value;
    if (policy.swapYZ) {
        std::swap(out.y, out.z);
    }
    if (policy.negateX) {
        out.x = -out.x;
    }
    if (policy.negateY) {
        out.y = -out.y;
    }
    if (policy.negateZ) {
        out.z = -out.z;
    }
    out.x *= policy.uniformScale;
    out.y *= policy.uniformScale;
    out.z *= policy.uniformScale;
    return out;
}

void addHistogram(std::unordered_map<std::string, std::size_t>& histogram, const ParseOptions& options, const std::string& fxnName) {
    if (!options.emitFxnHistogram) {
        return;
    }
    ++histogram[fxnName];
}

[[nodiscard]] std::string normalizeFxnName(std::string_view fxnName) {
    std::string normalized{};
    normalized.reserve(fxnName.size());
    for (const auto ch : fxnName) {
        if (std::isalnum(static_cast<unsigned char>(ch)) == 0) {
            continue;
        }
        normalized.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(ch))));
    }
    return normalized;
}

[[nodiscard]] bool isNjModelTag(const std::uint32_t tag) {
    return tag == 0x4E4A434DU || // NJCM
        tag == 0x4E4A424DU;      // NJBM
}

[[nodiscard]] bool isNjTextureListTag(const std::uint32_t tag) {
    return tag == 0x4E4A544CU || // NJTL
        tag == 0x474A544CU;      // GJTL
}

[[nodiscard]] bool tagAt(
    std::span<const std::uint8_t> payload,
    const std::size_t offset,
    bool (*predicate)(std::uint32_t)) {
    const auto tag = common::readU32AtBE(payload, offset);
    return tag.has_value() && predicate(*tag);
}

[[nodiscard]] std::optional<std::uint32_t> findAlignedTag(
    std::span<const std::uint8_t> payload,
    const std::size_t begin,
    const std::size_t end,
    bool (*predicate)(std::uint32_t)) {
    if (begin >= end || begin + 4U > payload.size()) {
        return std::nullopt;
    }

    const auto boundedEnd = std::min(end, payload.size());
    for (std::size_t offset = begin; offset + 4U <= boundedEnd; offset += 4U) {
        if (tagAt(payload, offset, predicate)) {
            return static_cast<std::uint32_t>(offset);
        }
    }
    return std::nullopt;
}

void resolveObjectNjLayout(
    ExtractedNjBlock& block,
    std::span<const std::uint8_t> payload,
    const std::size_t begin,
    const std::size_t end, const Endian endian) {
    if (block.kind != ExtractedNjBlock::Kind::Object || begin >= end) {
        return;
    }

    // Only explicit native relationships establish a model texture list. A tag
    // elsewhere in the backing range can belong to an unrelated resource.
    if (block.includesNjtlPrefix && tagAt(payload, begin, isNjTextureListTag))
        block.textureListOffset = static_cast<std::uint32_t>(begin);
    const EndianReader reader(payload, endian);
    if (!tagAt(payload, begin, isNjModelTag) && begin + 16U <= end) {
        const auto modelRelative = reader.try_read_u32(begin).value_or(0U);
        const auto listRelative = reader.try_read_u32(begin + 8U).value_or(0U);
        if (modelRelative > 0U && modelRelative < end - begin
            && tagAt(payload, begin + modelRelative, isNjModelTag) && listRelative > 0U)
            block.textureListOffset = static_cast<std::uint32_t>(std::min<std::uint64_t>(
                static_cast<std::uint64_t>(begin) + listRelative, std::numeric_limits<std::uint32_t>::max()));
    }

    const auto setModelOffset = [&](const std::uint32_t absoluteOffset, std::string layout) {
        block.modelBlockOffset = absoluteOffset;
        block.modelReadOffset = static_cast<std::size_t>(absoluteOffset) - begin;
        block.wrapperLayout = std::move(layout);
    };

    if (tagAt(payload, begin, isNjModelTag)) {
        setModelOffset(static_cast<std::uint32_t>(begin), "raw-nj");
        return;
    }

    const auto relativeModelOffset = EndianReader(payload, endian).try_read_u32(begin);
    if (relativeModelOffset.has_value() && *relativeModelOffset > 0U) {
        const auto absoluteModelOffset = begin + static_cast<std::size_t>(*relativeModelOffset);
        if (absoluteModelOffset < end && tagAt(payload, absoluteModelOffset, isNjModelTag)) {
            setModelOffset(static_cast<std::uint32_t>(absoluteModelOffset), "mld-object-wrapper");
            return;
        }
    }

    constexpr std::size_t kLegacyWrapperTrim = 0x10U;
    if (begin + kLegacyWrapperTrim < end && tagAt(payload, begin + kLegacyWrapperTrim, isNjModelTag)) {
        setModelOffset(static_cast<std::uint32_t>(begin + kLegacyWrapperTrim), "legacy-0x10-wrapper");
        return;
    }

    if (auto modelOffset = findAlignedTag(payload, begin, end, isNjModelTag);
        modelOffset.has_value()) {
        setModelOffset(*modelOffset, "scanned-nj-model");
    }
}

[[nodiscard]] std::vector<ExtractedNjBlock> buildExtractedNjBlocks(
    std::span<const std::uint8_t> payload,
    const std::unordered_set<std::uint32_t>& objectAddresses,
    const std::unordered_set<std::uint32_t>& motionAddresses,
    const std::unordered_set<std::uint32_t>& textureAddresses, const Endian endian,
    const std::set<std::size_t>& independentBoundaries) {
    struct CandidateAddress {
        enum class Kind {
            TextureList,
            Object,
            Motion,
        };

        std::uint32_t offset = 0;
        Kind kind = Kind::Object;
    };

    const auto readTag = [&](const std::uint32_t offset) -> std::optional<std::uint32_t> {
        const auto idx = static_cast<std::size_t>(offset);
        if (idx + 4U > payload.size()) {
            return std::nullopt;
        }
        return common::readU32AtBE(payload, idx);
    };

    std::vector<CandidateAddress> candidates{};
    candidates.reserve(objectAddresses.size() + motionAddresses.size() + textureAddresses.size());
    for (const auto offset : textureAddresses) {
        if (offset > 0U && static_cast<std::size_t>(offset) < payload.size()) {
            candidates.push_back(CandidateAddress{
                .offset = offset,
                .kind = CandidateAddress::Kind::TextureList,
            });
        }
    }
    for (const auto offset : objectAddresses) {
        if (offset > 0U && static_cast<std::size_t>(offset) < payload.size()) {
            candidates.push_back(CandidateAddress{
                .offset = offset,
                .kind = CandidateAddress::Kind::Object,
            });
        }
    }
    for (const auto offset : motionAddresses) {
        if (offset > 0U && static_cast<std::size_t>(offset) < payload.size()) {
            candidates.push_back(CandidateAddress{
                .offset = offset,
                .kind = CandidateAddress::Kind::Motion,
            });
        }
    }

    std::sort(candidates.begin(), candidates.end(), [](const CandidateAddress& a, const CandidateAddress& b) {
        if (a.offset != b.offset) {
            return a.offset < b.offset;
        }
        return static_cast<int>(a.kind) < static_cast<int>(b.kind);
    });
    candidates.erase(std::unique(candidates.begin(), candidates.end(), [](const CandidateAddress& a, const CandidateAddress& b) {
        return a.offset == b.offset;
    }), candidates.end());

    std::vector<ExtractedNjBlock> blocks{};
    blocks.reserve(candidates.size());
    for (std::size_t i = 0; i < candidates.size(); ++i) {
        const auto candidate = candidates[i];
        const auto begin = static_cast<std::size_t>(candidate.offset);
        const auto end = (i + 1 < candidates.size())
            ? static_cast<std::size_t>(candidates[i + 1].offset)
            : payload.size();
        if (begin >= end || begin >= payload.size()) {
            continue;
        }

        bool includesNjtlPrefix = false;
        std::optional<std::uint32_t> sourceObjectAddress{};
        std::size_t effectiveEnd = std::min(end, payload.size());
        if (candidate.kind == CandidateAddress::Kind::Object &&
            i + 1U < candidates.size() &&
            candidates[i + 1U].kind == CandidateAddress::Kind::TextureList) {
            // An MLD object wrapper can own a texture-list prefix followed by its
            // NJCM/GJCM body.  The texture-list address remains an independent
            // resource boundary, but it must not truncate the overlapping object
            // backing view.
            const auto relativeModelOffset = EndianReader(payload, endian).try_read_u32(begin);
            const auto extendedEnd = (i + 2U < candidates.size())
                ? static_cast<std::size_t>(candidates[i + 2U].offset)
                : payload.size();
            if (relativeModelOffset.has_value() && *relativeModelOffset > 0U &&
                static_cast<std::size_t>(*relativeModelOffset) <= payload.size() - begin) {
                const auto absoluteModelOffset = begin + static_cast<std::size_t>(*relativeModelOffset);
                if (absoluteModelOffset >= static_cast<std::size_t>(candidates[i + 1U].offset) &&
                    absoluteModelOffset < extendedEnd &&
                    tagAt(payload, absoluteModelOffset, isNjModelTag)) {
                    effectiveEnd = std::min(extendedEnd, payload.size());
                }
            }
        }
        if (candidate.kind == CandidateAddress::Kind::TextureList && i + 1 < candidates.size()) {
            const auto currentTag = readTag(candidate.offset).value_or(0U);
            const auto nextTag = readTag(candidates[i + 1].offset).value_or(0U);
            const bool currentIsNjtl = isNjTextureListTag(currentTag);
            const bool nextIsNjcm = isNjModelTag(nextTag);
            const bool nextIsObject = candidates[i + 1].kind == CandidateAddress::Kind::Object;
            const auto independent = independentBoundaries.upper_bound(begin);
            const bool sharesView = independent == independentBoundaries.end()
                || *independent > candidates[i + 1].offset;
            if (currentIsNjtl && nextIsNjcm && nextIsObject && sharesView) {
                const auto objectEnd = (i + 2 < candidates.size())
                    ? static_cast<std::size_t>(candidates[i + 2].offset)
                    : payload.size();
                effectiveEnd = std::min(objectEnd, payload.size());
                includesNjtlPrefix = true;
                sourceObjectAddress = candidates[i + 1].offset;
                ++i; // consume the NJCM start with its preceding NJTL as one extracted NJ block.
            }
        }
        if (!sourceObjectAddress.has_value() && candidate.kind == CandidateAddress::Kind::Object) {
            sourceObjectAddress = candidate.offset;
        }
        if (candidate.kind == CandidateAddress::Kind::TextureList && !sourceObjectAddress.has_value()) {
            continue;
        }

        // Address-list candidates alone do not bound a last resource: an
        // archive, ground block, index, or counted list may follow it.
        const auto boundary = independentBoundaries.upper_bound(begin);
        if (boundary != independentBoundaries.end()) effectiveEnd = std::min(effectiveEnd, *boundary);
        if (effectiveEnd <= begin) continue;

        ExtractedNjBlock block{};
        block.kind = candidate.kind == CandidateAddress::Kind::Motion
            ? ExtractedNjBlock::Kind::Motion
            : ExtractedNjBlock::Kind::Object;
        block.offset = candidate.offset;
        block.size = effectiveEnd - begin;
        block.includesNjtlPrefix = includesNjtlPrefix;
        block.sourceObjectAddress = sourceObjectAddress;
        resolveObjectNjLayout(block, payload, begin, effectiveEnd, endian);
        block.nativeSource = detail::describeNativeAsset(payload, { begin, effectiveEnd - begin },
            block.kind == ExtractedNjBlock::Kind::Motion, block.modelBlockOffset, block.textureListOffset,
            block.wrapperLayout == "mld-object-wrapper" || block.wrapperLayout == "legacy-0x10-wrapper", endian);
        if (block.nativeSource.owned) block.size = block.nativeSource.owned->size;
        block.bytes.assign(
            payload.begin() + static_cast<std::ptrdiff_t>(begin),
            payload.begin() + static_cast<std::ptrdiff_t>(begin + block.size));
        blocks.push_back(std::move(block));
    }

    return blocks;
}

[[nodiscard]] const ExtractedNjBlock* findContainingObjectBlock(
    const std::vector<ExtractedNjBlock>& blocks,
    const std::uint32_t objectAddress) {
    for (const auto& block : blocks) {
        if (block.kind != ExtractedNjBlock::Kind::Object) {
            continue;
        }
        if (objectAddress >= block.offset &&
            static_cast<std::uint64_t>(objectAddress) < static_cast<std::uint64_t>(block.offset) + block.size) {
            return &block;
        }
    }
    return nullptr;
}

[[nodiscard]] const ExtractedNjBlock* findMotionBlock(
    const std::vector<ExtractedNjBlock>& blocks,
    const std::uint32_t motionAddress) {
    for (const auto& block : blocks) {
        if (block.kind == ExtractedNjBlock::Kind::Motion && block.offset == motionAddress) {
            return &block;
        }
    }
    return nullptr;
}

struct MotionLayoutResult {
    bool available = false;
    spice::modeling::Animation::MotionTargetLayout layout{};
    std::string diagnostic{};
};

[[nodiscard]] std::uint64_t motionLayoutSignature(
    const spice::modeling::Animation::MotionTargetLayout& layout) {
    constexpr std::uint64_t offsetBasis = 1469598103934665603ULL;
    constexpr std::uint64_t prime = 1099511628211ULL;
    std::uint64_t result = offsetBasis;
    const auto mix = [&](const std::uint32_t value, std::uint64_t& hash) {
        for (unsigned shift = 0; shift < 32U; shift += 8U) {
            hash ^= static_cast<std::uint8_t>((value >> shift) & 0xFFU);
            hash *= prime;
        }
    };
    mix(layout.lane_count(), result);
    for (const auto& lane : layout.lanes) {
        mix(lane.node_index, result);
        mix(lane.vertex_count.value_or(std::numeric_limits<std::uint32_t>::max()), result);
        mix(lane.normal_count.value_or(std::numeric_limits<std::uint32_t>::max()), result);
    }
    return result;
}

[[nodiscard]] MotionLayoutResult deriveMotionTargetLayout(
    const model::MldObjectResource& resource,
    const spice::modeling::File::NinjaMotionKind kind) {
    MotionLayoutResult result{};
    if (!resource.model || !resource.model->model) {
        result.diagnostic = "object resource is not parseable as an NJCM tree";
        return result;
    }

    const auto nodes = resource.model->model->tree_nodes();
    result.layout.lanes.reserve(nodes.size());
    for (std::size_t nodeIndex = 0; nodeIndex < nodes.size(); ++nodeIndex) {
        const auto& node = nodes[nodeIndex];
        if (!node || node->no_animate()) {
            continue;
        }

        spice::modeling::Animation::MotionTargetLane lane{
            .node_index = static_cast<std::uint32_t>(nodeIndex),
        };
        if (kind == spice::modeling::File::NinjaMotionKind::Shape) {
            if (node->attach_address == 0U) {
                lane.vertex_count = 0U;
                lane.normal_count = 0U;
            } else if (!node->attach) {
                result.diagnostic = "animated node attach is not available in a supported representation for NSSM";
                result.layout.lanes.clear();
                return result;
            } else {
                const auto chunkAttach = std::dynamic_pointer_cast<spice::modeling::Mesh::Chunk::ChunkAttach>(
                    node->attach);
                if (!chunkAttach) {
                    result.diagnostic = "animated node uses an unsupported attach representation for NSSM";
                    result.layout.lanes.clear();
                    return result;
                }
                std::uint64_t vertexCount = 0;
                for (const auto& chunk : chunkAttach->vertex_chunks) {
                    if (chunk.has_value()) {
                        vertexCount += chunk->vertices.size();
                    }
                }
                if (vertexCount > std::numeric_limits<std::uint32_t>::max()) {
                    result.diagnostic = "animated node vertex count exceeds the supported range";
                    result.layout.lanes.clear();
                    return result;
                }
                lane.vertex_count = static_cast<std::uint32_t>(vertexCount);
                lane.normal_count = static_cast<std::uint32_t>(vertexCount);
            }
        }
        result.layout.lanes.push_back(std::move(lane));
    }
    result.available = true;
    return result;
}

using SpatialOwnerMap = std::unordered_map<std::uint32_t, std::vector<BlockOwnerRef>>;

[[nodiscard]] std::optional<std::uint16_t> readU16AtLE(std::span<const std::uint8_t> bytes, const std::size_t offset) {
    return EndianReader(bytes, Endian::Little).try_read_u16(offset);
}

[[nodiscard]] std::optional<std::uint16_t> readU16AtBE(std::span<const std::uint8_t> bytes, const std::size_t offset) {
    return EndianReader(bytes, Endian::Big).try_read_u16(offset);
}

[[nodiscard]] std::optional<std::int32_t> readI32AtLE(std::span<const std::uint8_t> bytes, const std::size_t offset) {
    const auto value = common::readU32AtLE(bytes, offset);
    if (!value.has_value()) {
        return std::nullopt;
    }
    return static_cast<std::int32_t>(*value);
}

[[nodiscard]] std::optional<std::int32_t> readI32AtBE(std::span<const std::uint8_t> bytes, const std::size_t offset) {
    const auto value = common::readU32AtBE(bytes, offset);
    if (!value.has_value()) {
        return std::nullopt;
    }
    return static_cast<std::int32_t>(*value);
}

[[nodiscard]] std::string hex32(std::uint32_t value) {
    constexpr char digits[] = "0123456789abcdef";
    std::string result = "0x00000000";
    for (int i = 9; i >= 2; --i) {
        result[static_cast<std::size_t>(i)] = digits[value & 0xFu];
        value >>= 4;
    }
    return result;
}

[[nodiscard]] std::string asciiTagAt(std::span<const std::uint8_t> payload, const std::size_t offset) {
    if (offset + 4U > payload.size()) {
        return {};
    }

    std::string tag{};
    tag.reserve(4U);
    for (std::size_t i = 0; i < 4U; ++i) {
        const unsigned char c = payload[offset + i];
        tag.push_back((c >= 32U && c <= 126U) ? static_cast<char>(c) : '?');
    }
    return tag;
}

[[nodiscard]] std::uint32_t readTagAt(std::span<const std::uint8_t> payload, const std::size_t offset) {
    if (offset + 4U > payload.size()) {
        return 0U;
    }
    return (static_cast<std::uint32_t>(payload[offset]) << 24U) |
        (static_cast<std::uint32_t>(payload[offset + 1U]) << 16U) |
        (static_cast<std::uint32_t>(payload[offset + 2U]) << 8U) |
        static_cast<std::uint32_t>(payload[offset + 3U]);
}

[[nodiscard]] std::optional<model::MldHeader> tryReadMldHeader(
    std::span<const std::uint8_t> payload,
    const Endian endian) {
    if (payload.size() < 0x14U) {
        return std::nullopt;
    }
    const EndianReader reader(payload, endian);
    auto entryCount = reader.try_read_u32(0x00U);
    auto index = reader.try_read_u32(0x04U);
    auto fxn = reader.try_read_u32(0x08U);
    auto real = reader.try_read_u32(0x0CU);
    auto texture = reader.try_read_u32(0x10U);
    if (!entryCount.has_value() || !index.has_value() || !fxn.has_value() || !real.has_value() || !texture.has_value()) {
        return std::nullopt;
    }
    return model::MldHeader{
        .entryCount = *entryCount,
        .indexTableOffset = *index,
        .functionParametersOffset = *fxn,
        .realDataOffset = *real,
        .textureTableOffset = *texture,
    };
}

[[nodiscard]] bool isPlausibleMldHeader(std::span<const std::uint8_t> payload, const model::MldHeader& header) {
    constexpr std::size_t entrySize = 0x68U;
    const auto tableOffset = static_cast<std::size_t>(header.indexTableOffset);
    const auto count = static_cast<std::size_t>(header.entryCount);
    if (tableOffset < 0x14U || tableOffset > payload.size() || count > ((payload.size() - tableOffset) / entrySize)) {
        return false;
    }
    return true;
}

[[nodiscard]] std::optional<Endian> detectMldEndian(std::span<const std::uint8_t> payload) {
    const auto littleHeader = tryReadMldHeader(payload, Endian::Little);
    const auto bigHeader = tryReadMldHeader(payload, Endian::Big);
    const bool littleOk = littleHeader.has_value() && isPlausibleMldHeader(payload, *littleHeader);
    const bool bigOk = bigHeader.has_value() && isPlausibleMldHeader(payload, *bigHeader);
    if (littleOk && bigOk) {
        return littleHeader->entryCount < bigHeader->entryCount ? Endian::Little : Endian::Big;
    }
    if (littleOk) {
        return Endian::Little;
    }
    if (bigOk) {
        return Endian::Big;
    }
    return std::nullopt;
}

[[nodiscard]] std::string endianName(const Endian endian) {
    return endian == Endian::Little ? "little" : "big";
}

[[nodiscard]] std::string readFixedAsciiName(std::span<const std::uint8_t> bytes,
    const std::size_t offset,
    const std::size_t maxLength) {
    std::string out{};
    if (offset >= bytes.size()) {
        return out;
    }

    const auto end = std::min(bytes.size(), offset + maxLength);
    for (std::size_t i = offset; i < end; ++i) {
        const auto ch = bytes[i];
        if (ch == 0U) {
            break;
        }
        if (std::isprint(static_cast<unsigned char>(ch)) == 0) {
            break;
        }
        out.push_back(static_cast<char>(ch));
    }
    return out;
}

void copyRange(std::vector<std::uint8_t>& out,
    const std::span<const std::uint8_t> bytes,
    const std::size_t offset,
    const std::size_t size)
{
    if (offset <= bytes.size() && size <= bytes.size() - offset) {
        out.assign(bytes.begin() + static_cast<std::ptrdiff_t>(offset),
            bytes.begin() + static_cast<std::ptrdiff_t>(offset + size));
    }
}

void addTextureListDiagnostic(model::MldTextureListResource& resource,
    const model::MldDiagnostic::Severity severity,
    std::string message,
    const std::size_t offset)
{
    resource.diagnostics.push_back(model::MldDiagnostic{
        .severity = severity,
        .message = std::move(message),
        .sourceOffset = static_cast<std::uint32_t>(std::min<std::size_t>(offset, UINT32_MAX)),
        .scope = model::MldDiagnosticScope::Resource,
        .resourceKind = model::MldResourceKind::TextureList,
    });
}

[[nodiscard]] model::MldTextureListResource parseTextureListResource(
    const std::span<const std::uint8_t> payload,
    const std::uint32_t texturesPointer,
    const Endian endian)
{
    constexpr std::uint32_t kNjtlTag = 0x4E4A544CU;
    constexpr std::uint32_t kGjtlTag = 0x474A544CU;
    constexpr std::size_t textureRecordStride = 12U;
    model::MldTextureListResource resource{};
    resource.sourceAddress = texturesPointer;
    std::size_t njtlOffset = static_cast<std::size_t>(texturesPointer);
    if (njtlOffset > payload.size() || 8U > payload.size() - njtlOffset) {
        resource.status = model::MldResourceStatus::Failed;
        addTextureListDiagnostic(resource, model::MldDiagnostic::Severity::Error,
            "Texture-list pointer is outside the decoded MLD payload.", njtlOffset);
        return resource;
    }

    const EndianReader reader(payload, endian);
    copyRange(resource.sourceBytes, payload, njtlOffset, 12U);
    auto tag = readTagAt(payload, njtlOffset);
    if (tag != kNjtlTag && tag != kGjtlTag) {
        const auto wrappedNjtlPointer = reader.try_read_u32(njtlOffset + 0x08U).value_or(0U);
        const auto wrappedTag = wrappedNjtlPointer != 0U
            && static_cast<std::size_t>(wrappedNjtlPointer) + 16U <= payload.size()
            ? readTagAt(payload, wrappedNjtlPointer)
            : 0U;
        if (wrappedTag == kNjtlTag || wrappedTag == kGjtlTag) {
            resource.layout = model::MldTextureListLayout::Wrapper;
            resource.wrapperRange = model::MldByteRange{njtlOffset, 12U};
            copyRange(resource.wrapperBytes, payload, njtlOffset, 12U);
            njtlOffset = static_cast<std::size_t>(wrappedNjtlPointer);
            tag = wrappedTag;
        }
    }
    if (tag != kNjtlTag && tag != kGjtlTag) {
        const auto count = reader.try_read_u32(njtlOffset + 4U);
        if (count.has_value() &&
            njtlOffset + 8U + (static_cast<std::size_t>(*count) * textureRecordStride) <= payload.size()) {
            resource.layout = model::MldTextureListLayout::CountedRecords;
            resource.resolvedListOffset = texturesPointer;
            resource.declaredCount = *count;
            resource.listRange = {njtlOffset, 8U + static_cast<std::size_t>(*count) * textureRecordStride};
            copyRange(resource.listBytes, payload, resource.listRange.offset, resource.listRange.size);
            resource.entries.reserve(*count);
            for (std::uint32_t i = 0; i < *count; ++i) {
                const auto recordOffset = njtlOffset + 8U + static_cast<std::size_t>(i) * textureRecordStride;
                model::MldTextureListEntry entry{};
                entry.ordinal = i;
                entry.recordRange = {recordOffset, textureRecordStride};
                copyRange(entry.rawRecordBytes, payload, recordOffset, textureRecordStride);
                const auto namePointer = reader.try_read_u32(
                    recordOffset);
                if (!namePointer.has_value() || *namePointer == 0U ||
                    static_cast<std::size_t>(*namePointer) >= payload.size()) {
                    resource.status = model::MldResourceStatus::Partial;
                    addTextureListDiagnostic(resource, model::MldDiagnostic::Severity::Warning,
                        "Counted texture-list record has an invalid name pointer.", recordOffset);
                    resource.entries.push_back(std::move(entry));
                    continue;
                }
                entry.rawNamePointer = *namePointer;
                entry.name = readFixedAsciiName(payload, *namePointer, payload.size() - *namePointer);
                auto nameSize = entry.name.size();
                if (static_cast<std::size_t>(*namePointer) + nameSize < payload.size() &&
                    payload[static_cast<std::size_t>(*namePointer) + nameSize] == 0U)
                    ++nameSize;
                entry.nameRange = model::MldByteRange{*namePointer, nameSize};
                copyRange(entry.rawNameBytes, payload, *namePointer, nameSize);
                resource.entries.push_back(std::move(entry));
            }
            if (resource.status == model::MldResourceStatus::Empty)
                resource.status = model::MldResourceStatus::Complete;
            resource.sourceBytes = resource.listBytes;
            return resource;
        }
    }

    if (tag != kNjtlTag && tag != kGjtlTag) {
        resource.status = model::MldResourceStatus::Failed;
        addTextureListDiagnostic(resource, model::MldDiagnostic::Severity::Error,
            "Texture-list pointer does not identify a supported list, wrapper, or counted table.", njtlOffset);
        return resource;
    }
    resource.resolvedListOffset = static_cast<std::uint32_t>(njtlOffset);
    if (resource.layout != model::MldTextureListLayout::Wrapper) {
        resource.layout = tag == kNjtlTag
            ? model::MldTextureListLayout::Njtl
            : model::MldTextureListLayout::Gjtl;
    }

    const auto blockSize = reader.try_read_u32(njtlOffset + 4U);
    const auto count = reader.try_read_u32(njtlOffset + 12U);
    if (!blockSize.has_value() || !count.has_value()) {
        resource.status = model::MldResourceStatus::Failed;
        addTextureListDiagnostic(resource, model::MldDiagnostic::Severity::Error,
            "Texture-list header has an invalid size or record count.", njtlOffset);
        return resource;
    }
    resource.declaredSize = *blockSize;
    resource.declaredCount = *count;

    constexpr std::size_t blockHeaderSize = 8U;
    constexpr std::size_t textureRecordTableOffset = 8U;
    constexpr std::size_t textureRecordSize = 12U;
    const std::size_t payloadStart = njtlOffset + blockHeaderSize;
    if (payloadStart > payload.size() || *blockSize > payload.size() - payloadStart) {
        resource.status = model::MldResourceStatus::Failed;
        addTextureListDiagnostic(resource, model::MldDiagnostic::Severity::Error,
            "Texture-list declared payload exceeds file bounds.", njtlOffset + 4U);
        return resource;
    }

    const std::size_t payloadSize = *blockSize;
    resource.listRange = {njtlOffset, blockHeaderSize + payloadSize};
    copyRange(resource.listBytes, payload, resource.listRange.offset, resource.listRange.size);
    const auto texturePayload = std::span<const std::uint8_t>(
        payload.data() + static_cast<std::ptrdiff_t>(payloadStart),
        payloadSize);

    const EndianReader textureReader(texturePayload, endian);
    if (texturePayload.size() < textureRecordTableOffset
        || *count > (texturePayload.size() - textureRecordTableOffset) / textureRecordSize) {
        resource.status = model::MldResourceStatus::Partial;
        addTextureListDiagnostic(resource, model::MldDiagnostic::Severity::Warning,
            "Texture-list record table overruns the declared chunk.", payloadStart);
        return resource;
    }
    resource.entries.reserve(*count);
    for (std::uint32_t i = 0; i < *count; ++i) {
        const std::size_t recordOffset = textureRecordTableOffset + (static_cast<std::size_t>(i) * textureRecordSize);
        model::MldTextureListEntry entry{};
        entry.ordinal = i;
        entry.recordRange = {payloadStart + recordOffset, textureRecordSize};
        if (recordOffset > texturePayload.size() || textureRecordSize > texturePayload.size() - recordOffset) {
            resource.status = model::MldResourceStatus::Partial;
            addTextureListDiagnostic(resource, model::MldDiagnostic::Severity::Warning,
                "Texture-list record table overruns the declared chunk.", payloadStart + recordOffset);
            resource.entries.push_back(std::move(entry));
            continue;
        }
        copyRange(entry.rawRecordBytes, payload, entry.recordRange.offset, textureRecordSize);
        const auto namePointer = textureReader.try_read_u32(recordOffset);
        if (!namePointer.has_value() || *namePointer == 0U ||
            static_cast<std::size_t>(*namePointer) >= texturePayload.size()) {
            resource.status = model::MldResourceStatus::Partial;
            addTextureListDiagnostic(resource, model::MldDiagnostic::Severity::Warning,
                "Texture-list record has an invalid payload-relative name pointer.",
                payloadStart + recordOffset);
            resource.entries.push_back(std::move(entry));
            continue;
        }
        entry.rawNamePointer = *namePointer;
        entry.name = readFixedAsciiName(texturePayload, *namePointer,
            texturePayload.size() - *namePointer);
        auto nameSize = entry.name.size();
        if (static_cast<std::size_t>(*namePointer) + nameSize < texturePayload.size() &&
            texturePayload[static_cast<std::size_t>(*namePointer) + nameSize] == 0U)
            ++nameSize;
        entry.nameRange = model::MldByteRange{payloadStart + *namePointer, nameSize};
        copyRange(entry.rawNameBytes, payload, entry.nameRange->offset, nameSize);
        resource.entries.push_back(std::move(entry));
    }

    if (resource.status == model::MldResourceStatus::Empty)
        resource.status = model::MldResourceStatus::Complete;
    const auto sourceOffset = static_cast<std::size_t>(resource.sourceAddress);
    const auto sourceEnd = resource.listRange.end();
    if (sourceEnd >= sourceOffset)
        copyRange(resource.sourceBytes, payload, sourceOffset, sourceEnd - sourceOffset);
    return resource;
}

[[nodiscard]] ParsedEntryListItem makeEntryListItem(const model::IndexEntry& entry,
    const std::map<std::uint32_t, model::MldTextureListResource>& textureLists) {
    ParsedEntryListItem item{};
    item.tableIndex = entry.tableIndex;
    item.entryId = entry.entryId;
    item.tblId = entry.tblId;
    item.fxnName = entry.fxnName;
    item.objectCount = entry.objectCount;
    item.groundCount = entry.groundCount;
    item.motionCount = entry.motionCount;
    item.texturesPointer = entry.texturesPointer;
    item.groundLinks = entry.groundLinks ? entry.groundLinks->values : std::vector<std::uint32_t>{};
    item.paramList2 = entry.paramList2 ? entry.paramList2->values : std::vector<std::uint32_t>{};
    item.functionParameters = entry.functionParameters ? entry.functionParameters->values : std::vector<std::uint32_t>{};
    item.objectAddresses = entry.objectAddresses ? entry.objectAddresses->values : std::vector<std::uint32_t>{};
    item.groundAddresses = entry.groundAddresses ? entry.groundAddresses->values : std::vector<std::uint32_t>{};
    item.motionAddresses = entry.motionAddresses ? entry.motionAddresses->values : std::vector<std::uint32_t>{};
    const auto textureList = textureLists.find(entry.texturesPointer);
    if (textureList != textureLists.end()) {
        item.textureNames.reserve(textureList->second.entries.size());
        for (const auto& texture : textureList->second.entries)
            item.textureNames.push_back(texture.name);
    }
    item.textureCount = item.textureNames.size();
    return item;
}

[[nodiscard]] bool isNjLikeTag(const std::string& tag) {
    return tag == "NJCM" ||
        tag == "GJCM" ||
        tag == "NJTL" ||
        tag == "GJTL";
}

[[nodiscard]] bool isPlausibleBlockSize(
    std::span<const std::uint8_t> payload,
    const std::size_t offset,
    const std::uint32_t size) {
    if (size < 0x10U || offset > payload.size()) {
        return false;
    }
    return static_cast<std::size_t>(size) <= payload.size() - offset;
}

[[nodiscard]] std::optional<std::size_t> nextCandidateAfter(
    const std::vector<std::uint32_t>& candidateOffsets,
    const std::uint32_t offset) {
    const auto it = std::upper_bound(candidateOffsets.begin(), candidateOffsets.end(), offset);
    if (it == candidateOffsets.end()) {
        return std::nullopt;
    }
    return static_cast<std::size_t>(*it);
}

void appendProbeValue(
    std::vector<std::pair<std::string, std::string>>& probe,
    std::string key,
    std::string value) {
    probe.emplace_back(std::move(key), std::move(value));
}

void appendProbeValue(
    std::vector<std::pair<std::string, std::string>>& probe,
    std::string key,
    const std::optional<std::uint32_t>& value) {
    appendProbeValue(probe, std::move(key), value.has_value() ? hex32(*value) : std::string("unreadable"));
}

void appendProbeValue(
    std::vector<std::pair<std::string, std::string>>& probe,
    std::string key,
    const std::optional<std::int32_t>& value) {
    appendProbeValue(probe, std::move(key), value.has_value() ? std::to_string(*value) : std::string("unreadable"));
}

void appendProbeValue(
    std::vector<std::pair<std::string, std::string>>& probe,
    std::string key,
    const std::optional<std::uint16_t>& value) {
    appendProbeValue(probe, std::move(key), value.has_value() ? std::to_string(*value) : std::string("unreadable"));
}

void appendProbeValue(
    std::vector<std::pair<std::string, std::string>>& probe,
    std::string key,
    const std::optional<float>& value) {
    appendProbeValue(probe, std::move(key), value.has_value() ? std::to_string(*value) : std::string("unreadable"));
}

[[nodiscard]] bool offsetInBlock(
    const std::size_t target,
    const std::size_t blockOffset,
    const std::size_t blockSize) {
    return target >= blockOffset && target < blockOffset + blockSize;
}

void appendGobjNodeProbe(
    const std::span<const std::uint8_t> payload,
    ExtractedMldSpatialBlock& block,
    const std::size_t nodeOffset,
    const std::string& prefix) {
    appendProbeValue(block.headerProbe, prefix + ".offset", hex32(static_cast<std::uint32_t>(nodeOffset)));
    if (nodeOffset + 0x34U > payload.size()) {
        appendProbeValue(block.headerProbe, prefix + ".status", "out_of_bounds");
        return;
    }

    const auto dataPtrLe = common::readU32AtLE(payload, nodeOffset);
    const auto dataPtrBe = common::readU32AtBE(payload, nodeOffset);
    const auto childPtrLe = common::readU32AtLE(payload, nodeOffset + 0x2CU);
    const auto childPtrBe = common::readU32AtBE(payload, nodeOffset + 0x2CU);
    const auto siblingPtrLe = common::readU32AtLE(payload, nodeOffset + 0x30U);
    const auto siblingPtrBe = common::readU32AtBE(payload, nodeOffset + 0x30U);

    appendProbeValue(block.headerProbe, prefix + ".data_ptr_le", dataPtrLe);
    appendProbeValue(block.headerProbe, prefix + ".data_ptr_be", dataPtrBe);
    appendProbeValue(block.headerProbe, prefix + ".child_ptr_le", childPtrLe);
    appendProbeValue(block.headerProbe, prefix + ".child_ptr_be", childPtrBe);
    appendProbeValue(block.headerProbe, prefix + ".sibling_ptr_le", siblingPtrLe);
    appendProbeValue(block.headerProbe, prefix + ".sibling_ptr_be", siblingPtrBe);

    if (dataPtrLe.has_value() && *dataPtrLe > 0U) {
        const auto target = nodeOffset + static_cast<std::size_t>(*dataPtrLe);
        appendProbeValue(block.headerProbe, prefix + ".data_target_le", hex32(static_cast<std::uint32_t>(target)));
        appendProbeValue(block.headerProbe, prefix + ".data_target_le_in_block",
            offsetInBlock(target, block.offset, block.size) ? "true" : "false");
    }
    if (childPtrLe.has_value() && *childPtrLe > 0U) {
        const auto target = nodeOffset + 0x2CU + static_cast<std::size_t>(*childPtrLe);
        appendProbeValue(block.headerProbe, prefix + ".child_target_le", hex32(static_cast<std::uint32_t>(target)));
        appendProbeValue(block.headerProbe, prefix + ".child_target_le_in_block",
            offsetInBlock(target, block.offset, block.size) ? "true" : "false");
    }
    if (siblingPtrLe.has_value() && *siblingPtrLe > 0U) {
        const auto target = nodeOffset + 0x30U + static_cast<std::size_t>(*siblingPtrLe);
        appendProbeValue(block.headerProbe, prefix + ".sibling_target_le", hex32(static_cast<std::uint32_t>(target)));
        appendProbeValue(block.headerProbe, prefix + ".sibling_target_le_in_block",
            offsetInBlock(target, block.offset, block.size) ? "true" : "false");
    }
    if (dataPtrBe.has_value() && *dataPtrBe > 0U) {
        const auto target = nodeOffset + 4U + static_cast<std::size_t>(*dataPtrBe);
        appendProbeValue(block.headerProbe, prefix + ".data_target_be_rel_field", hex32(static_cast<std::uint32_t>(target)));
        appendProbeValue(block.headerProbe, prefix + ".data_target_be_rel_field_in_block",
            offsetInBlock(target, block.offset, block.size) ? "true" : "false");
    }
    if (childPtrBe.has_value() && *childPtrBe > 0U) {
        const auto target = nodeOffset + 0x2CU + static_cast<std::size_t>(*childPtrBe);
        appendProbeValue(block.headerProbe, prefix + ".child_target_be_rel_field", hex32(static_cast<std::uint32_t>(target)));
        appendProbeValue(block.headerProbe, prefix + ".child_target_be_rel_field_in_block",
            offsetInBlock(target, block.offset, block.size) ? "true" : "false");
    }
    if (siblingPtrBe.has_value() && *siblingPtrBe > 0U) {
        const auto target = nodeOffset + 0x30U + static_cast<std::size_t>(*siblingPtrBe);
        appendProbeValue(block.headerProbe, prefix + ".sibling_target_be_rel_field", hex32(static_cast<std::uint32_t>(target)));
        appendProbeValue(block.headerProbe, prefix + ".sibling_target_be_rel_field_in_block",
            offsetInBlock(target, block.offset, block.size) ? "true" : "false");
    }
}

void appendSpatialHeaderProbe(
    const std::span<const std::uint8_t> payload,
    ExtractedMldSpatialBlock& block,
    const std::optional<std::size_t> nextCandidate) {
    appendProbeValue(block.headerProbe, "tag", block.tag.empty() ? std::string("unreadable") : block.tag);
    appendProbeValue(block.headerProbe, "size_le", common::readU32AtLE(payload, static_cast<std::size_t>(block.offset) + 4U));
    appendProbeValue(block.headerProbe, "size_be", common::readU32AtBE(payload, static_cast<std::size_t>(block.offset) + 4U));
    if (nextCandidate.has_value()) {
        appendProbeValue(block.headerProbe, "next_candidate_offset", hex32(static_cast<std::uint32_t>(*nextCandidate)));
        appendProbeValue(block.headerProbe, "next_candidate_delta", std::to_string(*nextCandidate - block.offset));
    }

    if (block.kind == ExtractedMldSpatialBlock::Kind::Grnd) {
        const std::size_t inner = static_cast<std::size_t>(block.offset) + 0x10U;
        appendProbeValue(block.headerProbe, "grnd.inner_header_offset", hex32(static_cast<std::uint32_t>(inner)));
        if (inner + 0x1CU <= payload.size()) {
            const auto relTriSets = readI32AtBE(payload, inner);
            const auto relQuads = readI32AtBE(payload, inner + 4U);
            appendProbeValue(block.headerProbe, "grnd.rel_tri_sets", relTriSets);
            appendProbeValue(block.headerProbe, "grnd.rel_quad_registry", relQuads);
            if (relTriSets.has_value()) {
                appendProbeValue(block.headerProbe, "grnd.tri_sets_offset",
                    hex32(static_cast<std::uint32_t>(static_cast<std::int64_t>(inner) + *relTriSets)));
            }
            if (relQuads.has_value()) {
                appendProbeValue(block.headerProbe, "grnd.quad_registry_offset",
                    hex32(static_cast<std::uint32_t>(static_cast<std::int64_t>(inner) + *relQuads + 4)));
            }
            appendProbeValue(block.headerProbe, "grnd.center_x", common::readF32AtBE(payload, inner + 8U));
            appendProbeValue(block.headerProbe, "grnd.center_z", common::readF32AtBE(payload, inner + 0x0CU));
            appendProbeValue(block.headerProbe, "grnd.grid_x", readU16AtBE(payload, inner + 0x10U));
            appendProbeValue(block.headerProbe, "grnd.grid_z", readU16AtBE(payload, inner + 0x12U));
            appendProbeValue(block.headerProbe, "grnd.cell_size_x", readU16AtBE(payload, inner + 0x14U));
            appendProbeValue(block.headerProbe, "grnd.cell_size_z", readU16AtBE(payload, inner + 0x16U));
            appendProbeValue(block.headerProbe, "grnd.triangle_set_count", readU16AtBE(payload, inner + 0x18U));
            appendProbeValue(block.headerProbe, "grnd.quad_count", readU16AtBE(payload, inner + 0x1AU));
        } else {
            appendProbeValue(block.headerProbe, "grnd.inner_header_status", "out_of_bounds");
        }
    }

    if (block.kind == ExtractedMldSpatialBlock::Kind::Gobj ||
        block.kind == ExtractedMldSpatialBlock::Kind::UnknownObject) {
        appendGobjNodeProbe(payload, block, block.offset, "node_at_block_start");
        appendGobjNodeProbe(payload, block, static_cast<std::size_t>(block.offset) + 0x10U, "node_at_0x10");
    }
}

[[nodiscard]] std::vector<ExtractedMldSpatialBlock> buildExtractedSpatialBlocks(
    std::span<const std::uint8_t> payload,
    const Endian endian,
    const std::unordered_set<std::uint32_t>& groundAddresses,
    const std::unordered_set<std::uint32_t>& objectAddresses,
    const std::unordered_set<std::uint32_t>& motionAddresses,
    const std::unordered_set<std::uint32_t>& textureAddresses,
    const SpatialOwnerMap& groundOwners,
    const SpatialOwnerMap& objectOwners) {
    std::vector<std::uint32_t> candidateOffsets{};
    candidateOffsets.reserve(groundAddresses.size() + objectAddresses.size() + motionAddresses.size() + textureAddresses.size());
    const auto appendCandidate = [&](const std::uint32_t offset) {
        if (offset > 0U && static_cast<std::size_t>(offset) < payload.size()) {
            candidateOffsets.push_back(offset);
        }
    };
    for (const auto offset : groundAddresses) {
        appendCandidate(offset);
    }
    for (const auto offset : objectAddresses) {
        appendCandidate(offset);
    }
    for (const auto offset : motionAddresses) {
        appendCandidate(offset);
    }
    for (const auto offset : textureAddresses) {
        appendCandidate(offset);
    }
    std::sort(candidateOffsets.begin(), candidateOffsets.end());
    candidateOffsets.erase(std::unique(candidateOffsets.begin(), candidateOffsets.end()), candidateOffsets.end());

    std::vector<ExtractedMldSpatialBlock> blocks{};
    blocks.reserve(groundAddresses.size() + objectAddresses.size());

    const auto appendBlock = [&](const std::uint32_t offset, const bool isGround) {
        if (offset == 0U || static_cast<std::size_t>(offset) >= payload.size()) {
            return;
        }

        const auto begin = static_cast<std::size_t>(offset);
        const std::string tag = asciiTagAt(payload, begin);
        if (!isGround && isNjLikeTag(tag)) {
            return;
        }

        const auto nextCandidate = nextCandidateAfter(candidateOffsets, offset);
        std::size_t size = 0U;
        std::string sizeSource{};

        if (tag == "GRND" || tag == "GOBJ") {
            // Both byte orders may give in-range lengths. Use the same
            // file order as the decoder and the raw data block inventory.
            const auto declared = EndianReader(payload, endian).try_read_u32(begin + 4U);
            if (declared && isPlausibleBlockSize(payload, begin, *declared)) {
                size = *declared;
                sizeSource = endian == spice::root::Endian::Big ? "header_be" : "header_le";
            }
        }

        if (size == 0U && nextCandidate.has_value() && *nextCandidate > begin) {
            size = *nextCandidate - begin;
            sizeSource = "next_candidate";
        }
        if (size == 0U) {
            return;
        }

        ExtractedMldSpatialBlock block{};
        block.offset = offset;
        block.size = size;
        block.endian = endian;
        block.tag = tag;
        block.sizeSource = sizeSource;
        if (tag == "GOBJ") {
            block.kind = ExtractedMldSpatialBlock::Kind::Gobj;
            if (isGround) {
                if (const auto owners = groundOwners.find(offset); owners != groundOwners.end()) {
                    block.owners = owners->second;
                }
            } else if (const auto owners = objectOwners.find(offset); owners != objectOwners.end()) {
                block.owners = owners->second;
            }
        } else if (isGround) {
            block.kind = tag == "GRND"
                ? ExtractedMldSpatialBlock::Kind::Grnd
                : ExtractedMldSpatialBlock::Kind::UnknownGround;
            if (const auto owners = groundOwners.find(offset); owners != groundOwners.end()) {
                block.owners = owners->second;
            }
        } else {
            block.kind = tag == "GOBJ"
                ? ExtractedMldSpatialBlock::Kind::Gobj
                : ExtractedMldSpatialBlock::Kind::UnknownObject;
            if (const auto owners = objectOwners.find(offset); owners != objectOwners.end()) {
                block.owners = owners->second;
            }
        }

        block.bytes.assign(
            payload.begin() + static_cast<std::ptrdiff_t>(begin),
            payload.begin() + static_cast<std::ptrdiff_t>(begin + size));
        appendSpatialHeaderProbe(payload, block, nextCandidate);
        blocks.push_back(std::move(block));
    };

    for (const auto offset : groundAddresses) {
        appendBlock(offset, true);
    }
    for (const auto offset : objectAddresses) {
        appendBlock(offset, false);
    }

    std::sort(blocks.begin(), blocks.end(), [](const auto& a, const auto& b) {
        if (a.offset != b.offset) {
            return a.offset < b.offset;
        }
        return static_cast<int>(a.kind) < static_cast<int>(b.kind);
    });
    return blocks;
}

class CollisionEntryHandler final : public EntryHandler {
public:
    [[nodiscard]] bool canHandle(const std::string_view fxnName) const override {
        const auto normalized = normalizeFxnName(fxnName);
        return normalized == "wall" ||
            normalized == "walluv" ||
            normalized == "hasigo1" ||
            normalized == "hasigo2";
    }

    void parse(const RawEntry& entry, model::WorldModel& out) const override {
        model::CollisionVolume collision{};
        collision.sourceEntryId = entry.sourceEntryId;
        collision.fxnName = std::string(entry.fxnName);
        collision.tblId = entry.tblId;
        collision.transform = entry.transform;
        collision.objectAddresses = entry.objectAddresses;
        out.collisions.push_back(std::move(collision));
    }
};

class TriggerEntryHandler final : public EntryHandler {
public:
    [[nodiscard]] bool canHandle(const std::string_view fxnName) const override {
        const auto normalized = normalizeFxnName(fxnName);
        return normalized == "treasure" ||
            normalized == "goscript" ||
            normalized == "wallmot";
    }

    void parse(const RawEntry& entry, model::WorldModel& out) const override {
        model::TriggerVolume trigger{};
        trigger.sourceEntryId = entry.sourceEntryId;
        trigger.fxnName = std::string(entry.fxnName);
        trigger.tblId = entry.tblId;
        trigger.transform = entry.transform;
        trigger.objectAddresses = entry.objectAddresses;
        out.triggers.push_back(std::move(trigger));
    }
};

void appendListIfPresent(model::MldFile& file, std::shared_ptr<model::U32List>& list) {
    if (!list || list->pointer == 0U || !list->valid) {
        return;
    }
    const auto [existing, inserted] = file.u32Lists.emplace(list->pointer, list);
    if (!inserted) {
        list = existing->second;
    }
}

[[nodiscard]] model::MldRawDataBlock::Kind blockKindForTag(const std::string& tag) {
    if (tag == "GRND") {
        return model::MldRawDataBlock::Kind::Grnd;
    }
    if (tag == "GOBJ") {
        return model::MldRawDataBlock::Kind::Gobj;
    }
    if (isNjLikeTag(tag)) {
        return model::MldRawDataBlock::Kind::Ninja;
    }
    return model::MldRawDataBlock::Kind::Unknown;
}

void appendRawDataBlock(
    model::MldFile& file,
    std::span<const std::uint8_t> payload,
    const std::uint32_t offset,
    const Endian endian) {
    if (offset == 0U || static_cast<std::size_t>(offset) >= payload.size()) {
        return;
    }
    const auto existing = std::find_if(file.rawDataBlocks.begin(), file.rawDataBlocks.end(), [&](const model::MldRawDataBlock& item) {
        return item.offset == offset;
    });
    if (existing != file.rawDataBlocks.end()) {
        return;
    }

    const auto begin = static_cast<std::size_t>(offset);
    const auto tag = asciiTagAt(payload, begin);
    std::size_t size = 0U;
    if (tag == "GRND" || tag == "GOBJ") {
        const EndianReader reader(payload, endian);
        const auto declaredSize = reader.try_read_u32(begin + 4U);
        if (declaredSize.has_value() && isPlausibleBlockSize(payload, begin, *declaredSize)) {
            size = static_cast<std::size_t>(*declaredSize);
        }
    }
    if (size == 0U) {
        size = std::min<std::size_t>(0x40U, payload.size() - begin);
    }

    model::MldRawDataBlock block{};
    block.kind = blockKindForTag(tag);
    block.offset = offset;
    block.size = size;
    block.tag = tag;
    block.bytes.assign(
        payload.begin() + static_cast<std::ptrdiff_t>(begin),
        payload.begin() + static_cast<std::ptrdiff_t>(begin + size));
    file.rawDataBlocks.push_back(std::move(block));
}

[[nodiscard]] model::MldFile parseMldFilePayload(
    std::span<const std::uint8_t> payload,
    const ParseOptions& options) {
    model::MldFile file{};
    file.originalBytes.assign(payload.begin(), payload.end());

    if (payload.empty()) {
        file.parseDiagnostics.push_back({
            .severity = model::MldDiagnostic::Severity::Error,
            .message = "Input buffer is empty.",
        });
        return file;
    }
    if (payload.size() < 0x14U) {
        file.parseDiagnostics.push_back({
            .severity = model::MldDiagnostic::Severity::Error,
            .message = "MLD header too small.",
        });
        return file;
    }

    const auto endian = detectMldEndian(payload);
    if (!endian.has_value()) {
        file.parseDiagnostics.push_back({
            .severity = model::MldDiagnostic::Severity::Error,
            .message = "Could not detect MLD endian from entry count and entry table bounds.",
        });
        return file;
    }
    file.endian = *endian;
    file.sourcePlatform = *endian == Endian::Little
        ? model::TargetPlatform::Dreamcast
        : model::TargetPlatform::GameCube;
    file.parseDiagnostics.push_back({
        .severity = model::MldDiagnostic::Severity::Info,
        .message = "Detected " + endianName(*endian) + "-endian MLD.",
    });

    const auto header = tryReadMldHeader(payload, *endian);
    if (!header.has_value() || !isPlausibleMldHeader(payload, *header)) {
        file.parseDiagnostics.push_back({
            .severity = model::MldDiagnostic::Severity::Error,
            .message = "MLD header failed validation after endian detection.",
        });
        return file;
    }
    file.header = *header;

    constexpr std::size_t entrySize = 0x68U;
    const auto entryTableOffset = static_cast<std::size_t>(file.header.indexTableOffset);
    file.entries.reserve(file.header.entryCount);
    for (std::size_t i = 0; i < file.header.entryCount; ++i) {
        const auto entryOffset = entryTableOffset + (i * entrySize);
        std::vector<std::string> warnings{};
        auto entryOpt = model::parseIndexEntry(payload, i, entryOffset, *endian,
            [&](const Vec3& value) {
                return applyCoordinates(value, options.coordinates);
            },
            [&](const std::string& message) {
                warnings.push_back(message);
            });

        for (const auto& warning : warnings) {
            file.parseDiagnostics.push_back({
                .severity = model::MldDiagnostic::Severity::Warning,
                .message = warning,
                .sourceOffset = static_cast<std::uint32_t>(entryOffset),
            });
        }
        if (!entryOpt.has_value()) {
            file.parseDiagnostics.push_back({
                .severity = model::MldDiagnostic::Severity::Error,
                .message = "Entry " + std::to_string(i) + " malformed or truncated.",
                .sourceOffset = static_cast<std::uint32_t>(entryOffset),
            });
            continue;
        }

        const EndianReader reader(payload, *endian);
        model::MldIndexEntryRecord record{};
        record.groundLinksPointer = reader.read_u32(entryOffset + 0x08U);
        record.paramList2Pointer = reader.read_u32(entryOffset + 0x0CU);
        record.functionParametersPointer = reader.read_u32(entryOffset + 0x10U);
        record.objectAddressesPointer = reader.read_u32(entryOffset + 0x14U);
        record.groundAddressesPointer = reader.read_u32(entryOffset + 0x18U);
        record.motionAddressesPointer = reader.read_u32(entryOffset + 0x1CU);
        record.rawBytes.assign(
            payload.begin() + static_cast<std::ptrdiff_t>(entryOffset),
            payload.begin() + static_cast<std::ptrdiff_t>(entryOffset + entrySize));
        record.entry = std::move(*entryOpt);

        appendListIfPresent(file, record.entry.groundLinks);
        appendListIfPresent(file, record.entry.paramList2);
        appendListIfPresent(file, record.entry.functionParameters);
        appendListIfPresent(file, record.entry.objectAddresses);
        appendListIfPresent(file, record.entry.groundAddresses);
        appendListIfPresent(file, record.entry.motionAddresses);

        if (!options.entryListOnly && record.entry.objectAddresses) {
            for (const auto address : record.entry.objectAddresses->values) {
                appendRawDataBlock(file, payload, address, *endian);
            }
        }
        if (!options.entryListOnly && record.entry.groundAddresses) {
            for (const auto address : record.entry.groundAddresses->values) {
                appendRawDataBlock(file, payload, address, *endian);
            }
        }
        if (!options.entryListOnly && record.entry.motionAddresses) {
            for (const auto address : record.entry.motionAddresses->values) {
                appendRawDataBlock(file, payload, address, *endian);
            }
        }
        if (!options.entryListOnly) {
            appendRawDataBlock(file, payload, record.entry.texturesPointer, *endian);
        }

        file.entries.push_back(std::move(record));
    }

    if (!options.entryListOnly &&
        static_cast<std::size_t>(file.header.textureTableOffset) < payload.size()) {
        file.textureArchive = parseMldTextureArchive(payload, static_cast<std::size_t>(file.header.textureTableOffset), *endian);
    }

    return file;
}

[[nodiscard]] std::uint64_t hashBytes(const std::span<const std::uint8_t> bytes) {
    std::uint64_t hash = 1469598103934665603ULL;
    for (const auto value : bytes) {
        hash ^= value;
        hash *= 1099511628211ULL;
    }
    return hash;
}

void addCanonicalDiagnostic(model::MldFile& file,
    const model::MldDiagnostic::Severity severity,
    std::string message,
    const std::optional<std::uint32_t> sourceOffset = std::nullopt) {
    file.parseDiagnostics.push_back(model::MldDiagnostic{
        .severity = severity,
        .message = message,
        .sourceOffset = sourceOffset,
    });
}

[[nodiscard]] std::shared_ptr<const spice::modeling::File::ModelFile> readCanonicalModel(
    const ExtractedNjBlock& block) {
    std::vector<std::size_t> offsets{};
    if (block.modelReadOffset.has_value()) {
        offsets.push_back(*block.modelReadOffset);
    }
    offsets.push_back(0U);
    offsets.push_back(0x10U);
    std::sort(offsets.begin(), offsets.end());
    offsets.erase(std::unique(offsets.begin(), offsets.end()), offsets.end());
    for (const auto offset : offsets) {
        if (offset >= block.bytes.size()) {
            continue;
        }
        try {
            const auto bytes = asByteSpan(block.bytes).subspan(offset);
            return std::make_shared<const spice::modeling::File::ModelFile>(
                spice::modeling::File::ModelFile::read_from_bytes(bytes));
        } catch (const std::exception&) {
        }
    }
    return {};
}

void buildCanonicalRanges(model::MldFile& file) {
    struct Range {
        std::size_t begin = 0;
        std::size_t end = 0;
    };
    std::vector<Range> known{};
    const auto addRange = [&](const std::size_t offset, const std::size_t size) {
        if (size == 0U || offset >= file.decodedBytes.size()) {
            return;
        }
        known.push_back(Range{offset, std::min(file.decodedBytes.size(), offset + size)});
    };
    addRange(0U, 0x14U);
    addRange(file.header.indexTableOffset, static_cast<std::size_t>(file.header.entryCount) * 0x68U);
    for (const auto& [_, list] : file.u32Lists) {
        if (list) {
            addRange(list->pointer, 4U + list->values.size() * 4U);
        }
    }
    for (const auto& [_, resource] : file.objectResources) {
        addRange(resource.blockOffset, resource.blockSize);
    }
    for (const auto& [_, resource] : file.motionResources) {
        addRange(resource.blockOffset, resource.blockSize);
    }
    for (const auto& [_, resource] : file.groundResources) {
        addRange(resource.sourceAddress, resource.blockSize);
    }
    for (const auto& [_, resource] : file.textureListResources) {
        if (resource.wrapperRange.has_value())
            addRange(resource.wrapperRange->offset, resource.wrapperRange->size);
        addRange(resource.listRange.offset, resource.listRange.size);
        for (const auto& entry : resource.entries)
            if (entry.nameRange.has_value())
                addRange(entry.nameRange->offset, entry.nameRange->size);
    }
    if (file.textureArchive.has_value()) {
        addRange(file.textureArchive->archiveStartOffset,
            file.textureArchive->archiveEndOffset - file.textureArchive->archiveStartOffset);
    }
    std::sort(known.begin(), known.end(), [](const auto& a, const auto& b) {
        return a.begin < b.begin || (a.begin == b.begin && a.end < b.end);
    });
    std::vector<Range> merged{};
    for (const auto& range : known) {
        if (merged.empty() || range.begin > merged.back().end) {
            merged.push_back(range);
        } else {
            merged.back().end = std::max(merged.back().end, range.end);
        }
    }

    file.sourceRanges.clear();
    file.paddingAndUnknownRanges.clear();
    std::size_t cursor = 0U;
    for (const auto& range : merged) {
        if (cursor < range.begin) {
            model::MldUnknownRange unknown{
                .offset = cursor,
                .size = range.begin - cursor,
                .label = "unclassified",
                .pinned = true,
            };
            unknown.bytes.assign(
                file.decodedBytes.begin() + static_cast<std::ptrdiff_t>(unknown.offset),
                file.decodedBytes.begin() + static_cast<std::ptrdiff_t>(unknown.offset + unknown.size));
            file.paddingAndUnknownRanges.push_back(std::move(unknown));
            file.sourceRanges.push_back(model::MldSourceRange{
                .offset = cursor,
                .size = range.begin - cursor,
                .label = "unclassified",
                .known = false,
                .pinned = true,
            });
        }
        file.sourceRanges.push_back(model::MldSourceRange{
            .offset = range.begin,
            .size = range.end - range.begin,
            .label = "known",
            .known = true,
        });
        cursor = std::max(cursor, range.end);
    }
    if (cursor < file.decodedBytes.size()) {
        model::MldUnknownRange unknown{
            .offset = cursor,
            .size = file.decodedBytes.size() - cursor,
            .label = "unclassified",
            .pinned = true,
        };
        unknown.bytes.assign(file.decodedBytes.begin() + static_cast<std::ptrdiff_t>(cursor), file.decodedBytes.end());
        file.paddingAndUnknownRanges.push_back(std::move(unknown));
        file.sourceRanges.push_back(model::MldSourceRange{
            .offset = cursor,
            .size = file.decodedBytes.size() - cursor,
            .label = "unclassified",
            .known = false,
            .pinned = true,
        });
    }
}

} // namespace

model::MldFile MldParser::parseBytes(
    const std::span<const std::uint8_t> mldBytes,
    const MldParseOptions& options) const {
    model::MldFile file{};
    if (options.preserveSourceBytes) {
        file.sourceBytes.assign(mldBytes.begin(), mldBytes.end());
    }

    std::vector<std::uint8_t> decoded{};
    std::span<const std::uint8_t> payload = mldBytes;
    if (spice::compression::aklz::isAklz(mldBytes)) {
        const auto decompressed = spice::compression::aklz::decompress(mldBytes);
        if (!decompressed.ok()) {
            file.sourceWasCompressedAklz = true;
            file.parseStatus = model::MldParseStatus::Failed;
            addCanonicalDiagnostic(file, model::MldDiagnostic::Severity::Error,
                "AKLZ decompression failed: " + std::string(spice::compression::aklz::errorToString(decompressed.error)));
            return file;
        }
        decoded = decompressed.bytes;
        payload = decoded;
        file.sourceWasCompressedAklz = true;
    }

    ParseOptions sourceOptions{};
    sourceOptions.buildBlenderIntermediateIr = false;
    sourceOptions.emitFxnHistogram = false;
    sourceOptions.entryListOnly = !options.parseResources;
    file = parseMldFilePayload(payload, sourceOptions);
    file.sourceWasCompressedAklz = spice::compression::aklz::isAklz(mldBytes);
    if (options.preserveSourceBytes) {
        file.sourceBytes.assign(mldBytes.begin(), mldBytes.end());
    }
    file.decodedBytes.assign(payload.begin(), payload.end());
    file.originalBytes = file.decodedBytes;
    if (file.entries.size() != file.header.entryCount
        || !detectMldEndian(payload).has_value()) {
        file.parseStatus = model::MldParseStatus::Failed;
        addCanonicalDiagnostic(file, model::MldDiagnostic::Severity::Error, "Failed to parse MLD index entries.");
        return file;
    }

    if (!options.parseResources) {
        file.parseStatus = std::any_of(file.parseDiagnostics.begin(), file.parseDiagnostics.end(), [](const auto& diagnostic) {
            return diagnostic.severity != model::MldDiagnostic::Severity::Info;
        }) ? model::MldParseStatus::Partial : model::MldParseStatus::Complete;
        return file;
    }

    std::unordered_set<std::uint32_t> objectAddresses{};
    std::unordered_set<std::uint32_t> groundAddresses{};
    std::unordered_set<std::uint32_t> motionAddresses{};
    std::unordered_set<std::uint32_t> textureAddresses{};
    SpatialOwnerMap groundOwners{};
    SpatialOwnerMap objectOwners{};
    struct CachedMotionProbe {
        spice::modeling::Animation::MotionTargetLayout layout{};
        spice::modeling::File::AnimationProbeResult probe{};
    };
    std::map<std::pair<std::uint32_t, spice::modeling::File::NinjaMotionKind>, MotionLayoutResult>
        targetLayoutCache{};
    std::map<std::pair<std::uint32_t, std::uint64_t>, std::vector<CachedMotionProbe>>
        motionProbeCache{};

    for (const auto& record : file.entries) {
        const auto& entry = record.entry;
        if (entry.objectAddresses) {
            for (const auto address : entry.objectAddresses->values) {
                if (address != 0U) {
                    objectAddresses.insert(address);
                    objectOwners[address].push_back(BlockOwnerRef{
                        .sourceEntryId = entry.entryId,
                        .tableIndex = entry.tableIndex,
                        .fxnName = entry.fxnName,
                        .role = "object",
                    });
                }
            }
        }
        if (entry.groundAddresses) {
            for (const auto address : entry.groundAddresses->values) {
                if (address != 0U) {
                    groundAddresses.insert(address);
                    groundOwners[address].push_back(BlockOwnerRef{
                        .sourceEntryId = entry.entryId,
                        .tableIndex = entry.tableIndex,
                        .fxnName = entry.fxnName,
                        .role = "ground",
                    });
                }
            }
        }
        if (entry.motionAddresses) {
            for (const auto address : entry.motionAddresses->values) {
                if (address != 0U) {
                    motionAddresses.insert(address);
                }
            }
        }
        if (entry.texturesPointer != 0U) {
            textureAddresses.insert(entry.texturesPointer);
        }
    }

    std::set<std::size_t> independentBoundaries{ payload.size(), 0x14U, file.header.indexTableOffset };
    for (const auto address : groundAddresses) independentBoundaries.insert(address);
    for (const auto& [address, list] : file.u32Lists) independentBoundaries.insert(address);
    if (file.header.textureTableOffset != 0U && file.header.textureTableOffset < payload.size())
        independentBoundaries.insert(file.header.textureTableOffset);
    const auto njBlocks = buildExtractedNjBlocks(payload, objectAddresses, motionAddresses, textureAddresses,
        file.endian, independentBoundaries);
    for (const auto address : textureAddresses)
        file.textureListResources.emplace(address, parseTextureListResource(payload, address, file.endian));
    for (const auto& block : njBlocks) {
        if (block.kind == ExtractedNjBlock::Kind::Object) {
            const auto sourceAddress = block.sourceObjectAddress.value_or(block.offset);
            model::MldObjectResource resource{};
            resource.sourceAddress = sourceAddress;
            resource.blockOffset = block.offset;
            resource.blockSize = block.size;
            resource.nativeSource = block.nativeSource;
            resource.includesNjtlPrefix = block.includesNjtlPrefix;
            resource.modelBlockOffset = block.modelBlockOffset;
            resource.modelReadOffset = block.modelReadOffset;
            resource.textureListOffset = block.textureListOffset;
            if (block.textureListOffset.has_value() && !file.textureListResources.contains(*block.textureListOffset))
                file.textureListResources.emplace(*block.textureListOffset,
                    parseTextureListResource(payload, *block.textureListOffset, file.endian));
            resource.wrapperLayout = block.wrapperLayout;
            resource.rawBytes = block.bytes;
            resource.originalSemanticHash = hashBytes(resource.rawBytes);
            resource.model = readCanonicalModel(block);
            resource.originalModel = resource.model;
            resource.status = resource.model
                ? model::MldResourceStatus::Complete
                : model::MldResourceStatus::Partial;
            if (!resource.model) {
                resource.diagnostics.push_back(model::MldDiagnostic{
                    .severity = model::MldDiagnostic::Severity::Warning,
                    .message = "Existing SpiceModeling reader could not decode the object resource.",
                    .sourceOffset = sourceAddress,
                });
            }
            for (const auto& message : resource.nativeSource.diagnostics)
                resource.diagnostics.push_back({ model::MldDiagnostic::Severity::Warning, message, sourceAddress });
            if (!resource.nativeSource.owned || !resource.nativeSource.diagnostics.empty())
                resource.status = model::MldResourceStatus::Partial;
            file.objectResources.emplace(sourceAddress, std::move(resource));
        } else {
            model::MldMotionResource resource{};
            resource.sourceAddress = block.offset;
            resource.blockOffset = block.offset;
            resource.blockSize = block.size;
            resource.nativeSource = block.nativeSource;
            resource.rawBytes = block.bytes;
            resource.structure = spice::modeling::File::AnimationFile::parse_structure(
                asByteSpan(resource.rawBytes));
            switch (resource.structure.status) {
            case spice::modeling::File::NinjaMotionParseStatus::Complete:
                resource.status = model::MldResourceStatus::Complete;
                break;
            case spice::modeling::File::NinjaMotionParseStatus::Partial:
                resource.status = model::MldResourceStatus::Partial;
                break;
            default:
                resource.status = resource.rawBytes.empty()
                    ? model::MldResourceStatus::Failed
                    : model::MldResourceStatus::Partial;
                break;
            }
            for (const auto& diagnostic : resource.structure.diagnostics) {
                resource.diagnostics.push_back(model::MldDiagnostic{
                    .severity = diagnostic.error
                        ? model::MldDiagnostic::Severity::Warning
                        : model::MldDiagnostic::Severity::Info,
                    .message = diagnostic.message,
                    .sourceOffset = diagnostic.offset.has_value()
                        ? std::optional<std::uint32_t>(block.offset + *diagnostic.offset)
                        : std::optional<std::uint32_t>(block.offset),
                });
            }
            for (const auto& message : resource.nativeSource.diagnostics)
                resource.diagnostics.push_back({ model::MldDiagnostic::Severity::Warning, message, block.offset });
            if (!resource.nativeSource.owned || !resource.nativeSource.diagnostics.empty())
                resource.status = model::MldResourceStatus::Partial;
            file.motionResources.emplace(block.offset, std::move(resource));
        }
    }

    const auto spatialBlocks = buildExtractedSpatialBlocks(
        payload, file.endian, groundAddresses, objectAddresses, motionAddresses, textureAddresses,
        groundOwners, objectOwners);
    GrndParser grndParser{};
    GobjParser gobjParser{};
    for (const auto& block : spatialBlocks) {
        if (block.kind != ExtractedMldSpatialBlock::Kind::Grnd &&
            block.kind != ExtractedMldSpatialBlock::Kind::Gobj) {
            continue;
        }
        model::MldGroundResource resource{};
        resource.sourceAddress = block.offset;
        resource.blockSize = block.size;
        resource.tag = block.tag;
        resource.rawBytes = block.bytes;
        if (block.kind == ExtractedMldSpatialBlock::Kind::Grnd) {
            resource.kind = model::MldGroundResource::Kind::Grnd;
            auto parsed = grndParser.decode(block.bytes, block.offset, block.endian);
            resource.grnd = std::move(parsed.data);
            const auto coverage = resource.grnd->coverage;
            resource.status = coverage == model::GroundCoverage::Complete || coverage == model::GroundCoverage::Empty
                ? model::MldResourceStatus::Complete
                : model::MldResourceStatus::Partial;
            resource.originalSemanticHash = model::semanticHash(*resource.grnd);
            for (const auto& message : parsed.diagnostics) {
                resource.diagnostics.push_back(model::MldDiagnostic{
                    .severity = resource.status == model::MldResourceStatus::Complete ? model::MldDiagnostic::Severity::Info : model::MldDiagnostic::Severity::Warning,
                    .message = message,
                    .sourceOffset = block.offset,
                });
            }
        } else {
            resource.kind = model::MldGroundResource::Kind::Gobj;
            auto parsed = gobjParser.decode(block.bytes, block.offset, block.endian);
            resource.gobj = std::move(parsed.data);
            const auto coverage = resource.gobj->coverage;
            resource.status = coverage == model::GroundCoverage::Complete || coverage == model::GroundCoverage::Empty
                ? model::MldResourceStatus::Complete
                : model::MldResourceStatus::Partial;
            resource.originalSemanticHash = model::semanticHash(*resource.gobj);
            for (const auto& message : parsed.diagnostics) {
                resource.diagnostics.push_back(model::MldDiagnostic{
                    .severity = resource.status == model::MldResourceStatus::Complete ? model::MldDiagnostic::Severity::Info : model::MldDiagnostic::Severity::Warning,
                    .message = message,
                    .sourceOffset = block.offset,
                });
            }
        }
        file.groundResources.emplace(block.offset, std::move(resource));
    }

    for (const auto& record : file.entries) {
        const auto& entry = record.entry;
        if (!entry.motionAddresses) {
            continue;
        }
        for (std::size_t slot = 0; slot < entry.motionAddresses->values.size(); ++slot) {
            const auto motionAddress = entry.motionAddresses->values[slot];
            if (motionAddress == 0U) {
                continue;
            }

            model::MldEntryMotionRelation relation{
                .tableIndex = entry.tableIndex,
                .sourceEntryId = entry.entryId,
                .motionSlot = slot,
                .motionAddress = motionAddress,
            };
            const auto block = findMotionBlock(njBlocks, motionAddress);
            auto resource = file.motionResources.find(motionAddress);
            if (block == nullptr || resource == file.motionResources.end()) {
                relation.status = model::MldMotionRelationStatus::TargetUnavailable;
                file.motionRelations.push_back(std::move(relation));
                addCanonicalDiagnostic(file, model::MldDiagnostic::Severity::Warning,
                    "Motion slot points to a missing structural resource.", motionAddress);
                continue;
            }

            relation.motionKind = resource->second.structure.header.kind;
            if (relation.motionKind == spice::modeling::File::NinjaMotionKind::Camera) {
                relation.scope = model::MldMotionRelationScope::NoObjectTarget;
                relation.status = model::MldMotionRelationStatus::Camera;
                spice::modeling::Animation::MotionTargetLayout cameraLayout{};
                cameraLayout.lanes.push_back(spice::modeling::Animation::MotionTargetLane{.node_index = 0U});
                const auto signature = motionLayoutSignature(cameraLayout);
                const auto existing = std::find_if(
                    resource->second.variants.begin(), resource->second.variants.end(),
                    [&](const auto& item) {
                        return item.targetLayoutSignature == signature &&
                            item.targetLayout == cameraLayout && !item.shortRot;
                    });
                auto probe = spice::modeling::File::AnimationProbeResult{};
                probe.valid = existing != resource->second.variants.end();
                if (!probe.valid) {
                    probe = spice::modeling::File::AnimationFile::probe_from_bytes(
                        asByteSpan(block->bytes), cameraLayout,
                        spice::modeling::Animation::EulerRecordWidth::Full32);
                }
                if (!probe.valid) {
                    resource->second.diagnostics.push_back(model::MldDiagnostic{
                        .severity = model::MldDiagnostic::Severity::Warning,
                        .message = "Failed to validate NCAM: " + probe.failure_reason,
                        .sourceOffset = motionAddress,
                    });
                } else if (existing == resource->second.variants.end()) {
                    try {
                        const auto parsed = spice::modeling::File::AnimationFile::read_from_bytes(
                            asByteSpan(block->bytes), cameraLayout,
                            spice::modeling::Animation::EulerRecordWidth::Full32);
                        resource->second.variants.push_back(model::MldMotionVariant{
                            .nodeCount = cameraLayout.lane_count(),
                            .shortRot = false,
                            .targetLayoutSignature = signature,
                            .targetLayout = cameraLayout,
                            .motion = std::make_shared<const spice::modeling::Animation::Motion>(parsed.animation),
                            .originalSemanticHash = hashBytes(resource->second.rawBytes),
                        });
                        resource->second.variants.back().originalMotion = resource->second.variants.back().motion;
                    } catch (const std::exception& ex) {
                        resource->second.diagnostics.push_back(model::MldDiagnostic{
                            .severity = model::MldDiagnostic::Severity::Warning,
                            .message = "Failed to decode NCAM: " + std::string(ex.what()),
                            .sourceOffset = motionAddress,
                        });
                    }
                }
                file.motionRelations.push_back(std::move(relation));
                continue;
            }

            if (relation.motionKind != spice::modeling::File::NinjaMotionKind::Node &&
                relation.motionKind != spice::modeling::File::NinjaMotionKind::Shape) {
                relation.scope = model::MldMotionRelationScope::StructuralOnly;
                relation.status = model::MldMotionRelationStatus::NoCompatibleTarget;
                file.motionRelations.push_back(std::move(relation));
                continue;
            }

            relation.scope = model::MldMotionRelationScope::SameEntryObjectList;

            if (entry.objectAddresses) {
                relation.targetCandidates.reserve(entry.objectAddresses->values.size());
                for (std::size_t objectSlot = 0; objectSlot < entry.objectAddresses->values.size(); ++objectSlot) {
                    const auto objectAddress = entry.objectAddresses->values[objectSlot];
                    model::MldMotionTargetCandidate candidate{
                        .objectSlot = objectSlot,
                        .objectAddress = objectAddress,
                    };
                    const auto object = file.objectResources.find(objectAddress);
                    if (objectAddress == 0U || object == file.objectResources.end()) {
                        candidate.diagnostic = objectAddress == 0U
                            ? "object slot is null"
                            : "object resource is missing";
                        relation.targetCandidates.push_back(std::move(candidate));
                        continue;
                    }

                    const auto layoutKey = std::pair{objectAddress, relation.motionKind};
                    auto layoutFound = targetLayoutCache.find(layoutKey);
                    if (layoutFound == targetLayoutCache.end()) {
                        layoutFound = targetLayoutCache.emplace(
                            layoutKey, deriveMotionTargetLayout(object->second, relation.motionKind)).first;
                    }
                    const auto& layout = layoutFound->second;
                    candidate.targetAvailable = layout.available;
                    candidate.diagnostic = layout.diagnostic;
                    if (!layout.available) {
                        relation.targetCandidates.push_back(std::move(candidate));
                        continue;
                    }
                    candidate.targetLayoutSignature = motionLayoutSignature(layout.layout);
                    auto variant = std::find_if(
                        resource->second.variants.begin(), resource->second.variants.end(),
                        [&](const auto& item) {
                            return item.targetLayoutSignature == candidate.targetLayoutSignature &&
                                item.targetLayout == layout.layout && !item.shortRot;
                        });
                    if (variant == resource->second.variants.end()) {
                        const auto probeKey = std::pair{motionAddress, candidate.targetLayoutSignature};
                        auto& cachedProbes = motionProbeCache[probeKey];
                        const auto cached = std::find_if(cachedProbes.begin(), cachedProbes.end(), [&](const auto& item) {
                            return item.layout == layout.layout;
                        });
                        spice::modeling::File::AnimationProbeResult probe{};
                        if (cached != cachedProbes.end()) {
                            probe = cached->probe;
                        } else {
                            probe = spice::modeling::File::AnimationFile::probe_from_bytes(
                                asByteSpan(block->bytes), layout.layout,
                                spice::modeling::Animation::EulerRecordWidth::Full32);
                            cachedProbes.push_back(CachedMotionProbe{layout.layout, probe});
                        }
                        candidate.compatible = probe.valid;
                        if (!probe.valid) {
                            candidate.diagnostic = probe.failure_reason;
                            relation.targetCandidates.push_back(std::move(candidate));
                            continue;
                        }
                    } else {
                        candidate.compatible = true;
                    }
                    if (variant == resource->second.variants.end()) {
                        try {
                            const auto parsed = spice::modeling::File::AnimationFile::read_from_bytes(
                                asByteSpan(block->bytes), layout.layout,
                                spice::modeling::Animation::EulerRecordWidth::Full32);
                            resource->second.variants.push_back(model::MldMotionVariant{
                                .nodeCount = layout.layout.lane_count(),
                                .shortRot = false,
                                .targetLayoutSignature = candidate.targetLayoutSignature,
                                .targetLayout = layout.layout,
                                .motion = std::make_shared<const spice::modeling::Animation::Motion>(parsed.animation),
                                .originalSemanticHash = hashBytes(resource->second.rawBytes),
                            });
                            resource->second.variants.back().originalMotion = resource->second.variants.back().motion;
                            variant = std::prev(resource->second.variants.end());
                        } catch (const std::exception& ex) {
                            candidate.compatible = false;
                            candidate.diagnostic = ex.what();
                            relation.targetCandidates.push_back(std::move(candidate));
                            continue;
                        }
                    }
                    candidate.motionVariantIndex = static_cast<std::size_t>(
                        std::distance(resource->second.variants.begin(), variant));
                    relation.targetCandidates.push_back(std::move(candidate));
                }
            }

            std::vector<std::size_t> compatibleCandidates{};
            bool hasUnavailableCandidate = relation.targetCandidates.empty();
            for (std::size_t i = 0; i < relation.targetCandidates.size(); ++i) {
                const auto& candidate = relation.targetCandidates[i];
                if (candidate.compatible) {
                    compatibleCandidates.push_back(i);
                }
                hasUnavailableCandidate = hasUnavailableCandidate || !candidate.targetAvailable;
            }
            if (compatibleCandidates.size() == 1U) {
                relation.status = model::MldMotionRelationStatus::Unique;
                relation.resolvedCandidateIndex = compatibleCandidates.front();
                const auto& candidate = relation.targetCandidates[compatibleCandidates.front()];
                const auto& variant = resource->second.variants[*candidate.motionVariantIndex];
                file.animationBindings.push_back(model::MldAnimationBinding{
                    .tableIndex = entry.tableIndex,
                    .sourceEntryId = entry.entryId,
                    .motionSlot = slot,
                    .motionAddress = motionAddress,
                    .objectAddress = candidate.objectAddress,
                    .nodeCount = variant.nodeCount,
                    .shortRot = false,
                    .motionVariantIndex = *candidate.motionVariantIndex,
                    .scope = model::MldMotionRelationScope::SameEntryObjectList,
                });
            } else if (compatibleCandidates.size() > 1U) {
                relation.status = model::MldMotionRelationStatus::Ambiguous;
            } else {
                relation.status = hasUnavailableCandidate
                    ? model::MldMotionRelationStatus::TargetUnavailable
                    : model::MldMotionRelationStatus::NoCompatibleTarget;
            }
            file.motionRelations.push_back(std::move(relation));
        }
    }

    for (auto& [_, resource] : file.motionResources) {
        if (resource.status == model::MldResourceStatus::Complete &&
            (resource.structure.header.kind == spice::modeling::File::NinjaMotionKind::Unknown ||
             resource.variants.empty()))
            resource.status = model::MldResourceStatus::Partial;
    }

    const auto markResourceDiagnostics = [](auto& resources, const model::MldResourceKind kind) {
        for (auto& [_, resource] : resources) {
            for (auto& diagnostic : resource.diagnostics) {
                diagnostic.scope = model::MldDiagnosticScope::Resource;
                diagnostic.resourceKind = kind;
            }
        }
    };
    markResourceDiagnostics(file.objectResources, model::MldResourceKind::Object);
    markResourceDiagnostics(file.motionResources, model::MldResourceKind::Motion);
    markResourceDiagnostics(file.groundResources, model::MldResourceKind::Ground);
    markResourceDiagnostics(file.textureListResources, model::MldResourceKind::TextureList);

    const auto mergeAssetStatus = [&](const model::MldResourceStatus status) {
        const auto rank = [](const model::MldResourceStatus value) {
            switch (value) {
            case model::MldResourceStatus::Failed: return 3;
            case model::MldResourceStatus::Partial: return 2;
            case model::MldResourceStatus::Complete: return 1;
            default: return 0;
            }
        };
        if (rank(status) > rank(file.assetStatus))
            file.assetStatus = status;
    };
    for (const auto& [_, resource] : file.objectResources) mergeAssetStatus(resource.status);
    for (const auto& [_, resource] : file.motionResources) mergeAssetStatus(resource.status);
    for (const auto& [_, resource] : file.groundResources) mergeAssetStatus(resource.status);
    for (const auto& [_, resource] : file.textureListResources) mergeAssetStatus(resource.status);
    if (file.textureArchive.has_value()) mergeAssetStatus(file.textureArchive->status);

    buildCanonicalRanges(file);
    file.parseStatus = std::any_of(file.parseDiagnostics.begin(), file.parseDiagnostics.end(), [](const auto& diagnostic) {
        return diagnostic.severity != model::MldDiagnostic::Severity::Info;
    }) ? model::MldParseStatus::Partial : model::MldParseStatus::Complete;
    return file;
}

model::MldFile MldParser::parseFile(std::span<const std::uint8_t> mldBytes, const ParseOptions& options) const {
    (void)options;
    return parseBytes(mldBytes);
}

ParseResult MldParser::project(const model::MldFile& file, const ParseOptions& options) const {
    ParseResult result{};
    result.coordinatePolicy = options.coordinates;
    const auto payload = std::span<const std::uint8_t>(file.decodedBytes.data(), file.decodedBytes.size());

    const auto appendDiagnostics = [&](const std::vector<model::MldDiagnostic>& diagnostics) {
        for (const auto& diagnostic : diagnostics) {
            ParseDiagnostic::Severity severity = ParseDiagnostic::Severity::Info;
            if (diagnostic.severity == model::MldDiagnostic::Severity::Warning) {
                severity = ParseDiagnostic::Severity::Warning;
            } else if (diagnostic.severity == model::MldDiagnostic::Severity::Error) {
                severity = ParseDiagnostic::Severity::Error;
            }
            result.diagnostics.push_back(ParseDiagnostic{ .severity = severity, .message = diagnostic.message });
        }
    };
    appendDiagnostics(file.parseDiagnostics);
    for (const auto& [_, resource] : file.objectResources) appendDiagnostics(resource.diagnostics);
    for (const auto& [_, resource] : file.motionResources) appendDiagnostics(resource.diagnostics);
    for (const auto& [_, resource] : file.groundResources) appendDiagnostics(resource.diagnostics);
    for (const auto& [_, resource] : file.textureListResources) appendDiagnostics(resource.diagnostics);
    if (file.textureArchive.has_value()) {
        appendDiagnostics(file.textureArchive->diagnostics);
        for (const auto& entry : file.textureArchive->entries) appendDiagnostics(entry.diagnostics);
    }
    if (file.parseStatus == model::MldParseStatus::Failed) {
        if (result.diagnostics.empty()) {
            result.diagnostics.push_back(ParseDiagnostic{
                .severity = ParseDiagnostic::Severity::Error,
                .message = "Cannot project an unparsed MLD file.",
            });
        }
        return result;
    }

    result.textureArchive = file.textureArchive;
    result.entryList.reserve(file.entries.size());
    for (const auto& record : file.entries) {
        result.entryList.push_back(makeEntryListItem(record.entry, file.textureListResources));
    }

    std::unordered_map<std::string, std::size_t> histogram{};
    const bool useEntryIdFilter = !options.filterEntryIdList.empty();
    const std::unordered_set<std::uint32_t> selectedEntryIds(
        options.filterEntryIdList.begin(), options.filterEntryIdList.end());
    const auto normalizedFilterFxn = useEntryIdFilter ? std::string{} : normalizeFxnName(options.filterFxnName);
    const bool useFxnFilter = !useEntryIdFilter && !normalizedFilterFxn.empty();
    const auto selected = [&](const model::IndexEntry& entry) {
        return useEntryIdFilter
            ? selectedEntryIds.contains(entry.entryId)
            : (!useFxnFilter || normalizeFxnName(entry.fxnName) == normalizedFilterFxn);
    };

    if (options.entryListOnly) {
        if (options.emitFxnHistogram) {
            for (const auto& record : file.entries) {
                addHistogram(histogram, options, record.entry.fxnName);
            }
        }
    } else {
        const std::array<std::unique_ptr<EntryHandler>, 2> handlers{
            std::make_unique<CollisionEntryHandler>(),
            std::make_unique<TriggerEntryHandler>(),
        };
        for (const auto& record : file.entries) {
            const auto& entry = record.entry;
            if (!selected(entry)) {
                continue;
            }
            addHistogram(histogram, options, entry.fxnName);

            auto nonzeroValues = [](const std::shared_ptr<model::U32List>& list) {
                std::vector<std::uint32_t> values{};
                if (list) {
                    std::copy_if(list->values.begin(), list->values.end(), std::back_inserter(values),
                        [](const std::uint32_t value) { return value != 0U; });
                }
                return values;
            };
            const auto objectAddresses = nonzeroValues(entry.objectAddresses);
            const auto groundAddresses = nonzeroValues(entry.groundAddresses);
            const auto entryOffset = static_cast<std::size_t>(file.header.indexTableOffset) + entry.tableIndex * 0x68U;
            std::span<const std::uint8_t> rawPayload{};
            if (entryOffset <= payload.size() && 0x68U <= payload.size() - entryOffset) {
                rawPayload = payload.subspan(entryOffset, 0x68U);
            }

            RawEntry rawEntry{
                .sourceEntryId = entry.entryId,
                .fxnName = entry.fxnName,
                .tblId = entry.tblId,
                .transform = entry.transform,
                .objectAddresses = objectAddresses,
                .payload = rawPayload,
            };
            result.rawEntries.push_back(ParsedRawEntry{
                .tableIndex = entry.tableIndex,
                .sourceEntryId = entry.entryId,
                .fxnName = entry.fxnName,
                .tblId = entry.tblId,
                .transform = entry.transform,
                .functionParameters = entry.functionParameters ? entry.functionParameters->values : std::vector<std::uint32_t>{},
                .objectAddresses = objectAddresses,
                .groundAddresses = groundAddresses,
                .motionAddresses = entry.motionAddresses ? entry.motionAddresses->values : std::vector<std::uint32_t>{},
                .payload = std::vector<std::uint8_t>(rawPayload.begin(), rawPayload.end()),
            });

            bool classified = false;
            for (const auto& handler : handlers) {
                if (handler->canHandle(entry.fxnName)) {
                    handler->parse(rawEntry, result.world);
                    classified = true;
                    break;
                }
            }
            const auto normalized = normalizeFxnName(entry.fxnName);
            if (normalized == "treasure" || normalized == "goscript" || normalized == "wallmot") {
                result.searchWorld.regions.push_back(EncounterOrTriggerRegion{
                    .sourceEntryId = entry.entryId,
                    .fxnName = entry.fxnName,
                    .tblId = entry.tblId,
                    .transform = entry.transform,
                });
            }
            if (!classified && options.preserveUnknownEntries) {
                result.world.unknownEntries.push_back(UnknownEntry{
                    .sourceEntryId = entry.entryId,
                    .fxnName = entry.fxnName,
                    .tblId = entry.tblId,
                    .transform = entry.transform,
                    .rawPayload = record.rawBytes,
                });
            }
        }

        for (const auto& [address, resource] : file.objectResources) {
            result.extractedNjBlocks.push_back(ExtractedNjBlock{
                .kind = ExtractedNjBlock::Kind::Object,
                .offset = resource.blockOffset,
                .size = resource.blockSize,
                .includesNjtlPrefix = resource.includesNjtlPrefix,
                .sourceObjectAddress = resource.sourceAddress,
                .modelBlockOffset = resource.modelBlockOffset,
                .modelReadOffset = resource.modelReadOffset,
                .textureListOffset = resource.textureListOffset,
                .wrapperLayout = resource.wrapperLayout,
                .nativeSource = resource.nativeSource,
                .bytes = resource.rawBytes,
            });
            auto& projected = result.extractedNjBlocks.back();
            projected.decodedModel = resource.model;
            if (resource.textureListOffset.has_value()) {
                const auto list = file.textureListResources.find(*resource.textureListOffset);
                if (list != file.textureListResources.end()) {
                    projected.textureNames.emplace();
                    projected.textureListValid = list->second.status == model::MldResourceStatus::Complete;
                    for (const auto& texture : list->second.entries) projected.textureNames->push_back(texture.name);
                }
            }
        }
        for (const auto& [address, resource] : file.motionResources) {
            result.extractedNjBlocks.push_back(ExtractedNjBlock{
                .kind = ExtractedNjBlock::Kind::Motion,
                .offset = resource.blockOffset,
                .size = resource.blockSize,
                .nativeSource = resource.nativeSource,
                .bytes = resource.rawBytes,
            });
        }
        std::sort(result.extractedNjBlocks.begin(), result.extractedNjBlocks.end(), [](const auto& lhs, const auto& rhs) {
            return lhs.offset < rhs.offset || (lhs.offset == rhs.offset && lhs.kind < rhs.kind);
        });

        for (const auto& binding : file.animationBindings) {
            const auto resource = file.motionResources.find(binding.motionAddress);
            if (resource == file.motionResources.end() || binding.motionVariantIndex >= resource->second.variants.size()) {
                continue;
            }
            const auto& variant = resource->second.variants[binding.motionVariantIndex];
            result.animations.push_back(ParsedMldAnimation{
                .sourceEntryId = binding.sourceEntryId,
                .tableIndex = binding.tableIndex,
                .sourceObjectAddress = binding.objectAddress,
                .sourceMotionAddress = binding.motionAddress,
                .motionSlot = binding.motionSlot,
                .nodeCount = binding.nodeCount,
                .shortRot = binding.shortRot,
                .motion = variant.motion,
            });
        }

        for (const auto& relation : file.motionRelations) {
            if (relation.scope != model::MldMotionRelationScope::NoObjectTarget ||
                relation.motionKind != spice::modeling::File::NinjaMotionKind::Camera) {
                continue;
            }
            const auto resource = file.motionResources.find(relation.motionAddress);
            if (resource == file.motionResources.end()) {
                continue;
            }
            const auto variant = std::find_if(resource->second.variants.begin(), resource->second.variants.end(),
                [](const auto& candidate) { return candidate.motion != nullptr && candidate.nodeCount == 1U; });
            if (variant == resource->second.variants.end()) {
                result.diagnostics.push_back(ParseDiagnostic{
                    .severity = ParseDiagnostic::Severity::Warning,
                    .message = "NCAM at " + std::to_string(relation.motionAddress) +
                        " has no decoded one-lane camera variant.",
                });
                continue;
            }
            result.cameraMotions.push_back(ParsedMldCameraMotion{
                .sourceEntryId = relation.sourceEntryId,
                .tableIndex = relation.tableIndex,
                .sourceMotionAddress = relation.motionAddress,
                .motionSlot = relation.motionSlot,
                .motion = variant->motion,
            });
        }

        for (const auto& [address, resource] : file.groundResources) {
            ExtractedMldSpatialBlock::Kind kind = ExtractedMldSpatialBlock::Kind::UnknownGround;
            if (resource.kind == model::MldGroundResource::Kind::Grnd) {
                kind = ExtractedMldSpatialBlock::Kind::Grnd;
            } else if (resource.kind == model::MldGroundResource::Kind::Gobj) {
                kind = ExtractedMldSpatialBlock::Kind::Gobj;
            }
            ExtractedMldSpatialBlock block{
                .kind = kind,
                .offset = address,
                .size = resource.blockSize,
                .endian = file.endian,
                .tag = resource.tag,
                .sizeSource = "canonical resource",
                .bytes = resource.rawBytes,
            };
            for (const auto& record : file.entries) {
                const auto& entry = record.entry;
                const auto addOwners = [&](const std::shared_ptr<model::U32List>& list, const char* role) {
                    if (list && std::find(list->values.begin(), list->values.end(), address) != list->values.end()) {
                        block.owners.push_back(BlockOwnerRef{
                            .sourceEntryId = entry.entryId,
                            .tableIndex = entry.tableIndex,
                            .fxnName = entry.fxnName,
                            .role = role,
                        });
                    }
                };
                addOwners(entry.groundAddresses, "ground");
                addOwners(entry.objectAddresses, "object");
            }
            result.extractedSpatialBlocks.push_back(std::move(block));

            if (resource.grnd.has_value()) {
                const model::IndexEntry* owner = nullptr;
                for (const auto& record : file.entries) {
                    if (record.entry.groundAddresses &&
                        std::find(record.entry.groundAddresses->values.begin(), record.entry.groundAddresses->values.end(), address)
                            != record.entry.groundAddresses->values.end()) {
                        owner = &record.entry;
                        break;
                    }
                }
                GrndSurface surface{};
                surface.id = address;
                surface.sourceOffset = address;
                surface.mesh = resource.grnd->mesh;
                for (auto& vertex : surface.mesh.vertices) {
                    vertex.position = applyCoordinates(vertex.position, options.coordinates);
                }
                if (options.coordinates.reverseTriangleWinding) {
                    for (std::size_t i = 0; i + 2U < surface.mesh.indices.size(); i += 3U) {
                        std::swap(surface.mesh.indices[i + 1U], surface.mesh.indices[i + 2U]);
                    }
                }
                if (owner != nullptr) {
                    surface.transform = owner->transform;
                    if (owner->groundLinks) {
                        surface.linkedGrndIds = owner->groundLinks->values;
                    }
                }
                result.world.grndSurfaces.push_back(std::move(surface));
            }
        }

        result.searchWorld.surfaces.reserve(result.world.grndSurfaces.size());
        for (const auto& grnd : result.world.grndSurfaces) {
            result.searchWorld.surfaces.push_back(WalkSurfaceNode{
                .grndId = grnd.id,
                .neighborGrndIds = grnd.linkedGrndIds,
                .mesh = grnd.mesh,
            });
        }

        if (options.buildBlenderIntermediateIr) {
            Sa3dBlenderIrBuilder builder{};
            result.blenderIrScene = builder.build(result);
            result.blenderIrDiagnostics = result.blenderIrScene->diagnostics;
        }
        if (options.exportBlenderIrJson) {
            result.diagnostics.push_back(ParseDiagnostic{
                .severity = ParseDiagnostic::Severity::Warning,
                .message = "Parser-owned Blender IR file output is deprecated; SpiceMix must write projection artifacts.",
            });
        }
    }

    if (options.emitFxnHistogram) {
        for (const auto& [name, count] : histogram) {
            result.fxnHistogram.emplace_back(name, count);
        }
        std::sort(result.fxnHistogram.begin(), result.fxnHistogram.end());
    }
    if (!file.groundResources.empty()) {
        std::unordered_map<std::string, std::size_t> chunks{};
        for (const auto& [_, resource] : file.groundResources) {
            ++chunks[resource.tag.empty() ? "????" : resource.tag];
        }
        for (const auto& [tag, count] : chunks) {
            result.chunkTypeHistogram.emplace_back(tag, count);
        }
        std::sort(result.chunkTypeHistogram.begin(), result.chunkTypeHistogram.end());
    }
    return result;
}

ParseResult MldParser::parse(std::span<const std::uint8_t> mldBytes, const ParseOptions& options) const {
    return project(parseBytes(mldBytes), options);
}

std::vector<ExtractedNjBlock> MldParser::extractNjBlocks(
    std::span<const std::uint8_t> mldBytes,
    const ParseOptions& options) const {
    const auto parsed = parse(mldBytes, options);
    return parsed.extractedNjBlocks;
}

std::vector<ExtractedMldSpatialBlock> MldParser::extractGrndGobjBlocks(
    std::span<const std::uint8_t> mldBytes,
    const ParseOptions& options) const {
    ParseOptions extractOptions = options;
    extractOptions.extractGrndGobjBlocks = true;
    const auto parsed = parse(mldBytes, extractOptions);
    return parsed.extractedSpatialBlocks;
}

std::string formatParseSummary(const ParseResult& parseResult) {
    std::ostringstream out;
    out << "grndSurfaces=" << parseResult.world.grndSurfaces.size() << '\n';
    out << "collisions=" << parseResult.world.collisions.size() << '\n';
    out << "triggers=" << parseResult.world.triggers.size() << '\n';
    out << "unknownEntries=" << parseResult.world.unknownEntries.size() << '\n';
    out << "entryList=" << parseResult.entryList.size() << '\n';
    out << "searchSurfaces=" << parseResult.searchWorld.surfaces.size() << '\n';
    out << "searchRegions=" << parseResult.searchWorld.regions.size() << '\n';
    out << "extractedNjBlocks=" << parseResult.extractedNjBlocks.size() << '\n';
    out << "extractedSpatialBlocks=" << parseResult.extractedSpatialBlocks.size() << '\n';
    out << "blenderIrMeshes=" << (parseResult.blenderIrScene.has_value() ? parseResult.blenderIrScene->meshes.size() : 0) << '\n';
    out << "blenderIrIndexEntries=" << (parseResult.blenderIrScene.has_value() ? parseResult.blenderIrScene->indexEntries.size() : 0) << '\n';

    if (!parseResult.chunkTypeHistogram.empty()) {
        out << "chunkTypes:" << '\n';
        for (const auto& [tag, count] : parseResult.chunkTypeHistogram) {
            out << "  - " << tag << ": " << count << '\n';
        }
    }

    if (!parseResult.fxnHistogram.empty()) {
        out << "fxnHistogram:" << '\n';
        for (const auto& [fxn, count] : parseResult.fxnHistogram) {
            out << "  - " << fxn << ": " << count << '\n';
        }
    }

    if (!parseResult.diagnostics.empty()) {
        out << "diagnostics:" << '\n';
        for (const auto& diagnostic : parseResult.diagnostics) {
            const char* severity = "info";
            switch (diagnostic.severity) {
            case ParseDiagnostic::Severity::Info:
                severity = "info";
                break;
            case ParseDiagnostic::Severity::Warning:
                severity = "warning";
                break;
            case ParseDiagnostic::Severity::Error:
                severity = "error";
                break;
            }
            out << "  - [" << severity << "] " << diagnostic.message << '\n';
        }
    }

    return out.str();
}

} // namespace spice::mld::parsing
