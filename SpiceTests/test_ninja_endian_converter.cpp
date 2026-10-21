#include <gtest/gtest.h>
#include "SpiceModeling/SpiceModeling.h"
#include "SpiceModeling/Testing/PortImplementation.h"
#include <algorithm>
#include <array>
#include <map>

namespace {
namespace M = spice::modeling;
using E = M::Structs::Endian;
using C = M::NinjaEndianConverter;
using Status = M::NinjaEndianStatus;

// Explicitly encoded fixture fields are also the independent expected-byte recipe.
struct Fixture {
    E endian;
    std::vector<std::uint8_t> bytes;
    std::map<std::size_t, std::size_t> expectedFields;
    explicit Fixture(const char* tag, E order = E::Big) : endian(order), bytes(8U) {
        std::copy_n(tag, 4U, bytes.begin());
    }
    void put(std::size_t offset, std::uint32_t value, std::size_t width = 4U) {
        bytes.resize(std::max(bytes.size(), offset + width));
        for (std::size_t i = 0; i < width; ++i)
            bytes[offset + i] = static_cast<std::uint8_t>(value >> (8U * (endian == E::Little ? i : width - 1U - i)));
        expectedFields[offset] = width;
    }
    void word(std::uint32_t value, std::size_t width = 4U) { put(bytes.size(), value, width); }
    void pointer(std::size_t offset, std::size_t target) { put(offset, static_cast<std::uint32_t>(target - 8U)); }
    void finish() { put(4U, static_cast<std::uint32_t>(bytes.size() - 8U)); }
    void pof(std::initializer_list<std::uint8_t> stream) {
        finish();
        bytes.insert(bytes.end(), {'P','O','F','0'});
        word(static_cast<std::uint32_t>(stream.size()));
        bytes.insert(bytes.end(), stream.begin(), stream.end());
    }
    std::vector<std::uint8_t> expected() const {
        auto out = bytes;
        for (const auto& [p, w] : expectedFields) std::reverse(out.begin() + p, out.begin() + p + w);
        return out;
    }
};

void node(Fixture& f, std::size_t start = 8U, bool quaternion = false) {
    f.put(start, quaternion ? static_cast<std::uint32_t>(M::ObjectData::Enums::NodeAttributes::UseQuaternionRotation) : 0U);
    f.put(start + 4U, 0U);
    for (unsigned i = 0; i < 9; ++i) f.put(start + 8U + i * 4U, 0x3f812345U + i);
    f.put(start + 44U, 0U); f.put(start + 48U, 0U);
    if (quaternion) f.put(start + 52U, 0x3f56789aU);
}

Fixture vertex(unsigned type, E endian = E::Big) {
    Fixture f("NJCM", endian);
    node(f);
    const auto attach = f.bytes.size();
    f.pointer(12U, attach);
    f.word(0U); f.word(0U);
    for (unsigned i = 0; i < 4; ++i) f.word(0x3f123456U + i);
    const auto v = f.bytes.size();
    f.pointer(attach, v);
    f.word(0U); f.word(0x00011234U);
    for (unsigned i = 0; i < 3; ++i) f.word(0x3f123456U + i);
    if (type == 32 || type == 33) f.word(0x3f13579bU);
    if (type == 33 || type >= 41) {
        if (type >= 48) f.word(0x12345678U);
        else {
            for (unsigned i = 0; i < 3; ++i) f.word(0x3f654321U + i);
            if (type == 33) f.word(0x87654321U);
        }
    }
    switch (type) {
    case 35: case 36: case 37: case 42: case 43: case 44: case 49: case 50: f.word(0x12345678U); break;
    case 38: case 39: case 40: case 45: case 46: case 47: f.word(0x1234U, 2U); f.word(0x5678U, 2U); break;
    }
    f.put(v, (static_cast<std::uint32_t>((f.bytes.size() - v) / 4U - 1U) << 16U) | 0x1200U | type);
    f.word(255U);
    f.finish();
    return f;
}

void check(const Fixture& f, M::NinjaEndianContext context) {
    const auto original = f.bytes;
    const auto target = context.sourceEndian == E::Big ? E::Little : E::Big;
    const auto result = C::convert(f.bytes, context, target);
    ASSERT_TRUE(result.ok()) << (result.inspection.diagnostics.empty() ? "no diagnostics" : result.inspection.diagnostics.front().description);
    ASSERT_EQ(result.status, Status::Converted);
    EXPECT_EQ(result.bytes.size(), original.size());
    EXPECT_EQ(result.bytes, f.expected());
    EXPECT_EQ(f.bytes, original);
    context.sourceEndian = target;
    const auto reverse = C::convert(result.bytes, context, f.endian);
    ASSERT_TRUE(reverse.ok());
    EXPECT_EQ(reverse.bytes, original);
    const auto identity = C::convert(result.bytes, context, target);
    EXPECT_EQ(identity.status, Status::AlreadyTarget);
    EXPECT_EQ(identity.bytes, result.bytes);
    EXPECT_EQ(result.inspection.numericByteCount + result.inspection.preservedByteCount, original.size());
}

Fixture motion(unsigned bit, bool shortEuler = false, E endian = E::Big) {
    Fixture f("NMDM", endian);
    f.put(8U, 16U); f.put(12U, 67U); f.put(16U, 1U << bit, 2U); f.put(18U, 0x81U, 2U); f.put(20U, 0x12345678U);
    f.put(24U, 24U); f.put(28U, 2U);
    for (unsigned key = 0; key < 2; ++key) {
        const unsigned width = bit == 1 && shortEuler ? 2U : 4U;
        f.word(key ? 61U : 3U, width);
        unsigned components = bit == 0 || bit == 1 || bit == 2 || bit == 3 || bit == 6 ? 3U
            : bit == 11 || bit == 13 ? 4U : bit == 12 ? 2U : 1U;
        for (unsigned c = 0; c < components; ++c) f.word(width == 2 ? 0x1234U + c : 0x3f123456U + c, width);
    }
    f.finish();
    return f;
}

M::NinjaEndianContext motionContext(E endian = E::Big, bool shortEuler = false) {
    M::NinjaEndianContext c(endian);
    c.motionInterpretations.push_back({{{{7U, {}, {}}}}, shortEuler ? M::Animation::EulerRecordWidth::Short16 : M::Animation::EulerRecordWidth::Full32});
    return c;
}
} // namespace

