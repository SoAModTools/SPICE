#include "SpiceMLD/SpiceMLD.h"

#include <algorithm>
#include <bit>
#include <limits>
#include <stdexcept>
#include <gtest/gtest.h>

namespace {
using namespace spice::mld;
using Endian = spice::root::Endian;
using Outcome = MldContractOutcome;
constexpr auto profileId = "gc-us-existing-research";

MldContractInspectionContext context() { return { profileId, Endian::Big }; }
const MldContractRegistry& registry() { return MldContractRegistry::builtIn(); }
bool diagnostic(const auto& result, const std::string& code) {
    return std::any_of(result.diagnostics.begin(), result.diagnostics.end(), [&](const auto& d) { return d.code == code; });
}
Outcome outcome(const MldContractInspectionResult& result, const std::string& id) {
    const auto i = std::find_if(result.rules.begin(), result.rules.end(), [&](const auto& r) { return r.id == id; });
    EXPECT_NE(i, result.rules.end()); return i == result.rules.end() ? Outcome::Unresolved : i->outcome;
}
void put(std::vector<std::uint8_t>& bytes, std::size_t at, std::uint32_t v, unsigned width = 4, Endian endian = Endian::Big) {
    ASSERT_LE(at + width, bytes.size());
    for (unsigned i = 0; i < width; ++i) bytes[at + i] = static_cast<std::uint8_t>(v >> (8U * (endian == Endian::Big ? width - i - 1 : i)));
}
MldDocument document(std::string name, std::vector<std::uint32_t> parameters = {}) {
    MldDocument doc; MldEntry entry; entry.id = {1}; entry.functionName = std::move(name);
    entry.functionParameters = std::move(parameters); doc.entries.push_back(std::move(entry)); return doc;
}
MldContractProfile customProfile(MldContractLayout layout) {
    MldContractProfile p; p.id = "custom"; p.commonLayouts.push_back(std::move(layout)); return p;
}
MldContractLayout fixedLayout(std::uint64_t size) {
    MldContractLayout l; l.id = "layout"; l.extent.kind = MldContractExtentKind::Fixed; l.extent.bytes = size; return l;
}
MldContractInspectionResult inspectCustom(MldContractLayout l, std::span<const std::uint8_t> bytes,
    MldContractInspectionContext c = { "custom", Endian::Big }) {
    MldContractRegistry r({customProfile(std::move(l))}); return MldContractInspector::inspectLayout(r, "", "layout", bytes, c);
}
}

TEST(MldContracts, BuiltInInventoryRetainsPartialCoverageAndExactRoutes) {
    const auto& r = registry(); ASSERT_EQ(r.profiles().size(), 1U);
    const auto& p = r.profiles().front(); ASSERT_EQ(p.contracts.size(), 193U);
    EXPECT_EQ(p.region, "US"); EXPECT_EQ(p.platform, MldPlatform::GameCube); EXPECT_EQ(p.endian, Endian::Big);
    std::size_t named{}, reviewed{}, layouts = p.commonLayouts.size(), rules = p.commonRules.size(), bodies{};
    for (const auto& c : p.contracts) {
        named += c.route == MldContractRoute::NamedTable;
        reviewed += c.normalization == MldContractNormalization::ReviewedPartial;
        EXPECT_FALSE(c.storageComplete);
        layouts += c.layouts.size(); rules += c.rules.size();
        for (const auto& l : c.layouts) bodies += l.id.starts_with("record-type-");
        if (c.normalization == MldContractNormalization::EvidenceOnly) {
            EXPECT_TRUE(c.layouts.empty()); EXPECT_TRUE(c.rules.empty()); EXPECT_FALSE(c.unresolved.empty());
        }
    }
    EXPECT_EQ(named, 184U); EXPECT_EQ(reviewed, 32U); EXPECT_EQ(layouts, 48U); EXPECT_EQ(rules, 57U); EXPECT_EQ(bodies, 21U);
    EXPECT_TRUE(MldContractRegistry::validate(r.profiles()).empty());
    EXPECT_EQ(r.find(profileId, "wall")->route, MldContractRoute::NamedTable);
    EXPECT_EQ(r.find(profileId, "commonC")->route, MldContractRoute::CommSpecial);
    EXPECT_EQ(r.find(profileId, "goscript")->route, MldContractRoute::Fallback);
    EXPECT_EQ(r.find(profileId, "motscptuv")->route, MldContractRoute::UnresolvedExactName);
    EXPECT_EQ(r.find(profileId, "Wall"), nullptr); EXPECT_EQ(r.find("gc-eu", "wall"), nullptr);
    EXPECT_EQ(r.find("dreamcast", "wall"), nullptr);
}

