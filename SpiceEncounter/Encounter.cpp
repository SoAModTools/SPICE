#include "Encounter.h"
#include "../SpiceRoot/Binary/EndianReader.h"

#include <algorithm>
#include <limits>
#include <utility>

namespace spice::encounter {
namespace {

using root::Endian;
using root::EndianReader;

// Callers establish a complete record before reading any fields. Each table
// reference has its own identity, even if two refer to the same bytes.
EnemyDefinition definition(const EndianReader& record, std::uint8_t id) {
    EnemyDefinition out;
    out.id = id;
    out.body = { record.read_i8(0x15), record.read_i8(0x16), record.read_u16(0x1a), record.read_f32(0x28) };
    out.element = record.read_u8(0x17);
    out.max_hp = record.read_i32(0x24);
    auto& stats = out.stats;
    stats.counter = record.read_u16(0x1c);
    for (std::size_t i = 0; i < stats.element.size(); ++i)
        stats.element[i] = record.read_u16(0x2c + 2 * i);
    for (std::size_t i = 0; i < stats.status.size(); ++i)
        stats.status[i] = record.read_u16(0x38 + 2 * i);
    for (std::size_t i = 0; i < stats.basic.size(); ++i)
        stats.basic[i] = record.read_i16(0x5c + 2 * i);
    for (std::size_t i = 0; i < stats.derived.size(); ++i)
        stats.derived[i] = record.read_i16(0x66 + 2 * i);
    out.attack_effect = record.read_u8(0x58);
    out.attack_status = record.read_i8(0x59);
    out.attack_threshold = record.read_i8(0x5a);
    auto& rewards = out.rewards;
    rewards.experience = record.read_u16(0x1e);
    rewards.gold = record.read_u16(0x20);
    for (std::size_t i = 0; i < rewards.drops.size(); ++i) {
        const auto pos = 0x72 + i * 6;
        rewards.drops[i] = { record.read_i16(pos), record.read_i16(pos + 2), record.read_i16(pos + 4) };
    }
    static_assert(decision_start + decision_stride * std::tuple_size_v<decltype(out.decisions)> == enemy_record_size);
    for (std::size_t i = 0; i < out.decisions.size(); ++i) {
        const auto pos = decision_start + i * decision_stride;
        out.decisions[i] = { record.read_i16(pos), record.read_i16(pos + 2), record.read_i16(pos + 4) };
    }
    return out;
}

Result<EncounterTable> table(std::span<const std::uint8_t> bytes, Format format) {
    const bool is_event = format == Format::Evp;
    const std::size_t start = is_event ? 0x640 : 0x2a0;
    const std::size_t stride = is_event ? 37 : 10;
    const EndianReader input(bytes, Endian::Big);
    if (bytes.size() < start)
        return { {}, Error::ShortDirectory, bytes.size() };

    EncounterTable out;
    out.format = format;
    // 80077B88 scans signed ID / member-relative offset pairs. A directory
    // vacancy skips one pair. Neither a vacancy nor a repeat ends the list.
    std::size_t first = bytes.size();
    for (std::size_t pos = 0; pos < start; pos += 8) {
        const auto id = input.read_i32(pos);
        if (id == -1) continue;
        if (id < 0 || id > 255)
            return { {}, Error::InvalidEnemyId, pos };
        const std::size_t offset = input.read_u32(pos + 4);
        if (offset < start || offset > bytes.size())
            return { {}, Error::InvalidDefinitionOffset, pos + 4 };
        const auto record = input.try_subspan(offset, enemy_record_size);
        if (!record)
            return { {}, Error::ShortDefinition, bytes.size() };
        first = std::min(first, offset);
        auto& enemy = out.definitions.emplace_back(definition(EndianReader(*record, Endian::Big),
            static_cast<std::uint8_t>(id)));
        enemy.descriptor_index = pos / 8;
        enemy.offset = offset;
    }
    // The smallest occupied offset establishes the end of the formations.
    // A resident ENP can have unrelated memory after its last definition.
    if (out.definitions.empty())
        return { {}, Error::NoDefinitions, 0 };
    const auto count = (first - start) / stride;
    constexpr auto max_index = (std::numeric_limits<std::int16_t>::max)();
    if (count == 0 || count - 1 > max_index || (first - start) % stride != 0)
        return { {}, Error::InvalidFormationExtent, first };

    if (is_event) out.events.reserve(count);
    else out.encounters.reserve(count);
    for (std::size_t i = 0; i < count; ++i) {
        const auto pos = start + i * stride;
        if (is_event) {
            auto& row = out.events.emplace_back();
            row.index = static_cast<std::int16_t>(i);
            row.offset = pos;
            row.header = input.read_u8(pos);
            row.cd_fill = std::ranges::all_of(bytes.subspan(pos, stride), [](auto b) { return b == 0xcd; });
            for (std::size_t j = 0; j < row.entries.size(); ++j) {
                const auto at = pos + 1 + 3 * j;
                row.entries[j] = { input.read_u8(at), input.read_i8(at + 1), input.read_i8(at + 2) };
            }
            // 8007787C copies 37 bytes from +1. Even the last row has a
            // following byte because a complete definition starts at first.
            row.following_byte = input.read_u8(pos + stride);
        } else {
            auto& row = out.encounters.emplace_back();
            row.index = static_cast<std::int16_t>(i);
            row.offset = pos;
            row.initiative = input.read_u8(pos);
            row.header = input.read_u8(pos + 1);
            std::ranges::copy(bytes.subspan(pos + 2, row.enemies.size()), row.enemies.begin());
        }
    }
    return { std::move(out) };
}

} // namespace

Result<EncounterTable> parse_us_gc_rev0_enp(std::span<const std::uint8_t> bytes) {
    return table(bytes, Format::Enp);
}

Result<EncounterTable> parse_us_gc_rev0_evp(std::span<const std::uint8_t> bytes) {
    return table(bytes, Format::Evp);
}

Result<EnemyDefinition> parse_us_gc_rev0_enemy(std::span<const std::uint8_t> bytes, unsigned id) {
    if (id > 255)
        return { {}, Error::InvalidEnemyId, 0 };
    if (bytes.size() < enemy_record_size)
        return { {}, Error::ShortDefinition, bytes.size() };
    return { definition(EndianReader(bytes.first(enemy_record_size), Endian::Big), static_cast<std::uint8_t>(id)) };
}

} // namespace spice::encounter