TEST(NinjaEndianConverter, CoversEveryVertexTypeAndBothOrdersWithExpectedBytes) {
    for (auto e : {E::Big, E::Little}) for (unsigned type = 32; type <= 50; ++type) {
        SCOPED_TRACE(type);
        check(vertex(type, e), M::NinjaEndianContext(e));
    }
}

TEST(NinjaEndianConverter, ConvertsQuaternionNodeExtraWordAndUnusualBits) {
    Fixture f("NJCM"); node(f, 8U, true);
    f.put(16U, 0x7fc12345U); f.put(20U, 0x80000000U); f.put(24U, 0x7f800000U);
    f.finish(); check(f, M::NinjaEndianContext(E::Big));
}

TEST(NinjaEndianConverter, NullVertexStorageAndSharedAttachesAreConvertedOnce) {
    auto f = vertex(35U);
    f.bytes.insert(f.bytes.begin() + 84U, 8U, 0U);
    std::map<std::size_t, std::size_t> relocated;
    for (const auto& [offset, width] : f.expectedFields) relocated[offset >= 84U ? offset + 8U : offset] = width;
    f.expectedFields = std::move(relocated);
    f.put(84U, 0x56780000U); f.put(88U, 0x12345678U);
    const auto sibling = f.bytes.size(); node(f, sibling);
    f.pointer(56U, sibling); f.pointer(sibling + 4U, 60U);
    f.finish(); check(f, M::NinjaEndianContext(E::Big));
}

TEST(NinjaEndianConverter, SizedStripAlignmentIsPreservedAndNotInferredFromArbitraryZeroGaps) {
    Fixture f("NJCM"); node(f); f.pointer(12U, 60U);
    f.word(0U); f.word(76U); for (unsigned i = 0; i < 4; ++i) f.word(0x3f123456U);
    f.word(64U, 2U); f.word(6U, 2U); f.word(1U, 2U); f.word(3U, 2U);
    f.word(0x1234U, 2U); f.word(0x2345U, 2U); f.word(0x3456U, 2U);
    f.bytes.insert(f.bytes.end(), {0U,0U}); // In-size alignment at 98, not a fourth strip index.
    f.word(255U, 2U); f.finish();
    check(f, M::NinjaEndianContext(E::Big));
    f.bytes[98U] = 1U;
    const auto malformed = C::convert(f.bytes, M::NinjaEndianContext(E::Big), E::Little);
    EXPECT_EQ(malformed.status, Status::Invalid); EXPECT_TRUE(malformed.bytes.empty());
}