TEST(MldContracts, SchemaRejectsInvalidDefinitionsAtomically) {
    auto check = [](MldContractProfile p, std::string code) {
        const std::vector profiles{p}; const auto diagnostics = MldContractRegistry::validate(profiles);
        EXPECT_TRUE(std::any_of(diagnostics.begin(), diagnostics.end(), [&](const auto& d) { return d.code == code; }));
        EXPECT_THROW(MldContractRegistry({p}), std::invalid_argument);
    };
    auto l = fixedLayout(8); l.fields = {{"a", 0, MldContractStorage::U32}, {"b", 2, MldContractStorage::Raw32}};
    check(customProfile(l), "schema.overlap");
    l.fields[1].offset = 8; check(customProfile(l), "schema.bounds");
    l.fields[1].offset = std::numeric_limits<std::uint64_t>::max(); check(customProfile(l), "schema.bounds");
    l.fields.resize(1); l.fields[0].evidence = {"missing"}; check(customProfile(l), "schema.evidence");
    l.fields[0].evidence.clear(); l.storageComplete = true; check(customProfile(l), "schema.completeness");
    l.fields[0].count = 2; l.fields[0].basis = MldContractBasis::CopyLayoutUnresolved;
    check(customProfile(l), "schema.completeness");
    l.fields[0].basis = MldContractBasis::CodeSupported; l.storageComplete = false;
    auto p = customProfile(l); p.commonLayouts.push_back(l); check(p, "schema.identity");
    p = customProfile(l); p.commonLayouts[0].extent.kind = MldContractExtentKind::Affine;
    p.commonLayouts[0].extent.strideBytes = 4; p.commonLayouts[0].extent.count = MldContractValue::field("missing");
    check(p, "schema.reference");
    p = customProfile(l); MldContractRule rule; rule.id = "rule"; rule.check = MldContractCheck::Equality;
    rule.right = MldContractValue::literal(std::numeric_limits<std::int64_t>::max()); rule.right.multiplier = 2;
    p.commonRules.push_back(rule); check(p, "schema.arithmetic");
    p.commonRules[0].right = MldContractValue::literal(1); p.commonRules[0].basis = MldContractBasis::CorpusObserved;
    check(p, "schema.observation");
}

TEST(MldContracts, ExplicitAliasesAndIndependentRegistriesAreSupported) {
    auto l = fixedLayout(4); l.fields = {{"raw", 0, MldContractStorage::Raw32}, {"float", 0, MldContractStorage::F32}};
    l.fields[1].aliasOf = "raw"; l.storageComplete = true;
    const auto result = inspectCustom(l, std::vector<std::uint8_t>{0x7f,0x80,0x00,0x01});
    ASSERT_EQ(result.fields.size(), 2U); EXPECT_EQ(result.fields[0].rawBits[0], 0x7f800001U);
    EXPECT_EQ(result.fields[1].rawBits[0], 0x7f800001U); EXPECT_TRUE(result.unresolvedRanges.empty());
    l.fields[1].storage = MldContractStorage::Bytes; l.fields[1].count = 4;
    EXPECT_THROW(MldContractRegistry({customProfile(l)}), std::invalid_argument);
    EXPECT_EQ(registry().profile("custom"), nullptr);
}

TEST(MldContracts, ConditionsDistinguishFalseMissingAndTrueContext) {
    auto l = fixedLayout(4); l.fields = {{"value", 0, MldContractStorage::U32}};
    l.fields[0].condition = MldContractCondition::path("active");
    const std::vector<std::uint8_t> bytes{0x12,0x34,0x56,0x78};
    auto result = inspectCustom(l, bytes); ASSERT_EQ(result.fields.size(), 1U);
    EXPECT_EQ(result.fields[0].applicability, Outcome::Unresolved); EXPECT_EQ(result.unresolvedRanges.size(), 1U);
    auto c = MldContractInspectionContext{"custom", Endian::Big}; c.paths["active"] = false;
    result = inspectCustom(l, bytes, c); EXPECT_TRUE(result.fields.empty()); EXPECT_EQ(result.unresolvedRanges.size(), 1U);
    c.paths["active"] = true; result = inspectCustom(l, bytes, c);
    ASSERT_EQ(result.fields.size(), 1U); EXPECT_EQ(result.fields[0].applicability, Outcome::Satisfied);
    EXPECT_TRUE(result.unresolvedRanges.empty()); EXPECT_EQ(result.fields[0].rawBits[0], 0x12345678U);
}

