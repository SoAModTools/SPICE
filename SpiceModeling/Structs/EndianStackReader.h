#pragma once

#include "Structs/Endian.h"
#include "Internal/NativeFieldCollector.h"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <span>
#include <stdexcept>

namespace spice::modeling::Structs {

class EndianStackReader {
public:
    EndianStackReader(std::span<const std::byte> data, Endian endian,
                      detail::NativeFieldCollector* collector = nullptr)
        : data_(data), endian_(endian), collector_(collector) {}

    [[nodiscard]] std::uint8_t read_u8(std::uint32_t address) const {
        ensure(address, sizeof(std::uint8_t));
        return static_cast<std::uint8_t>(data_[address]);
    }

    [[nodiscard]] std::int8_t read_i8(std::uint32_t address) const {
        return static_cast<std::int8_t>(read_u8(address));
    }

    [[nodiscard]] std::uint16_t read_u16(std::uint32_t address) const {
        auto value = read_raw<std::uint16_t>(address);
        if (collector_) collector_->numeric(address, 2, endian_);
        return needs_swap(endian_) ? byteswap(value) : value;
    }

    [[nodiscard]] std::int16_t read_i16(std::uint32_t address) const {
        return static_cast<std::int16_t>(read_u16(address));
    }

    [[nodiscard]] std::uint32_t read_u32(std::uint32_t address) const {
        auto value = read_raw<std::uint32_t>(address);
        if (collector_) collector_->numeric(address, 4, endian_);
        return needs_swap(endian_) ? byteswap(value) : value;
    }

    [[nodiscard]] std::int32_t read_i32(std::uint32_t address) const {
        return static_cast<std::int32_t>(read_u32(address));
    }

    [[nodiscard]] float read_float(std::uint32_t address) const {
        return std::bit_cast<float>(read_u32(address));
    }

    [[nodiscard]] Endian endian() const { return endian_; }
    [[nodiscard]] std::size_t size() const { return data_.size(); }
    [[nodiscard]] bool collecting() const noexcept { return collector_ != nullptr; }
    void describe_unresolved(std::uint32_t address, std::size_t length, std::string_view reason) const {
        if (collector_) collector_->unresolved(address, length, reason);
    }
    void require_range(std::uint32_t address, std::size_t length) const { ensure(address, length); }
    void describe_numeric(std::uint32_t address, std::uint8_t width) const {
        ensure(address, width);
        if (collector_) collector_->numeric(address, width, endian_);
    }
    void describe_bytes(std::uint32_t address, std::size_t length, std::string_view role) const {
        ensure(address, length);
        if (collector_) collector_->bytes(address, length, role);
    }
    void describe_record(std::uint32_t address, std::size_t length, std::uint8_t alignment = 4) const {
        ensure(address, length);
        if (collector_) collector_->record(address, length, alignment);
    }
    void describe_pointer(std::uint32_t address, std::uint32_t raw, std::uint32_t imageBase,
                          bool addBase = false, bool allOnesNull = false) const {
        if (collector_) collector_->pointer(address, raw, imageBase, addBase, allOnesNull);
    }

    [[nodiscard]] std::uint32_t ReadUInt(std::uint32_t address) const { return read_u32(address); }
    [[nodiscard]] float ReadFloat(std::uint32_t address) const { return read_float(address); }

private:
    void ensure(std::uint32_t address, std::size_t size) const {
        if (address > data_.size() || size > data_.size() - address) {
            throw std::out_of_range("read beyond end of buffer");
        }
    }

    template <class T>
    [[nodiscard]] T read_raw(std::uint32_t address) const {
        ensure(address, sizeof(T));
        T value {};
        std::memcpy(&value, data_.data() + address, sizeof(T));
        return value;
    }

    std::span<const std::byte> data_;
    Endian endian_;
    detail::NativeFieldCollector* collector_{};
};

} // namespace spice::modeling::Structs