TEST(NinjaEndianConverter, RejectsByteNumericOverlapMalformedPofAndActualHierarchyCycles) {
    Fixture list("NJTL"); list.put(8U, 8U); list.put(12U, 1U);
    list.put(16U, 12U); list.put(20U, 0x12340000U); list.put(24U, 0x56780000U); list.finish();
    const auto overlap = C::convert(list.bytes, M::NinjaEndianContext(E::Big), E::Little);
    EXPECT_EQ(overlap.status, Status::Invalid); EXPECT_TRUE(overlap.bytes.empty());
    EXPECT_EQ(overlap.inspection.diagnostics.front().code, M::NinjaEndianDiagnosticCode::ConflictingFieldLayout);
    Fixture f("NJCM"); node(f); f.pof({0x80U});
    const auto badPof = C::convert(f.bytes, M::NinjaEndianContext(E::Big), E::Little);
    EXPECT_EQ(badPof.status, Status::Invalid); EXPECT_TRUE(badPof.bytes.empty());
    Fixture cycle("NJCM"); node(cycle); node(cycle, 60U);
    cycle.pointer(52U, 60U); cycle.pointer(104U, 60U); cycle.finish();
    const auto cyclic = C::convert(cycle.bytes, M::NinjaEndianContext(E::Big), E::Little);
    EXPECT_EQ(cyclic.status, Status::Invalid); EXPECT_TRUE(cyclic.bytes.empty());
}

TEST(NinjaEndianConverter, ConvertsEveryScalarChannelIncludingContiguousTwentyByteSpotKeys) {
    for (auto e : {E::Big, E::Little}) for (unsigned bit : {0U,1U,2U,3U,6U,7U,8U,9U,10U,11U,12U,13U}) {
        SCOPED_TRACE(bit);
        check(motion(bit, false, e), motionContext(e));
    }
    check(motion(1U, true), motionContext(E::Big, true));
}

TEST(NinjaEndianConverter, PreservesNssmNcamTagsAndCompatibleInterpretations) {
    for (const auto tag : {"NSSM", "NCAM"}) {
        auto f = motion(0U); std::copy_n(tag, 4, f.bytes.begin());
        auto c = motionContext(); c.motionInterpretations.push_back(c.motionInterpretations.front());
        c.motionInterpretations.back().targetLayout.lanes.front().node_index = 99U;
        check(f, c);
    }
}

TEST(NinjaEndianConverter, RequiresCompleteContextsAndRejectsConflictingEulerWidthsAtomically) {
    auto f = motion(1U);
    auto c = motionContext();
    c.motionInterpretations.push_back(c.motionInterpretations.front());
    c.motionInterpretations.back().eulerWidth = M::Animation::EulerRecordWidth::Short16;
    const auto r = C::convert(f.bytes, c, E::Little);
    EXPECT_FALSE(r.ok()); EXPECT_TRUE(r.bytes.empty());
    EXPECT_EQ(r.inspection.diagnostics.front().code, M::NinjaEndianDiagnosticCode::ConflictingFieldLayout);
    const auto missing = C::convert(f.bytes, M::NinjaEndianContext(E::Big), E::Little);
    EXPECT_EQ(missing.status, Status::Incomplete); EXPECT_TRUE(missing.bytes.empty());
}

TEST(NinjaEndianConverter, ShapesDescribeDuplicateFramesAndSharedArrayPrefixesBeforeMapsAndLuts) {
    Fixture f("NSSM");
    f.put(8U, 16U); f.put(12U, 9U); f.put(16U, 16U, 2U); f.put(18U, 1U, 2U); f.put(20U, 0U);
    f.put(24U, 32U); f.put(28U, 2U); f.put(32U, 32U); f.put(36U, 1U);
    // Two lane tables share a key array; duplicate frame values reference different arrays.
    f.put(40U, 3U); f.put(44U, 48U); f.put(48U, 3U); f.put(52U, 72U);
    for (unsigned i = 0; i < 12; ++i) f.word(0x3f123456U + i);
    f.finish();
    auto c = motionContext();
    c.motionInterpretations[0].targetLayout.lanes = {{1U, 2U, 2U}, {9U, 2U, 2U}};
    check(f, c);
    f.put(16U, 32U, 2U); // The normal-array channel uses the same physical key structure.
    check(f, c);
    c.motionInterpretations[0].targetLayout.lanes[0].normal_count.reset();
    const auto missing = C::convert(f.bytes, c, E::Little);
    EXPECT_EQ(missing.status, Status::Incomplete); EXPECT_TRUE(missing.bytes.empty());
}