TEST(MldContracts, BooleanAndArithmeticExpressionsAreChecked) {
    auto l = fixedLayout(4); l.fields = {{"value", 0, MldContractStorage::I32}};
    MldContractCondition comparison; comparison.kind = MldContractConditionKind::Compare;
    comparison.left = MldContractValue::field("value"); comparison.right = MldContractValue::literal(-7);
    comparison.comparison = MldContractComparison::Equal;
    MldContractCondition all; all.kind = MldContractConditionKind::All;
    all.children = {comparison, MldContractCondition::path("active")}; l.fields[0].condition = all;
    auto c = MldContractInspectionContext{"custom", Endian::Big}; c.paths["active"] = true;
    const std::vector<std::uint8_t> negative{0xff,0xff,0xff,0xf9};
    EXPECT_TRUE(inspectCustom(l, negative, c).unresolvedRanges.empty());
    c.paths["active"] = false; EXPECT_TRUE(inspectCustom(l, negative, c).fields.empty());
    all.kind = MldContractConditionKind::Any; l.fields[0].condition = all;
    EXPECT_TRUE(inspectCustom(l, negative, c).unresolvedRanges.empty());
    MldContractCondition invert; invert.kind = MldContractConditionKind::Not; invert.children = {comparison};
    l.fields[0].condition = invert; EXPECT_TRUE(inspectCustom(l, negative, c).fields.empty());
    l.fields[0].condition = comparison; l.fields[0].condition.left.multiplier = std::numeric_limits<std::int64_t>::max();
    EXPECT_EQ(inspectCustom(l, negative, c).fields[0].applicability, Outcome::Unresolved);
}

TEST(MldContracts, CommonContainerLayoutsPreserveTheirDistinctPhysicalConventions) {
    const auto* list = registry().layout(profileId, "", "entry-texture-list-header"); ASSERT_NE(list, nullptr);
    ASSERT_EQ(list->fields.size(), 2U); EXPECT_EQ(list->fields[0].offset, 0U); EXPECT_EQ(list->fields[0].storage, MldContractStorage::Pointer32);
    EXPECT_EQ(list->fields[1].offset, 4U); EXPECT_EQ(list->fields[1].id, "slot_count");
    std::vector<std::uint8_t> slots(16); put(slots,0,3); put(slots,4,0x1234); put(slots,12,0x5678);
    auto r = MldContractInspector::inspectLayout(registry(), "", "counted-resource-slots", slots, context());
    EXPECT_TRUE(r.unresolvedRanges.empty()); ASSERT_EQ(r.fields.size(), 4U);
    EXPECT_EQ(r.fields[2].rawBits[0], 0U); EXPECT_EQ(r.fields[3].range.offset, 12U);
    std::vector<std::uint8_t> entry(104); r = MldContractInspector::inspectLayout(registry(), "", "index-entry", entry, context());
    ASSERT_EQ(r.unresolvedRanges.size(), 1U); EXPECT_EQ(r.unresolvedRanges[0].range, (MldContractRange{56,12}));
    EXPECT_FALSE(r.declaredStorageComplete);
}

TEST(MldContracts, MissingProfileEndianAndUnknownDispatchAreExplicit) {
    auto doc = document("wall", {1}); auto c = context(); c.profileId = "dc-us";
    EXPECT_TRUE(diagnostic(MldContractInspector::inspectEntry(registry(), doc, {1}, c), "profile.unavailable"));
    c = context(); c.storageEndian = Endian::Little;
    auto r = MldContractInspector::inspectEntry(registry(), doc, {1}, c);
    EXPECT_TRUE(diagnostic(r, "profile.endian")); EXPECT_TRUE(r.fields.empty());
    c.storageEndian.reset(); EXPECT_TRUE(diagnostic(MldContractInspector::inspectEntry(registry(), doc, {1}, c), "endian.required"));
    EXPECT_TRUE(diagnostic(MldContractInspector::inspectEntry(registry(), doc, {99}, context()), "entry.unavailable"));
    doc.entries[0].functionName = "new_handler"; r = MldContractInspector::inspectEntry(registry(), doc, {1}, context());
    EXPECT_FALSE(r.route.has_value()); EXPECT_TRUE(diagnostic(r,"contract.unavailable"));
    doc.entries[0].functionName = "commCustom"; r = MldContractInspector::inspectEntry(registry(), doc, {1}, context());
    EXPECT_EQ(r.route, MldContractRoute::CommSpecial); EXPECT_FALSE(r.declaredStorageComplete);
}

