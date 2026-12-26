#include "../SpiceEncounter/Encounter.h"
#include "../SpiceRoot/Binary/EndianWriter.h"

#include <gtest/gtest.h>

#include <algorithm>
#include <cstdint>
#include <vector>

namespace {
using namespace spice::encounter;
using spice::root::Endian;
using spice::root::EndianSpanWriter;
using Bytes = std::vector<std::uint8_t>;

TEST(Encounter, SparseDirectoryKeepsSourceOrderAndRepeatedIdentities) {
    constexpr std::size_t start = 0x2a0;
    constexpr std::size_t first = start + 20;
    constexpr std::size_t second = first + 0x20a;
    Bytes bytes(second + 0x20a + 512, 0xff); // More bytes beyond the table in a resident memory view.
    EndianSpanWriter w(bytes, Endian::Big);
    w.write_i32_at(8, 71);
    w.write_u32_at(12, second);
    w.write_i32_at(83 * 8, 71);
    w.write_u32_at(83 * 8 + 4, first);
    w.write_i32_at(first + 0x24, 129);
    w.write_i32_at(second + 0x24, 333);
    bytes[start] = 5;
    bytes[start + 1] = 44;
    bytes[start + 2] = bytes[start + 9] = 71;
    const auto result = parse_us_gc_rev0_enp(bytes);
    ASSERT_TRUE(result);
    const auto& table = *result.value;
    EXPECT_EQ(table.format, Format::Enp);
    EXPECT_TRUE(table.events.empty());
    ASSERT_EQ(table.encounters.size(), 2u);
    EXPECT_EQ(table.encounters[0].initiative, 5);
    EXPECT_EQ(table.encounters[0].header, 44);
    EXPECT_EQ(table.encounters[0].enemies, (std::array<std::uint8_t, 8>{71, 255, 255, 255, 255, 255, 255, 71}));
    EXPECT_EQ(table.encounters[1].offset, start + 10);
    EXPECT_EQ(table.encounters[1].index, 1);
    EXPECT_TRUE(std::ranges::all_of(table.encounters[1].enemies, [](auto id) { return id == 255; }));
    ASSERT_EQ(table.definitions.size(), 2u);
    EXPECT_EQ(table.definitions[0].id, table.definitions[1].id);
    EXPECT_EQ(table.definitions[0].descriptor_index, 1u);
    EXPECT_EQ(table.definitions[0].offset, second);
    EXPECT_EQ(table.definitions[0].max_hp, 333);
    EXPECT_EQ(table.definitions[1].descriptor_index, 83u);
    EXPECT_EQ(table.definitions[1].offset, first);
    EXPECT_EQ(table.definitions[1].max_hp, 129);
}

TEST(Encounter, EventRetainsTriplesMetadataAndFollowingByteIncludingFill) {
    constexpr std::size_t start = 0x640;
    constexpr std::size_t first = start + 74;
    Bytes bytes(first + 0x20a, 0xff);
    EndianSpanWriter w(bytes, Endian::Big);
    w.write_i32_at(199 * 8, 36);
    w.write_u32_at(199 * 8 + 4, first);
    bytes[start] = 4;
    bytes[start + 1] = 2;
    bytes[start + 13] = 36;
    bytes[start + 14] = 0xfc;
    bytes[start + 15] = 21;
    bytes[start + 31] = 36;
    bytes[start + 34] = 6;
    bytes[start + 35] = 0xa3;
    bytes[start + 36] = 0xfe;
    std::fill_n(bytes.begin() + start + 37, 37, 0xcd);
    bytes[first] = 19;
    const auto result = parse_us_gc_rev0_evp(bytes);
    ASSERT_TRUE(result);
    const auto& table = *result.value;
    EXPECT_EQ(table.format, Format::Evp);
    EXPECT_TRUE(table.encounters.empty());
    ASSERT_EQ(table.events.size(), 2u);
    const auto& row = table.events[0];
    EXPECT_FALSE(row.cd_fill);
    EXPECT_EQ(row.offset, start);
    EXPECT_EQ(row.header, 4);
    EXPECT_EQ(row.entries[0].id, 2);
    EXPECT_EQ(row.entries[4].id, 36);
    EXPECT_EQ(row.entries[4].x, -4);
    EXPECT_EQ(row.entries[4].z, 21);
    EXPECT_EQ(row.entries[5].id, 255);
    EXPECT_EQ(row.entries[10].id, 36);
    EXPECT_EQ(row.initiative(), 6);
    EXPECT_EQ(row.defeat_condition(), 0xa3);
    EXPECT_EQ(row.escape_condition(), 0xfe);
    EXPECT_EQ(row.following_byte, 0xcd);
    EXPECT_TRUE(table.events[1].cd_fill);
    EXPECT_EQ(table.events[1].index, 1);
    EXPECT_EQ(table.events[1].following_byte, 19);
}

TEST(Encounter, StandalonePreservesSignedFieldsRewardsAndEveryDecision) {
    Bytes bytes(0x20c, 0xff);
    EndianSpanWriter w(bytes, Endian::Big);
    w.write_i8_at(0x15, -2);
    w.write_u8_at(0x17, 7);
    w.write_u16_at(0x1a, 0x8003);
    w.write_u16_at(0x1c, 19);
    w.write_u16_at(0x1e, 65530);
    w.write_u16_at(0x20, 54321);
    w.write_i32_at(0x24, 70000);
    w.write_f32_at(0x28, 1.5f);
    w.write_u16_at(0x36, 22);
    w.write_u16_at(0x56, 33);
    w.write_u8_at(0x58, 163);
    w.write_i8_at(0x59, -3);
    w.write_i8_at(0x5a, 27);
    w.write_i16_at(0x64, 103);
    w.write_i16_at(0x70, -20);
    w.write_i16_at(0x84, 11);
    w.write_i16_at(0x86, 12);
    w.write_i16_at(0x88, 444);
    w.write_i16_at(0x8a, 0);
    w.write_i16_at(0x8c, 2);
    w.write_i16_at(0x8e, 64);
    w.write_i16_at(0x204, 1);
    w.write_i16_at(0x206, 526);
    w.write_i16_at(0x208, -2);
    const auto result = parse_us_gc_rev0_enemy(bytes, 245);
    ASSERT_TRUE(result);
    const auto& d = *result.value;
    EXPECT_FALSE(d.descriptor_index.has_value());
    EXPECT_EQ(d.offset, 0u);
    EXPECT_EQ(d.id, 245);
    EXPECT_EQ(d.body.width, -2);
    EXPECT_EQ(d.element, 7);
    EXPECT_EQ(d.body.movement, 0x8003);
    EXPECT_EQ(d.body.parameter, 1.5f);
    EXPECT_EQ(d.stats.counter, 19);
    EXPECT_EQ(d.max_hp, 70000);
    EXPECT_EQ(d.stats.element.back(), 22);
    EXPECT_EQ(d.stats.status.back(), 33);
    EXPECT_EQ(d.attack_effect, 163);
    EXPECT_EQ(d.attack_status, -3);
    EXPECT_EQ(d.attack_threshold, 27);
    EXPECT_EQ(d.stats.basic.back(), 103);
    EXPECT_EQ(d.stats.derived.back(), -20);
    EXPECT_EQ(d.rewards.experience, 65530);
    EXPECT_EQ(d.rewards.gold, 54321);
    EXPECT_EQ(d.rewards.drops[0].item_id, -1);
    EXPECT_EQ(d.rewards.drops[3].chance, 11);
    EXPECT_EQ(d.rewards.drops[3].amount, 12);
    EXPECT_EQ(d.rewards.drops[3].item_id, 444);
    ASSERT_EQ(d.decisions.size(), 64u);
    EXPECT_EQ(d.decisions[0].operand, 64);
    EXPECT_EQ(d.decisions[1].kind, -1);
    EXPECT_EQ(d.decisions[63].kind, 1);
    EXPECT_EQ(d.decisions[63].operation, 526);
    EXPECT_EQ(d.decisions[63].operand, -2);
}

TEST(Encounter, RejectsIncompleteAmbiguousOrUnrepresentableExtents) {
    EXPECT_EQ(parse_us_gc_rev0_enemy(Bytes(0x209), 2).error, Error::ShortDefinition);
    EXPECT_EQ(parse_us_gc_rev0_enemy(Bytes(0x20a), 256).error, Error::InvalidEnemyId);
    EXPECT_EQ(parse_us_gc_rev0_enp(Bytes(0x29f)).error, Error::ShortDirectory);
    EXPECT_EQ(parse_us_gc_rev0_evp(Bytes(0x63f)).error, Error::ShortDirectory);
    Bytes bytes(0x640 + 37 + 0x20a, 0xff);
    EXPECT_EQ(parse_us_gc_rev0_evp(bytes).error, Error::NoDefinitions);
    EndianSpanWriter w(bytes, Endian::Big);
    w.write_i32_at(0, -2);
    EXPECT_EQ(parse_us_gc_rev0_evp(bytes).error, Error::InvalidEnemyId);
    w.write_i32_at(0, 256);
    EXPECT_EQ(parse_us_gc_rev0_evp(bytes).error, Error::InvalidEnemyId);
    w.write_i32_at(0, 3);
    EXPECT_EQ(parse_us_gc_rev0_evp(bytes).error, Error::InvalidDefinitionOffset);
    w.write_u32_at(4, 0x63f);
    EXPECT_EQ(parse_us_gc_rev0_evp(bytes).offset, 4u);
    w.write_u32_at(4, 0x640);
    EXPECT_EQ(parse_us_gc_rev0_evp(bytes).error, Error::InvalidFormationExtent);
    w.write_u32_at(4, 0x640 + 36);
    EXPECT_EQ(parse_us_gc_rev0_evp(bytes).error, Error::InvalidFormationExtent);
    w.write_u32_at(4, 0x640 + 37);
    w.write_i32_at(8, 1);
    w.write_u32_at(12, 0x640 + 38);
    const auto late_error = parse_us_gc_rev0_evp(bytes);
    EXPECT_FALSE(late_error.value);
    EXPECT_EQ(late_error.error, Error::ShortDefinition);
    EXPECT_EQ(late_error.offset, bytes.size());

    constexpr unsigned huge = 0x2a0 + 0x8001 * 10;
    Bytes oversized(huge + 0x20a, 0xff);
    EndianSpanWriter wide(oversized, Endian::Big);
    wide.write_i32_at(0, 0);
    wide.write_u32_at(4, huge);
    EXPECT_EQ(parse_us_gc_rev0_enp(oversized).error, Error::InvalidFormationExtent);
}
} // namespace
