#pragma once

#include "Structs/PointerIO.h"
#include <stdexcept>

namespace spice::modeling::File {
// Tagged Ninja list payloads use payload-relative pointers, not container addresses.
inline void describeNinjaTextureList(const ::spice::modeling::Structs::EndianStackReader& reader, std::uint32_t base) {
    reader.describe_record(base, 8U);
    const auto imageBase = 0U - base;
    const auto records = ::spice::modeling::Structs::PointerIO::read_nullable_pointer_subtract_base(reader, base, imageBase);
    const auto count = reader.read_u32(base + 4U);
    if (!records) {
        if (count) throw std::runtime_error("texture records have a null pointer");
        return;
    }
    reader.describe_record(*records, static_cast<std::uint64_t>(count) * 12U);
    for (std::uint32_t i = 0; i < count; ++i) {
        const auto record = *records + i * 12U;
        const auto name = ::spice::modeling::Structs::PointerIO::read_nullable_pointer_subtract_base(reader, record, imageBase);
        (void)reader.read_u32(record + 4U);
        (void)reader.read_u32(record + 8U);
        if (name) {
            std::uint32_t end = *name;
            while (reader.read_u8(end) != 0U) ++end;
            reader.describe_bytes(*name, static_cast<std::uint64_t>(end) - *name + 1U, "texture name");
        }
    }
}
} // namespace spice::modeling::File