TEST(MldContracts, SetupPresenceIsGuardedAndDistinguishesPresentEmptyLists) {
    auto doc = document("wall"); auto c = context();
    auto r = MldContractInspector::inspectEntry(registry(), doc, {1}, c);
    EXPECT_EQ(outcome(r,"common/ground-list-presence"), Outcome::Unresolved);
    c.paths["common.index-thread"] = true; c.paths["common.binder"] = true;
    r = MldContractInspector::inspectEntry(registry(), doc, {1}, c);
    EXPECT_EQ(outcome(r,"common/ground-list-presence"), Outcome::Violated);
    EXPECT_EQ(outcome(r,"common/motion-list-presence"), Outcome::Violated);
    doc.entries[0].presentEmptyLists.groundSlots = true; doc.entries[0].presentEmptyLists.motionSlots = true;
    r = MldContractInspector::inspectEntry(registry(), doc, {1}, c);
    EXPECT_EQ(outcome(r,"common/ground-list-presence"), Outcome::Satisfied);
    EXPECT_EQ(outcome(r,"common/motion-list-presence"), Outcome::Satisfied);
    c.paths["common.binder"] = false;
    EXPECT_EQ(outcome(MldContractInspector::inspectEntry(registry(), doc, {1}, c), "common/motion-list-presence"), Outcome::NotApplicable);
}

TEST(MldContracts, GuardedMinimumsCountSlotsIncludingNullHoles) {
    auto doc = document("promi", std::vector<std::uint32_t>(14)); doc.entries[0].objectSlots.resize(12); doc.entries[0].motionSlots.resize(6);
    auto c = context(); auto r = MldContractInspector::inspectEntry(registry(), doc, {1}, c);
    EXPECT_EQ(outcome(r,"handler/active-object-count"), Outcome::Unresolved);
    c.paths["promi.active-spawn"] = true; r = MldContractInspector::inspectEntry(registry(), doc, {1}, c);
    EXPECT_EQ(outcome(r,"handler/active-object-count"), Outcome::Satisfied);
    EXPECT_EQ(outcome(r,"handler/active-motion-count"), Outcome::Satisfied);
    doc.entries[0].motionSlots.pop_back(); r = MldContractInspector::inspectEntry(registry(), doc, {1}, c);
    EXPECT_EQ(outcome(r,"handler/active-motion-count"), Outcome::Violated);
}

TEST(MldContracts, MotloopChecksItsEquationAndCannotUseSpoofedMissingParameters) {
    auto doc = document("motloop", std::vector<std::uint32_t>(19)); doc.entries[0].functionParameters[10] = 2;
    auto c = context(); auto r = MldContractInspector::inspectEntry(registry(), doc, {1}, c);
    EXPECT_EQ(outcome(r,"handler/sequence-count"), Outcome::Satisfied);
    EXPECT_EQ(std::count_if(r.fields.begin(),r.fields.end(),[](const auto& f){return f.layoutId == "sequence-records";}), 8);
    doc.entries[0].functionParameters.pop_back(); r = MldContractInspector::inspectEntry(registry(), doc, {1}, c);
    EXPECT_EQ(outcome(r,"handler/sequence-count"), Outcome::Violated); EXPECT_TRUE(diagnostic(r,"repeat.bounds"));
    doc.entries[0].functionParameters.resize(10); c.values["parameter.10"] = 0; c.values["parameters.count"] = 11;
    r = MldContractInspector::inspectEntry(registry(), doc, {1}, c);
    EXPECT_EQ(outcome(r,"handler/sequence-count"), Outcome::Unresolved);
}

TEST(MldContracts, FixedBindingsRetainHighSlotsAndDoNotPairByIndex) {
    auto doc = document("moonfish"); doc.entries[0].objectSlots.resize(2); doc.entries[0].motionSlots.resize(14);
    doc.objects.push_back({{11}}); doc.entries[0].objectSlots[1] = MldObjectId{11};
    for (std::size_t i=10;i<14;++i) { doc.motions.push_back({{i+100}}); doc.entries[0].motionSlots[i] = MldMotionId{i+100}; }
    auto c = context(); c.paths["moonfish.child-object-1"] = true;
    c.values["moonfish.child-object-1.motionSlot"] = 12;
    auto r = MldContractInspector::inspectEntry(registry(), doc, {1}, c);
    EXPECT_EQ(outcome(r,"handler/child-object-1"), Outcome::Satisfied);
    EXPECT_EQ(outcome(r,"handler/optional-child-object-2"), Outcome::Unresolved);
    doc.entries[0].motionSlots[12].reset(); r = MldContractInspector::inspectEntry(registry(), doc, {1}, c);
    EXPECT_EQ(outcome(r,"handler/child-object-1"), Outcome::Violated);
}

