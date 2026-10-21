#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <string>
#include <vector>

namespace spice::modeling::File {
struct NinjaPof0Entry {
    std::uint32_t encodedOffset{}, encodedSize{}, pointerOffset{};
};
struct NinjaPof0Issue { std::uint32_t offset{}; std::string message; };
struct NinjaPof0Decoded {
    std::vector<NinjaPof0Entry> entries;
    std::vector<NinjaPof0Issue> issues;
};

// POF0 is a fixed-order byte stream, independent of native scalar byte order.
[[nodiscard]] inline NinjaPof0Decoded decodeNinjaPof0(std::span<const std::byte> stream) {
    NinjaPof0Decoded result;
    std::uint64_t words = 0;
    for (std::size_t cursor = 0; cursor < stream.size();) {
        const auto first = static_cast<std::uint8_t>(stream[cursor]);
        if (first == 0) { ++cursor; continue; }
        const auto kind = first >> 6U;
        const std::uint32_t width = kind == 1 ? 1U : kind == 2 ? 2U : kind == 3 ? 4U : 0U;
        if (!width) {
            result.issues.push_back({static_cast<std::uint32_t>(cursor), "invalid POF0 delta prefix"});
            ++cursor;
            continue;
        }
        if (width > stream.size() - cursor) {
            result.issues.push_back({static_cast<std::uint32_t>(cursor),
                width == 2 ? "truncated two-byte POF0 delta" : "truncated four-byte POF0 delta"});
            break;
        }
        std::uint32_t delta = first & 0x3FU;
        for (std::uint32_t i = 1; i < width; ++i)
            delta = (delta << 8U) | static_cast<std::uint8_t>(stream[cursor + i]);
        words += delta;
        if (words > std::numeric_limits<std::uint32_t>::max() / 4ULL) {
            result.issues.push_back({static_cast<std::uint32_t>(cursor), "POF0 pointer offset overflows"});
            break;
        }
        result.entries.push_back({static_cast<std::uint32_t>(cursor), width, static_cast<std::uint32_t>(words * 4U)});
        cursor += width;
    }
    return result;
}
} // namespace spice::modeling::File