TEST(NinjaEndianConverter, ExplicitBlockScanOrderOverridesAmbiguousSizeDetection) {
    Fixture f("NMDM"); f.bytes.resize(0x10008U);
    f.put(4U, 0x100U);
    const auto view = std::span<const std::byte>(reinterpret_cast<const std::byte*>(f.bytes.data()), f.bytes.size());
    const auto automatic = M::File::NJBlockUtility::ScanBlocks(view);
    const auto explicitOrder = M::File::NJBlockUtility::ScanBlocks(view, 0U, E::Big);
    EXPECT_EQ(automatic.size_endian, E::Little);
    EXPECT_EQ(explicitOrder.size_endian, E::Big);
    ASSERT_FALSE(explicitOrder.blocks.empty());
    EXPECT_EQ(explicitOrder.blocks.front().size, 0x100U);
}

TEST(NinjaEndianConverter, NinjaTextureListsKeepNamesMetadataAndPofBytes) {
    for (const auto tag : {"NJTL", "GJTL"}) {
        Fixture f(tag); f.put(8U, 8U); f.put(12U, 1U);
        f.put(16U, 20U); f.put(20U, 0x12345678U); f.put(24U, 0x87654321U);
        f.bytes.insert(f.bytes.end(), {'t','e','x',0});
        f.pof({0x40U, 0x42U, 0, 0});
        check(f, M::NinjaEndianContext(E::Big));
    }
}

TEST(NinjaEndianConverter, PofDeltaWidthsRemainFixedOrderAndMustDescribeKnownPointers) {
    for (unsigned width : {0U,1U,2U,4U}) {
        Fixture f("NJCM"); node(f);
        if (width == 0) f.pof({});
        if (width == 1) f.pof({0x41U});
        if (width == 2) f.pof({0x80U, 0x01U});
        if (width == 4) f.pof({0xc0U, 0, 0, 1});
        check(f, M::NinjaEndianContext(E::Big));
    }
    Fixture f("NJCM"); node(f); f.pof({0x40U});
    auto r = C::convert(f.bytes, M::NinjaEndianContext(E::Big), E::Little);
    EXPECT_EQ(r.status, Status::Incomplete); EXPECT_TRUE(r.bytes.empty());
}

TEST(NinjaEndianConverter, RejectsUnknownTagsUnexplainedZeroStorageAndTrailingContent) {
    auto unknownVertex = vertex(35U);
    unknownVertex.put(84U, 0x00051233U); // A command absent from the current vertex parser.
    const auto unsupported = C::convert(unknownVertex.bytes, M::NinjaEndianContext(E::Big), E::Little);
    EXPECT_EQ(unsupported.status, Status::Incomplete); EXPECT_TRUE(unsupported.bytes.empty());
    ASSERT_FALSE(unsupported.inspection.unresolvedRanges.empty());
    EXPECT_EQ(unsupported.inspection.unresolvedRanges.front().offset, 84U);
    Fixture f("NJBM"); node(f); f.finish();
    EXPECT_EQ(C::convert(f.bytes, M::NinjaEndianContext(E::Big), E::Little).status, Status::Incomplete);
    std::copy_n("NJCM", 4U, f.bytes.begin());
    f.bytes.resize(f.bytes.size() + 4U); f.finish();
    const auto r = C::convert(f.bytes, M::NinjaEndianContext(E::Big), E::Little);
    EXPECT_EQ(r.status, Status::Incomplete); EXPECT_TRUE(r.bytes.empty());
    EXPECT_FALSE(r.inspection.unresolvedRanges.empty());
    f.bytes.push_back(0x12U);
    EXPECT_EQ(C::convert(f.bytes, M::NinjaEndianContext(E::Big), E::Little).status, Status::Invalid);
}

TEST(NinjaEndianConverter, BoundsNullSentinelsMalformedLengthsAndCyclicHierarchy) {
    Fixture f("NJCM"); node(f); f.put(12U, UINT32_MAX); f.finish();
    check(f, M::NinjaEndianContext(E::Big));
    for (const auto bad : {0xfffffff0U, 0x7fffffffU}) {
        f.put(12U, bad);
        auto r = C::convert(f.bytes, M::NinjaEndianContext(E::Big), E::Little);
        EXPECT_FALSE(r.ok()); EXPECT_TRUE(r.bytes.empty());
    }
    f.put(12U, 0U); f.put(52U, 1U);
    EXPECT_FALSE(C::convert(f.bytes, M::NinjaEndianContext(E::Big), E::Little).ok());
    f.put(52U, 0U); f.put(4U, UINT32_MAX);
    EXPECT_EQ(C::convert(f.bytes, M::NinjaEndianContext(E::Big), E::Little).status, Status::Invalid);
}