TEST(MldContracts, CandidateMotionsNeedSelectionAndUnqualifiedNullabilityRemainsUnknown) {
    auto doc = document("moonfish"); doc.entries[0].objectSlots.resize(4); doc.entries[0].motionSlots.resize(14);
    doc.objects.push_back({{11}}); doc.objects.push_back({{12}});
    doc.entries[0].objectSlots[1] = MldObjectId{11}; doc.entries[0].objectSlots[3] = MldObjectId{12};
    doc.motions.push_back({{101}}); doc.entries[0].motionSlots[12] = MldMotionId{101};
    auto c = context(); c.paths["moonfish.child-object-1"] = true;
    auto r = MldContractInspector::inspectEntry(registry(), doc, {1}, c);
    EXPECT_EQ(outcome(r,"handler/child-object-1"), Outcome::Unresolved);
    c.values["moonfish.child-object-1.motionSlot"] = 12;
    c.paths["moonfish.effect-object-3"] = true;
    r = MldContractInspector::inspectEntry(registry(), doc, {1}, c);
    EXPECT_EQ(outcome(r,"handler/child-object-1"), Outcome::Satisfied); // Other candidate slots may be null.
    EXPECT_EQ(outcome(r,"handler/effect-object-3"), Outcome::Unresolved);
    EXPECT_TRUE(diagnostic(r,"binding.nullability-unresolved"));
    c.values["moonfish.child-object-1.motionSlot"] = 99;
    r = MldContractInspector::inspectEntry(registry(), doc, {1}, c);
    EXPECT_EQ(outcome(r,"handler/child-object-1"), Outcome::Unresolved);
    EXPECT_TRUE(diagnostic(r,"binding.selection-unresolved"));
}

TEST(MldContracts, ParentAwareLookupAndDirectSelectorsHaveDifferentMissingSlotResults) {
    MldContractProfile p; p.id = "custom";
    MldEntryContract c; c.name = "test"; c.normalization = MldContractNormalization::ReviewedPartial;
    MldContractRule rule; rule.id = "direct"; rule.check = MldContractCheck::Binding; rule.primaryMotionSlots = {2};
    rule.basis = MldContractBasis::CodeSupported; c.rules.push_back(rule);
    rule.id = "parent"; rule.parentAware = true; c.rules.push_back(rule);
    rule.id = "nullable"; rule.primaryMotionSlots.clear(); rule.secondaryMotionSlots = {0}; rule.secondaryMayBeNull = true;
    c.rules.push_back(rule); p.contracts.push_back(c); MldContractRegistry r({p});
    auto doc = document("test"); doc.entries[0].motionSlots.resize(1);
    const auto result = MldContractInspector::inspectEntry(r,doc,{1},{"custom",Endian::Big});
    EXPECT_EQ(outcome(result,"handler/direct"),Outcome::Violated);
    EXPECT_EQ(outcome(result,"handler/parent"),Outcome::Unresolved);
    EXPECT_EQ(outcome(result,"handler/nullable"),Outcome::Satisfied);
    const auto d = std::find_if(result.diagnostics.begin(),result.diagnostics.end(),[](const auto& d){return d.code=="binding.motion-slot";});
    ASSERT_NE(d,result.diagnostics.end()); EXPECT_EQ(d->slot,2U); EXPECT_EQ(d->entryId,MldEntryId{1});
}

TEST(MldContracts, DynamicCursorAndTextureSelectorsStayQueryableWithoutInventedRequirements) {
    const auto* ship = registry().find(profileId,"fldShip"); ASSERT_NE(ship,nullptr);
    ASSERT_EQ(ship->rules.size(),3U);
    EXPECT_NE(ship->rules[0].description.find("otherwise use style 6"),std::string::npos);
    EXPECT_NE(ship->rules[1].description.find("sequential motion cursor"),std::string::npos);
    auto doc = document("fldShip"); doc.entries[0].objectSlots.resize(3);
    const auto r = MldContractInspector::inspectEntry(registry(),doc,{1},context());
    EXPECT_EQ(outcome(r,"handler/part-motion-cursor"),Outcome::Unresolved);
    const auto* logical = registry().find(profileId,"fldEfcontrol"); ASSERT_NE(logical,nullptr);
    EXPECT_EQ(logical->rules[0].kind,MldContractRuleKind::Selection);
    EXPECT_EQ(logical->rules[0].check,MldContractCheck::Description);
    const auto* camera = registry().find(profileId,"eff_camera"); ASSERT_NE(camera,nullptr);
    EXPECT_FALSE(camera->rules[1].objectSlot.has_value()); // Timing reads are not object animation bindings.
}

