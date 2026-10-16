#include "MldNativeAssetLayout.h"

#include "../../SpiceRoot/Binary/EndianReader.h"

#include <algorithm>

namespace spice::mld::detail {
namespace {

using spice::root::Endian;
using spice::root::EndianReader;

[[nodiscard]] std::string tagAt(std::span<const std::uint8_t> bytes, const std::size_t offset) {
    if (offset > bytes.size() || bytes.size() - offset < 4U) return {};
    return { reinterpret_cast<const char*>(bytes.data() + offset), 4U };
}

[[nodiscard]] bool hasRange(const std::size_t begin, const std::size_t size,
    const std::size_t lower, const std::size_t upper) {
    return begin >= lower && begin <= upper && size <= upper - begin;
}

[[nodiscard]] std::optional<model::MldNativeChunkSource> readChunk(
    std::span<const std::uint8_t> bytes, const std::size_t offset,
    const std::size_t lower, const std::size_t upper, const model::MldNativeChunkRole role,
    std::vector<std::string>& diagnostics) {
    if (!hasRange(offset, 8U, lower, upper)) return std::nullopt;
    const auto tag = tagAt(bytes, offset);
    const auto validTag = role == model::MldNativeChunkRole::Model ? (tag == "NJCM" || tag == "NJBM")
        : role == model::MldNativeChunkRole::Motion ? (tag == "NMDM" || tag == "NSSM" || tag == "NCAM")
        : (tag == "NJTL" || tag == "GJTL");
    if (!validTag) return std::nullopt;

    // Ninja encoding is independent of the containing MLD. An ambiguous length
    // cannot establish ownership: choosing the shorter interpretation could
    // silently split a native payload into document-owned opaque bytes.
    const auto little = EndianReader(bytes, Endian::Little).read_u32(offset + 4U);
    const auto big = EndianReader(bytes, Endian::Big).read_u32(offset + 4U);
    const auto fits = [&](const std::uint32_t size) {
        return size != 0U && hasRange(offset + 8U, size, lower, upper);
    };
    if (!fits(little) && !fits(big)) {
        diagnostics.push_back("Native chunk length crosses an independent resource boundary or the decoded member end.");
        return std::nullopt;
    }
    if (fits(little) && fits(big) && little != big) {
        diagnostics.push_back("Native chunk byte order is ambiguous within the independent resource view; ownership is unresolved.");
        return std::nullopt;
    }
    const auto endian = fits(little) ? Endian::Little : Endian::Big;
    const auto size = fits(little) ? little : big;
    model::MldNativeChunkSource result{
        .role = role, .tag = tag, .block = { offset, 8ULL + size },
        .payload = { offset + 8U, size }, .endian = endian,
    };
    const auto next = result.block.end();
    if (hasRange(next, 4U, lower, upper) && tagAt(bytes, next) == "POF0") {
        if (!hasRange(next, 8U, lower, upper)) {
            diagnostics.push_back("Native chunk has a truncated following POF0 header.");
        } else {
            const auto pofSize = EndianReader(bytes, endian).read_u32(next + 4U);
            if (hasRange(next + 8U, pofSize, lower, upper))
                result.pof0 = model::MldByteRange{ next, 8ULL + pofSize };
            else
                diagnostics.push_back("Following POF0 length crosses an independent resource boundary or the decoded member end.");
        }
    }
    return result;
}

} // namespace

model::MldNativeAssetSource describeNativeAsset(
    std::span<const std::uint8_t> decoded, const model::MldByteRange backing,
    const bool motion, const std::optional<std::uint32_t> modelBlockOffset,
    const std::optional<std::uint32_t> textureListAddress, const bool wrapper,
    const Endian containerEndian) {
    model::MldNativeAssetSource result{ .backing = backing, .textureListAddress = textureListAddress };
    if (!hasRange(backing.offset, backing.size, 0U, decoded.size())) return result;
    auto limit = backing.end();
    if (wrapper) {
        if (!hasRange(backing.offset, 16U, backing.offset, limit)) return result;
        result.wrapper = model::MldByteRange{ backing.offset, 16U };
        const auto size = EndianReader(decoded, containerEndian).read_u32(backing.offset + 4U);
        if (size != 0U) {
            if (modelBlockOffset && *modelBlockOffset >= backing.offset + 16U
                && hasRange(backing.offset, size, backing.offset, limit)
                && hasRange(*modelBlockOffset, 8U, backing.offset, backing.offset + size)) {
                result.declaredAllocation = model::MldByteRange{ backing.offset, size };
                limit = backing.offset + size;
            } else {
                result.diagnostics.push_back("Object wrapper allocation does not bound its model within the independent resource view.");
                return result;
            }
        }
    }

    const auto primaryOffset = motion ? std::optional<std::size_t>{backing.offset}
        : modelBlockOffset ? std::optional<std::size_t>{*modelBlockOffset} : std::nullopt;
    if (!primaryOffset) {
        result.diagnostics.push_back("Resource has no established native primary chunk.");
        return result;
    }
    auto primary = readChunk(decoded, *primaryOffset, backing.offset, limit,
        motion ? model::MldNativeChunkRole::Motion : model::MldNativeChunkRole::Model, result.diagnostics);
    if (!primary) {
        if (result.diagnostics.empty())
            result.diagnostics.push_back("Resource has no bounded native primary chunk.");
        return result;
    }

    if (textureListAddress && *textureListAddress >= backing.offset && *textureListAddress < limit) {
        auto dependency = readChunk(decoded, *textureListAddress, backing.offset, limit,
            model::MldNativeChunkRole::TextureList, result.diagnostics);
        if (!dependency) {
            result.diagnostics.push_back("Embedded texture-list ownership could not be established.");
            return result;
        }
        result.chunks.push_back(std::move(*dependency));
    }
    result.chunks.push_back(std::move(*primary));
    std::sort(result.chunks.begin(), result.chunks.end(), [](const auto& left, const auto& right) {
        return left.block.offset < right.block.offset;
    });

    auto cursor = backing.offset;
    if (result.wrapper) cursor = result.wrapper->end();
    for (const auto& chunk : result.chunks) {
        if (chunk.block.offset < cursor) {
            result.diagnostics.push_back("Native asset chunks overlap their wrapper or another dependency.");
            return result;
        }
        if (cursor < chunk.block.offset)
            result.opaqueAttachments.push_back({ cursor, chunk.block.offset - cursor });
        cursor = chunk.pof0 ? chunk.pof0->end() : chunk.block.end();
    }
    if (result.declaredAllocation) {
        if (cursor < limit) result.opaqueAttachments.push_back({ cursor, limit - cursor });
        cursor = limit;
    }
    result.owned = model::MldByteRange{ backing.offset, cursor - backing.offset };
    return result;
}

} // namespace spice::mld::detail
