#pragma once

#include "Structs/Endian.h"
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace spice::modeling::detail {

// Implementation-only observer. Readers retain no ownership of the observer.
class NativeFieldCollector {
public:
    virtual ~NativeFieldCollector() = default;
    virtual void numeric(std::uint32_t offset, std::uint8_t width, Structs::Endian endian) = 0;
    virtual void bytes(std::uint32_t offset, std::size_t length, std::string_view role) = 0;
    virtual void record(std::uint32_t offset, std::size_t length, std::uint8_t alignment) = 0;
    virtual void unresolved(std::uint32_t offset, std::size_t length, std::string_view reason) = 0;
    virtual void pointer(std::uint32_t offset, std::uint32_t raw, std::uint32_t imageBase,
                         bool addBase, bool allOnesNull) = 0;
};

} // namespace spice::modeling::detail