TEST(MldContracts, ConditionalOrUninterpretedCountFieldsCannotDriveArrayTraversal) {
    MldContractLayout l; l.id="layout"; l.extent.kind=MldContractExtentKind::BoundedRecord;
    l.fields={{"count",0,MldContractStorage::U32}}; l.fields[0].condition=MldContractCondition::path("count-known");
    MldContractRepeat r; r.id="values";r.offset=4;r.strideBytes=4;r.count=MldContractValue::field("count");
    r.fields={{"value",0,MldContractStorage::Raw32}};l.repeats.push_back(r);
    const std::vector<std::uint8_t> bytes{0,0,0,1,0x12,0x34,0x56,0x78};
    auto result=inspectCustom(l,bytes); EXPECT_TRUE(diagnostic(result,"repeat.unresolved"));
    EXPECT_EQ(result.fields.size(),1U);
    auto c=MldContractInspectionContext{"custom",Endian::Big};c.paths["count-known"]=true;
    result=inspectCustom(l,bytes,c);ASSERT_EQ(result.fields.size(),2U);EXPECT_TRUE(result.unresolvedRanges.empty());
    l.fields[0].basis=MldContractBasis::Unresolved;
    EXPECT_TRUE(diagnostic(inspectCustom(l,bytes,c),"repeat.unresolved"));
}

TEST(MldContracts, CustomLittleEndianStorageUsesExplicitProfileAndPreservesBitPatterns) {
    auto l=fixedLayout(8);l.fields={{"short",0,MldContractStorage::I16},{"byte",2,MldContractStorage::I8},{"flag",3,MldContractStorage::U8},{"float",4,MldContractStorage::F32}};
    l.storageComplete=true;auto p=customProfile(l);p.endian=Endian::Little;MldContractRegistry r({p});
    const std::vector<std::uint8_t> bytes{0xcd,0xab,0x81,0x42,0x01,0,0x80,0x7f};
    const auto result=MldContractInspector::inspectLayout(r,"","layout",bytes,{"custom",Endian::Little});
    ASSERT_EQ(result.fields.size(),4U);EXPECT_EQ(result.fields[0].rawBits[0],0xabcdU);
    EXPECT_EQ(result.fields[1].rawBits[0],0x81U);EXPECT_EQ(result.fields[3].rawBits[0],0x7f800001U);
    EXPECT_TRUE(result.unresolvedRanges.empty());
    EXPECT_TRUE(diagnostic(MldContractInspector::inspectLayout(r,"","layout",bytes,{"custom",Endian::Big}),"profile.endian"));
}

TEST(MldContracts, IndependentConstantRepeatRegionsAndBoundsAreValidated) {
    auto l=fixedLayout(16);
    MldContractRepeat first; first.id="first";first.strideBytes=4;first.count=MldContractValue::literal(2);
    first.fields={{"word",0,MldContractStorage::U32}};
    auto second=first;second.id="second";second.offset=8;
    l.repeats={first,second};l.storageComplete=true;
    EXPECT_TRUE(inspectCustom(l,std::vector<std::uint8_t>(16)).unresolvedRanges.empty());
    auto withEmpty=l;auto empty=first;empty.id="empty";empty.offset=4;empty.count=MldContractValue::literal(0);
    withEmpty.repeats.push_back(empty);
    EXPECT_TRUE(inspectCustom(withEmpty,std::vector<std::uint8_t>(16)).unresolvedRanges.empty());
    l.repeats[1].offset=4;EXPECT_THROW(MldContractRegistry({customProfile(l)}),std::invalid_argument);
    l.repeats[1].offset=8;l.repeats[1].count=MldContractValue::literal(-1);
    EXPECT_THROW(MldContractRegistry({customProfile(l)}),std::invalid_argument);
    l.repeats[1].count=MldContractValue::literal(std::numeric_limits<std::int64_t>::max());
    EXPECT_THROW(MldContractRegistry({customProfile(l)}),std::invalid_argument);
}

TEST(MldContracts, PhysicallyAbsentParametersDoNotAcquireInventedByteRanges) {
    auto doc=document("wall");auto c=context();c.storageEndian.reset();
    auto r=MldContractInspector::inspectEntry(registry(),doc,{1},c);
    EXPECT_TRUE(r.unresolvedRanges.empty());EXPECT_FALSE(diagnostic(r,"endian.required"));
    doc.entries[0].presentEmptyLists.functionParameters=true;
    r=MldContractInspector::inspectEntry(registry(),doc,{1},c);
    EXPECT_TRUE(diagnostic(r,"endian.required"));ASSERT_EQ(r.unresolvedRanges.size(),1U);
    EXPECT_EQ(r.unresolvedRanges[0].range,(MldContractRange{0,4}));
}

