#include "NinjaTextureListCodec.h"
#include "NinjaEndianConverter.h"
#include "../SpiceRoot/Binary/EndianWriter.h"

#include <algorithm>
#include <limits>

namespace spice::modeling {
ModelDocumentEncodeResult NinjaTextureListCodec::encode(std::span<const NinjaTextureListRecord> records,
    const Structs::Endian targetEndian, const std::string_view tag) {
    const auto failure = [](const char* message) -> ModelDocumentEncodeResult {
        return { .diagnostics = {{ModelingDiagnosticSeverity::Error, message}} };
    };
    if (tag != "NJTL" && tag != "GJTL") return failure("Texture-list tag must be NJTL or GJTL.");
    constexpr auto endian = Structs::Endian::Little;
    const auto writeU32 = [](auto& bytes, std::size_t offset, std::uint32_t value, Structs::Endian order) {
        spice::root::EndianSpanWriter(bytes, order).write_u32_at(offset, value);
    };
    constexpr std::size_t headerSize = 8U;
    constexpr std::size_t payloadHeaderSize = 8U;
    constexpr std::size_t recordSize = 12U;
    if (records.size() > (std::numeric_limits<std::uint32_t>::max() - payloadHeaderSize) / recordSize) return failure("Texture-list names or sizes are not natively representable.");
    std::size_t payloadSize = payloadHeaderSize + records.size() * recordSize;
    for (const auto& record : records) {
        const auto& name = record.name;
        if (name.find('\0') != std::string::npos) return failure("Texture-list names or sizes are not natively representable.");
        if (payloadSize >= std::numeric_limits<std::uint32_t>::max()
            || name.size() > std::numeric_limits<std::uint32_t>::max() - payloadSize - 1U)
            return failure("Texture-list names or sizes are not natively representable.");
        payloadSize += name.size() + 1U;
    }
    if (payloadSize > std::numeric_limits<std::uint32_t>::max()) return failure("Texture-list names or sizes are not natively representable.");
    payloadSize = (payloadSize + 3U) & ~std::size_t{3U};
    if (payloadSize > std::numeric_limits<std::uint32_t>::max()) return failure("Texture-list names or sizes are not natively representable.");
    std::vector<std::uint8_t> bytes(headerSize + payloadSize, 0U);
    std::copy(tag.begin(), tag.end(), bytes.begin());
    writeU32(bytes, 4U, static_cast<std::uint32_t>(payloadSize), endian);
    writeU32(bytes, headerSize, records.empty() ? 0U : 8U, endian);
    writeU32(bytes, headerSize + 4U, static_cast<std::uint32_t>(records.size()), endian);
    std::size_t nameOffset = payloadHeaderSize + records.size() * recordSize;
    for (std::size_t index = 0U; index < records.size(); ++index) {
        writeU32(bytes, headerSize + payloadHeaderSize + index * recordSize,
            static_cast<std::uint32_t>(nameOffset), endian);
        writeU32(bytes, headerSize + payloadHeaderSize + index * recordSize + 4U, records[index].nativeWords[0], endian);
        writeU32(bytes, headerSize + payloadHeaderSize + index * recordSize + 8U, records[index].nativeWords[1], endian);
        std::copy(records[index].name.begin(), records[index].name.end(),
            bytes.begin() + static_cast<std::ptrdiff_t>(headerSize + nameOffset));
        nameOffset += records[index].name.size() + 1U;
    }
    // The Ninja loader relocates the list's record pointer and each name pointer.
    // All deltas fit in one byte: word 0, word 2, then every third word.
    const auto pofOffset = bytes.size();
    const auto pofSize = (records.size() + 1U + 3U) & ~std::size_t{3U};
    bytes.resize(pofOffset + 8U + pofSize, 0U);
    std::copy_n("POF0", 4U, bytes.begin() + pofOffset);
    writeU32(bytes, pofOffset + 4U, static_cast<std::uint32_t>(pofSize), endian);
    bytes[pofOffset + 8U] = 0x40U;
    for (std::size_t i = 0; i < records.size(); ++i)
        bytes[pofOffset + 9U + i] = i == 0U ? 0x42U : 0x43U;
    const auto prepared = NinjaEndianConverter::convert(bytes,
        NinjaEndianContext(endian), targetEndian);
    if (!prepared.ok()) {
        ModelDocumentEncodeResult result;
        for (const auto& diagnostic : prepared.inspection.diagnostics)
            result.diagnostics.push_back({ModelingDiagnosticSeverity::Error, diagnostic.description});
        return result;
    }
    return { .bytes = prepared.bytes };
}
} // namespace spice::modeling