TEST(NinjaEndianConverter, CoversAllPolygonDispatchBranchesWithDeclaredSizes) {
    for (const unsigned type : {0U,1U,2U,3U,4U,5U,8U,9U,17U,18U,19U,20U,21U,22U,23U,24U,25U,26U,27U,28U,29U,30U,31U,56U,57U,58U,64U,65U,66U,67U,68U,69U,70U,71U,72U,73U,74U,75U}) {
        SCOPED_TRACE(type);
        Fixture f("NJCM"); node(f);
        const auto attach = f.bytes.size(); f.pointer(12U, attach);
        f.word(0U); f.word(0U); for (unsigned i = 0; i < 4; ++i) f.word(0x3f123456U);
        const auto p = f.bytes.size(); f.pointer(attach + 4U, p);
        f.word(type | 0x1200U, 2U);
        if (type == 8 || type == 9) f.word(0x1234U, 2U);
        else if (type >= 16) {
            const auto sizePos = f.bytes.size(); f.word(0U, 2U);
            if (type < 32) {
                const unsigned components = type == 24 ? 6U : ((type & 1U) + ((type >> 1U) & 1U) + ((type >> 2U) & 1U)) * 2U;
                for (unsigned i = 0; i < components; ++i) f.word(0x1234U + i, 2U);
            } else if (type < 64) {
                f.word(1U, 2U);
                if (type == 58) f.word(0xfffdU, 2U);
                for (unsigned i = 0; i < (type == 57 ? 4U : 3U); ++i) f.word(0x1234U + i, 2U);
            } else {
                f.word(0xc001U, 2U); f.word(0xfffdU, 2U);
                const auto t = static_cast<M::Mesh::Chunk::PolyChunkType>(type);
                const auto uv = M::Mesh::Chunk::get_strip_texcoord_count(t);
                const auto normals = M::Mesh::Chunk::check_strip_has_normals(t);
                const auto colors = M::Mesh::Chunk::check_strip_has_colors(t);
                for (unsigned i = 0; i < 3; ++i) {
                    f.word(0x1234U + i, 2U);
                    for (int u = 0; u < uv * 2 + (normals ? 3 : colors ? 2 : 0); ++u) f.word(0x2345U + u, 2U);
                    if (i == 2) for (unsigned a = 0; a < 3; ++a) f.word(0x3456U + a, 2U);
                }
            }
            f.put(sizePos, static_cast<std::uint32_t>((f.bytes.size() - p - 4U) / 2U), 2U);
        }
        f.word(255U, 2U); f.finish();
        check(f, M::NinjaEndianContext(E::Big));
    }
}

TEST(SpiceModelingTextureListCodec, EncodesKnownBytesForBothTagsAndOrders) {
    const std::array<M::NinjaTextureListRecord, 1> records{{{"a", {0x12345678U, 0x9abcdef0U}}}};
    for (auto endian : {E::Big, E::Little}) for (const auto* tag : {"NJTL", "GJTL"}) {
        Fixture expected(tag, endian);
        expected.put(8U, 8U); expected.put(12U, 1U);
        expected.put(16U, 20U); expected.put(20U, 0x12345678U); expected.put(24U, 0x9abcdef0U);
        expected.bytes.insert(expected.bytes.end(), {'a',0,0,0});
        expected.pof({0x40U, 0x42U, 0U, 0U});
        const auto encoded = M::NinjaTextureListCodec::encode(records, endian, tag);
        ASSERT_TRUE(encoded.ok());
        EXPECT_EQ(encoded.bytes, expected.bytes);
    }
    EXPECT_EQ(records.front().name, "a");
}

TEST(SpiceModelingTextureListCodec, EncodesEmptyListAndRejectsInvalidNamesAndTags) {
    for (auto endian : {E::Big, E::Little}) {
        const auto empty = M::NinjaTextureListCodec::encode({}, endian);
        ASSERT_TRUE(empty.ok());
        EXPECT_TRUE(C::inspect(empty.bytes, M::NinjaEndianContext(endian)).complete);
    }
    const std::array<M::NinjaTextureListRecord, 1> invalid{{{std::string("a\0b", 3U), {}}}};
    const auto failed = M::NinjaTextureListCodec::encode(invalid, E::Little);
    EXPECT_FALSE(failed.ok()); EXPECT_TRUE(failed.bytes.empty());
    EXPECT_FALSE(M::NinjaTextureListCodec::encode({}, E::Big, "BAD!").ok());
}