namespace {
struct BodyCase { const char* handler; int type; unsigned prefix, stride, countOffset, countWidth; bool complete; };
const BodyCase bodyCases[] = {
    {"deformv",2,64,0,0,0,false},{"deformv",3,64,0,0,0,false},{"deformv",4,4,0,0,0,true},
    {"deformv",5,8,8,2,2,true},{"deformv",6,8,8,2,2,true},
    {"drop",2,32,0,0,0,true},{"drop",3,12,0,0,0,true},{"drop",4,32,0,0,0,true},{"drop",5,20,0,0,0,true},{"drop",6,4,8,0,2,true},
    {"fscranim",2,4,8,2,2,true},{"fscranim",3,4,4,3,1,false},{"fscranim",4,8,8,6,2,false},
    {"linePut",1,0,0,0,0,false},{"linePut",2,4,8,0,2,true},{"linePut",3,4,8,0,2,true},{"linePut",4,4,20,0,2,true},
    {"linePut",5,4,8,0,4,true},{"linePut",6,4,8,0,4,true},{"linePut",7,4,0,0,0,true},{"linePut",8,28,0,0,0,true}
};
}

TEST(MldContracts, EveryPromotedPackedBodyMatchesIndependentlySpecifiedExtents) {
    for (const auto& body : bodyCases) for (const unsigned count : {1U,2U}) {
        SCOPED_TRACE(std::string(body.handler) + "/" + std::to_string(body.type) + "/" + std::to_string(count));
        std::vector<std::uint8_t> bytes(body.prefix + count*body.stride);
        for (std::size_t i=0;i<bytes.size();++i) bytes[i]=static_cast<std::uint8_t>(0x81+i*7);
        if (body.countWidth) put(bytes,body.countOffset,count,body.countWidth);
        const auto before = bytes;
        auto r = MldContractInspector::inspectLayout(registry(),body.handler,"record-type-"+std::to_string(body.type),bytes,context());
        EXPECT_FALSE(diagnostic(r,"extent.mismatch")); EXPECT_FALSE(diagnostic(r,"repeat.bounds"));
        EXPECT_EQ(r.declaredStorageComplete, body.complete);
        if (body.complete) EXPECT_TRUE(r.unresolvedRanges.empty());
        else if (!bytes.empty()) EXPECT_FALSE(r.unresolvedRanges.empty());
        EXPECT_EQ(bytes,before);
        if (body.prefix) {
            bytes.pop_back(); r=MldContractInspector::inspectLayout(registry(),body.handler,"record-type-"+std::to_string(body.type),bytes,context());
            EXPECT_TRUE(diagnostic(r,"extent.mismatch") || diagnostic(r,"extent.unresolved"));
        }
    }
}

TEST(MldContracts, FsCrAnimFullWordAndLinePutByteLanesRetainRawBits) {
    std::vector<std::uint8_t> bytes(16); put(bytes,6,1,2); put(bytes,12,0x81234567);
    auto r=MldContractInspector::inspectLayout(registry(),"fscranim","record-type-4",bytes,context());
    const auto word=std::find_if(r.fields.begin(),r.fields.end(),[](const auto& f){return f.fieldId=="entries[0].word_01";});
    ASSERT_NE(word,r.fields.end()); EXPECT_EQ(word->storage,MldContractStorage::Raw32); EXPECT_EQ(word->range,(MldContractRange{12,4}));
    EXPECT_EQ(word->rawBits[0],0x81234567U); EXPECT_FALSE(r.unresolvedRanges.empty());
    bytes.resize(28); bytes[0]=0x12;bytes[1]=0x34;bytes[2]=0x56;bytes[3]=0x78;put(bytes,8,0x7f800001);
    r=MldContractInspector::inspectLayout(registry(),"linePut","record-type-8",bytes,context());
    ASSERT_EQ(r.fields[0].rawBits.size(),4U); EXPECT_EQ(r.fields[0].rawBits,(std::vector<std::uint32_t>{0x12,0x34,0x56,0x78}));
    EXPECT_EQ(r.fields[2].rawBits[0],0x7f800001U);
}

