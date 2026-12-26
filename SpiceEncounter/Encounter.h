#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace spice::encounter {

// Callers qualify the media and supply the decoded member. Offsets below
// are relative to that member, never to the disc or compressed stream.
enum class Format { Enp, Evp };
enum class Error {
    None,
    ShortDirectory,
    InvalidEnemyId,
    InvalidDefinitionOffset,
    ShortDefinition,
    NoDefinitions,
    InvalidFormationExtent,
};

template<class T>
struct Result {
    std::optional<T> value;
    Error error{ Error::None };
    std::size_t offset{}; // First missing byte or offending field on error.
    explicit operator bool() const noexcept { return value.has_value(); }
};

struct EncounterBody {
    std::int8_t width{}, depth{};
    std::uint16_t movement{};
    float parameter{};
};

struct EncounterStats {
    std::uint16_t counter{};
    std::array<std::uint16_t, 6> element{};
    std::array<std::uint16_t, 16> status{};
    std::array<std::int16_t, 5> basic{};   // Level, Will, Vigor, Agile, Quick.
    std::array<std::int16_t, 6> derived{}; // Attack, Defense, MagDef, Hit, Dodge, trailing word.
};

struct EnemyDecision {
    std::int16_t kind{}, operation{}, operand{};
};

struct EnemyRewards {
    struct Drop {
        std::int16_t chance{}, amount{}, item_id{};
    };
    std::uint16_t experience{}, gold{};
    std::array<Drop, 4> drops{};
};

inline constexpr std::size_t enemy_record_size = 0x20a;
inline constexpr std::size_t decision_start = 0x8a;
inline constexpr std::size_t decision_stride = 6;

struct EnemyDefinition {
    std::uint8_t id{};
    std::int32_t max_hp{};
    EncounterBody body;
    EncounterStats stats;
    // Native task n (one-based) is decisions[n - 1]. Includes unused rows.
    std::array<EnemyDecision, 64> decisions{};
    std::uint8_t element{}, attack_effect{};
    std::int8_t attack_status{}, attack_threshold{};
    EnemyRewards rewards;
    std::optional<std::size_t> descriptor_index; // Absent for standalone records.
    std::size_t offset{};
};

struct FormationEntry {
    std::uint8_t id{};
    std::int8_t x{}, z{};
};

struct EncounterEvent {
    std::int16_t index{};
    std::uint8_t header{}; // Magic experience.
    // Four player triples, seven enemy triples, then three metadata bytes.
    std::array<FormationEntry, 12> entries{};
    std::uint8_t following_byte{}; // Last byte of the native copy starting at +1.
    std::size_t offset{};
    bool cd_fill{}; // Entire physical record is 0xcd.

    [[nodiscard]] std::uint8_t initiative() const noexcept { return entries[11].id; }
    [[nodiscard]] std::uint8_t defeat_condition() const noexcept { return static_cast<std::uint8_t>(entries[11].x); }
    [[nodiscard]] std::uint8_t escape_condition() const noexcept { return static_cast<std::uint8_t>(entries[11].z); }
};

struct FieldEncounter {
    std::int16_t index{};
    std::uint8_t initiative{};
    std::uint8_t header{}; // Magic experience.
    std::array<std::uint8_t, 8> enemies{};
    std::size_t offset{};
};

struct EncounterTable {
    Format format{};
    std::vector<EncounterEvent> events;
    std::vector<FieldEncounter> encounters;
    std::vector<EnemyDefinition> definitions; // Occupied descriptors in directory order, including repeats.
};

[[nodiscard]] Result<EncounterTable> parse_us_gc_rev0_enp(std::span<const std::uint8_t> bytes);
[[nodiscard]] Result<EncounterTable> parse_us_gc_rev0_evp(std::span<const std::uint8_t> bytes);
[[nodiscard]] Result<EnemyDefinition> parse_us_gc_rev0_enemy(std::span<const std::uint8_t> bytes, unsigned id);

} // namespace spice::encounter