TEST(MldContracts, NegativeAndUnresolvedRepeatCountsNeverBecomeUnsignedLengths) {
    std::vector<std::uint8_t> bytes(12); put(bytes,2,0xffff,2);
    auto r=MldContractInspector::inspectLayout(registry(),"fscranim","record-type-2",bytes,context());
    EXPECT_TRUE(diagnostic(r,"extent.unresolved")); EXPECT_TRUE(diagnostic(r,"repeat.unresolved"));
    auto doc=document("eff_motLight",std::vector<std::uint32_t>(99));
    r=MldContractInspector::inspectEntry(registry(),doc,{1},context());
    EXPECT_TRUE(diagnostic(r,"repeat.unresolved"));
    EXPECT_EQ(std::count_if(r.fields.begin(),r.fields.end(),[](const auto& f){return f.layoutId=="keyframe-row-shape";}),0);
}

TEST(MldContracts, PackedDocumentInspectionReconstructsNativeBytesAndStopsAtUnknownRecords) {
    auto doc=document("drop",std::vector<std::uint32_t>(13));
    // parameter[8]: GC I16 payload length 3, I16 type 3; body is two F32 and two Raw16.
    doc.entries[0].functionParameters[8]=0x00030003;
    doc.entries[0].functionParameters[9]=0x7f800001;
    doc.entries[0].functionParameters[10]=0x80000000;
    doc.entries[0].functionParameters[11]=0x1234abcd;
    doc.entries[0].functionParameters[12]=0x00000063; // unknown type 99, zero length.
    const auto before=doc.entries[0].functionParameters;
    const auto r=MldContractInspector::inspectEntry(registry(),doc,{1},context());
    ASSERT_EQ(r.records.size(),1U); EXPECT_EQ(r.records[0].offset,36U); EXPECT_EQ(r.records[0].payloadBytes,12U);
    const auto halves=std::find_if(r.fields.begin(),r.fields.end(),[](const auto& f){return f.fieldId=="halfwords";});
    ASSERT_NE(halves,r.fields.end()); EXPECT_EQ(halves->rawBits,(std::vector<std::uint32_t>{0x1234,0xabcd}));
    EXPECT_TRUE(diagnostic(r,"stream.unknown-record")); EXPECT_EQ(doc.entries[0].functionParameters,before);
    EXPECT_TRUE(std::any_of(r.unresolvedRanges.begin(),r.unresolvedRanges.end(),[](const auto& r){return r.range.offset==52 && r.range.size==4;}));
}

TEST(MldContracts, MalformedStreamsAndLinePutTerminationRemainBounded) {
    auto doc=document("drop",std::vector<std::uint32_t>(9)); doc.entries[0].functionParameters[8]=0xffff0002;
    EXPECT_TRUE(diagnostic(MldContractInspector::inspectEntry(registry(),doc,{1},context()),"stream.termination-unresolved"));
    doc.entries[0].functionParameters[8]=0x7fff0002;
    EXPECT_TRUE(diagnostic(MldContractInspector::inspectEntry(registry(),doc,{1},context()),"stream.bounds"));
    doc=document("linePut",std::vector<std::uint32_t>(11)); doc.entries[0].functionParameters[8]=0x00010006;
    doc.entries[0].functionParameters[9]=0; // Known type-6 shape, no points. Storage coverage is not zero-count runtime proof.
    doc.entries[0].functionParameters[10]=0x00000063;
    auto r=MldContractInspector::inspectEntry(registry(),doc,{1},context());
    ASSERT_EQ(r.records.size(),1U); EXPECT_FALSE(diagnostic(r,"stream.unknown-record"));
    EXPECT_FALSE(r.unresolvedRanges.empty()); EXPECT_TRUE(diagnostic(r,"stream.grammar-unresolved"));
}

TEST(MldContracts, InspectionDoesNotChangeWriterReadinessOrOutput) {
    auto doc=document("mod_handler",{0x7f800001,0x12345678});
    doc.layout.push_back(doc.entries[0].id);
    MldWriteTarget target; target.wrapper=MldWrapper::Raw;
    const auto before=MldDocumentWriter::write(doc,target);
    ASSERT_TRUE(before.ok()); ASSERT_FALSE(before.bytes.empty());
    const auto validation=MldDocumentValidator::validate(doc,target);
    const auto r=MldContractInspector::inspectEntry(registry(),doc,{1},context());
    EXPECT_TRUE(diagnostic(r,"contract.unavailable"));
    const auto after=MldDocumentWriter::write(doc,target);
    EXPECT_EQ(validation.readiness,MldDocumentValidator::validate(doc,target).readiness);
    EXPECT_EQ(before.bytes,after.bytes);
}
