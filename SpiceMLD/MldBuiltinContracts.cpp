// Reviewed structural definitions, promoted from the local 2026-10-21 catalogue.
// No corpus samples, absolute research paths, or runtime file dependencies.
#include "MldContracts.h"
#include <utility>
namespace spice::mld::detail {
namespace {
MldContractCondition atLeast(std::string field, std::int64_t n) {
    MldContractCondition c; c.kind = MldContractConditionKind::Compare;
    c.left = MldContractValue::field(std::move(field)); c.right = MldContractValue::literal(n);
    c.comparison = MldContractComparison::GreaterEqual; return c;
}
}
std::vector<MldContractProfile> builtInContractProfiles() {
    MldContractProfile p; p.id = "gc-us-existing-research"; p.region = "US";
    p.qualification = "Existing static research; not fresh executable qualification. Other builds are unassessed.";
    p.evidence.push_back({"living", "975F4DE622C309D0A7633635810C2AE50A16177173BB5B8D7C1F476556AA9BAB"});
    p.evidence.push_back({"matrix", "A295D57A6E9F5CFAB96AB999A8C2550A61EC1182ED13038730F4B59BB82CAE99"});
    p.evidence.push_back({"corpus", "814A59511929B73422FC81ED0046BF2F9EE033BF0303449E9DA1614B75255FBC"});
    p.evidence.push_back({"multi-object", "507EA08F7AF5B417770457C973E7BAF8F428B55B0E6E1D6C9D01625B282ED3BE"});
    p.evidence.push_back({"index-parser", "17775FD32CADAAD8B55527FBBEC60B6B927E9174EBFC38E5A9A0A5F2E45184A2"});
    p.evidence.push_back({"entry-writer", "12C55B0E4D4489D66FF7A5C983822BBF020BD59002B55F8B3D0917CC4B61A880"});
    p.evidence.push_back({"thread-creation", "2ACE27B21B128ACFD218BF0CD4FEE679A04B3C6D7572BBE9DC328A031BEA02BF"});
    p.evidence.push_back({"shared-setup", "41B09EEAF3AD056DEC4D3EBD0850E0C3D3B8CBBFAE04AAFAB8CABA40C7D69B24"});
    p.evidence.push_back({"packed", "9D07344A5C771D731B2C72BD99141AC1D9A823D5FFA90FF257C9D62AAEC5FE8D"});
    p.evidence.push_back({"callbacks", "140595CE83DD26BE7BB79541C985B9668DB8349DB5669E1D2A6A221380C09ED9"});
    p.evidence.push_back({"fscranim-record-2", "14A995212BD864A3BEE61996348B5004905978883FADAA4D2075E0585EA0CF98"});
    p.evidence.push_back({"drop-detail", "1EB07C77C423A89189389D6E0E68AA953B70FEB2219A421128A41B0CE49BEDB5"});
    p.evidence.push_back({"lineput", "D4281F2112449FF655C5F92A90CED86163384FBFFA51C075F3CB96F51F2B6512"});
    p.evidence.push_back({"motion-audit", "CFAD64BE4DB25A20E3E623A9463FDC5DAF7E6110454D566322223997899F43DD"});
    p.evidence.push_back({"camera-common", "43CAC7F910A9D093E74DF7613F4629F731D27DD48B001DEFDE898A73D9C5F6FE"});
    p.evidence.push_back({"fldefcontrol", "294002279DBD191D4E46B639899426DBFE97B4045E8B26261C2BF9133945C508"});
    p.evidence.push_back({"texture-relationships", "67479C986C9C112841A2C8ACA961342BCC2D22EC0328ACB54F24CAA2FF9E1EB9"});
    { MldContractLayout l;
      l.id = "index-entry"; l.base = "entry-start";
      l.extent.kind = MldContractExtentKind::Fixed;
      l.extent.bytes = 104;
      l.fields.push_back({ "entry_id", 0, MldContractStorage::U32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "table_id", 4, MldContractStorage::I32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "ground_links", 8, MldContractStorage::Pointer32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "parameter_list_2", 12, MldContractStorage::Pointer32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "parameters", 16, MldContractStorage::Pointer32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "object_slots", 20, MldContractStorage::Pointer32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "ground_slots", 24, MldContractStorage::Pointer32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "motion_slots", 28, MldContractStorage::Pointer32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "entry_texture_list", 32, MldContractStorage::Pointer32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "dispatch_name", 36, MldContractStorage::Bytes, 20, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "uninterpreted_runtime_area", 56, MldContractStorage::Bytes, 12, MldContractBasis::CopyLayoutUnresolved, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "position", 68, MldContractStorage::F32, 3, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "rotation", 80, MldContractStorage::F32, 3, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "scale", 92, MldContractStorage::F32, 3, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.storageComplete = false; l.notes = {"The 12 bytes at 0x38 are retained, not automatically declared padding or assigned endian rules."};
      p.commonLayouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "counted-resource-slots"; l.base = "list-start";
      l.extent.kind = MldContractExtentKind::Affine;
      l.extent.baseBytes = 4;
      l.extent.strideBytes = 4;
      l.extent.count = MldContractValue::field("slot_count");
      l.fields.push_back({ "slot_count", 0, MldContractStorage::U32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      { MldContractRepeat r; r.id = "slots"; r.offset = 4; r.strideBytes = 4;
        r.count = MldContractValue::field("slot_count"); r.countDescription = "slot_count";
        r.fields.push_back({ "pointer", 0, MldContractStorage::Pointer32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
        l.repeats.push_back(std::move(r)); }
      l.storageComplete = true; l.notes = {"Applies to object/motion/ground pointer lists. Zero elements are holes and count toward slot_count."};
      p.commonLayouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "counted-word-list"; l.base = "list-start";
      l.extent.kind = MldContractExtentKind::Affine;
      l.extent.baseBytes = 4;
      l.extent.strideBytes = 4;
      l.extent.count = MldContractValue::field("word_count");
      l.fields.push_back({ "word_count", 0, MldContractStorage::U32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      { MldContractRepeat r; r.id = "words"; r.offset = 4; r.strideBytes = 4;
        r.count = MldContractValue::field("word_count"); r.countDescription = "word_count";
        r.fields.push_back({ "word", 0, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
        l.repeats.push_back(std::move(r)); }
      l.storageComplete = true; l.notes = {"Container storage for groundLinks/ParamList2; handler parameters may reinterpret words as mixed-width records, so they do not inherit these endian elements blindly."};
      p.commonLayouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "common-setup-parameters"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      l.fields.push_back({ "count", 0, MldContractStorage::U32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "word_05", 24, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, atLeast("count", 6), {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "word_06", 28, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, atLeast("count", 7), {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "word_07", 32, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, atLeast("count", 8), {"index-parser", "entry-writer", "shared-setup"} });
      l.storageComplete = false; l.notes = {"Shared binder applicability is conditional on the selected setup route. Destination halfword/byte width does not change serialized word width."};
      p.commonLayouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "entry-texture-list-header"; l.base = "direct-texture-list-start";
      l.extent.kind = MldContractExtentKind::Fixed;
      l.extent.bytes = 8;
      l.fields.push_back({ "records_pointer", 0, MldContractStorage::Pointer32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "slot_count", 4, MldContractStorage::U32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.storageComplete = true; l.notes = {"This header is pointer then count, not count then pointers. Direct MLD name/record pointers are MLD-absolute."};
      p.commonLayouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "entry-texture-list-record"; l.base = "record-start";
      l.extent.kind = MldContractExtentKind::Fixed;
      l.extent.bytes = 12;
      l.fields.push_back({ "name_pointer", 0, MldContractStorage::Pointer32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "word_01", 4, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "word_02", 8, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.storageComplete = true; l.notes = {"Name is a separately bounded ASCII string. Slot order and both native words remain intact."};
      p.commonLayouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "texture-archive-record"; l.base = "archive-record-start";
      l.extent.kind = MldContractExtentKind::Fixed;
      l.extent.bytes = 44;
      l.fields.push_back({ "name", 0, MldContractStorage::Bytes, 32, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "word_08", 32, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "word_09", 36, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.fields.push_back({ "block_bytes", 40, MldContractStorage::U32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"index-parser", "entry-writer", "shared-setup"} });
      l.storageComplete = true; l.notes = {"Archive starts with a U32 record count and the record table; image blocks follow sequentially. Controls, alignment, global IDs and codec contents are separate contracts."};
      p.commonLayouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "shared-packed-record-header"; l.base = "record-start";
      l.extent.kind = MldContractExtentKind::Fixed;
      l.extent.bytes = 4;
      l.fields.push_back({ "payload_word_count", 0, MldContractStorage::I16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed"} });
      l.fields.push_back({ "record_type", 2, MldContractStorage::I16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed"} });
      l.storageComplete = true; l.notes = {"Physical GC order: length at offset 0, type at offset 2. Payload starts at 4 and next record is at 4 + 4*payload_word_count; negative/termination behavior is not inferred here."};
      p.commonLayouts.push_back(std::move(l)); }
    { MldContractRule r; r.id = "parameter-indexing"; r.kind = MldContractRuleKind::Extent;
      r.basis = MldContractBasis::FormatStructure; r.description = "Parameter i is at byte offset 4+4*i from the count word; raw runtime FxnParams[i+1]. The serialized count excludes the count word.";
      r.evidence = {"shared-setup", "thread-creation", "multi-object"};
      r.check = MldContractCheck::Description;
      p.commonRules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "ground-list-presence"; r.kind = MldContractRuleKind::Presence;
      r.basis = MldContractBasis::CodeRequired; r.description = "Checked index-thread creation dereferences the list at entry+0x18 before a null check. Retain a present zero-count list when authoring for this path, even with no grounds.";
      r.evidence = {"shared-setup", "thread-creation", "multi-object"};
      r.list = "groundSlots";
      r.check = MldContractCheck::Presence;
      r.condition = MldContractCondition::path("common.index-thread", "Checked index-thread creation dereferences the list at entry+0x18 before a null check. Retain a present zero-count list when authoring for this path, even with no grounds.");
      p.commonRules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "motion-list-presence"; r.kind = MldContractRuleKind::Presence;
      r.basis = MldContractBasis::CodeRequired; r.description = "Checked common binder dereferences the motion list count. A present empty list and an absent pointer are not interchangeable for this path.";
      r.evidence = {"shared-setup", "thread-creation", "multi-object"};
      r.list = "motionSlots";
      r.check = MldContractCheck::Presence;
      r.condition = MldContractCondition::path("common.binder", "Checked common binder dereferences the motion list count. A present empty list and an absent pointer are not interchangeable for this path.");
      p.commonRules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "initial-object"; r.kind = MldContractRuleKind::Binding;
      r.basis = MldContractBasis::CodeSupported; r.description = "The ordinary binder resolves object slot 0 and, when present, motion slot 0. Handler/child logic can replace this selection.";
      r.evidence = {"shared-setup", "thread-creation", "multi-object"};
      r.objectSlot = 0;
      r.primaryMotionSlots = {0};
      r.check = MldContractCheck::Description;
      p.commonRules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "inherited-motions"; r.kind = MldContractRuleKind::Selection;
      r.basis = MldContractBasis::CodeSupported; r.description = "The parent-aware motion lookup retries missing/null local slots through worksheet parents; direct handler motion selectors need not use that fallback.";
      r.evidence = {"shared-setup", "thread-creation", "multi-object"};
      r.check = MldContractCheck::Description;
      p.commonRules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "raw-slots"; r.kind = MldContractRuleKind::Preservation;
      r.basis = MldContractBasis::FormatStructure; r.description = "Raw slot counts include null holes. Nonzero resource counts and corpus maxima are not required lengths.";
      r.evidence = {"shared-setup", "thread-creation", "multi-object"};
      r.check = MldContractCheck::Description;
      p.commonRules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "dispatch-spelling"; r.kind = MldContractRuleKind::Dispatch;
      r.basis = MldContractBasis::CodeSupported; r.description = "Named lookup is exact and case-sensitive; the comm-prefix special route is distinct from lookup.";
      r.evidence = {"shared-setup", "thread-creation", "multi-object"};
      r.check = MldContractCheck::Description;
      p.commonRules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "no-semantics-from-narrowing"; r.kind = MldContractRuleKind::Preservation;
      r.basis = MldContractBasis::CodeSupported; r.description = "A 32-bit parameter narrowed into a runtime U8/I16 destination remains 32-bit storage unless a physical subword source read is established.";
      r.evidence = {"shared-setup", "thread-creation", "multi-object"};
      r.check = MldContractCheck::Description;
      p.commonRules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "texture-namespaces"; r.kind = MldContractRuleKind::Namespace;
      r.basis = MldContractBasis::FormatStructure; r.description = "Entry texture slots, embedded model/material slots, archive ordinals and runtime global IDs are independent namespaces. Never infer interchangeability or sort/densify lists.";
      r.evidence = {"texture-relationships", "entry-writer"};
      r.check = MldContractCheck::Description;
      p.commonRules.push_back(std::move(r)); }
    { MldEntryContract c; c.name = "advertise_exit"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800eb460";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "append"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8008f760";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "common"; c.route = MldContractRoute::CommSpecial;
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractRule r; r.id = "comm-resolver"; r.kind = MldContractRuleKind::Dispatch;
      r.basis = MldContractBasis::CodeSupported; r.description = "The checked resolver bypasses normal named-table dispatch for the first four bytes comm.";
      r.evidence = {"living"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically.", "No named-handler-owned payload grammar is inferred from observed common-route values; separate consumers may still exist."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "commonC"; c.route = MldContractRoute::CommSpecial;
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractRule r; r.id = "comm-resolver"; r.kind = MldContractRuleKind::Dispatch;
      r.basis = MldContractBasis::CodeSupported; r.description = "The checked resolver bypasses normal named-table dispatch for the first four bytes comm.";
      r.evidence = {"living"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically.", "No named-handler-owned payload grammar is inferred from observed common-route values; separate consumers may still exist."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "commonilink"; c.route = MldContractRoute::CommSpecial;
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractRule r; r.id = "comm-resolver"; r.kind = MldContractRuleKind::Dispatch;
      r.basis = MldContractBasis::CodeSupported; r.description = "The checked resolver bypasses normal named-table dispatch for the first four bytes comm.";
      r.evidence = {"living"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically.", "No named-handler-owned payload grammar is inferred from observed common-route values; separate consumers may still exist."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "deformv"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8009b9b0";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "record-type-2"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Fixed;
      l.extent.bytes = 64;
      l.fields.push_back({ "copied_descriptor", 0, MldContractStorage::Bytes, 64, MldContractBasis::CopyLayoutUnresolved, MldContractCondition{}, {"packed", "callbacks"} });
      l.storageComplete = false; l.notes = {"Sixteen words are copied to a descriptor. This establishes a 64-byte span, not every internal endian element."};
      c.layouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "record-type-3"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Fixed;
      l.extent.bytes = 64;
      l.fields.push_back({ "copied_descriptor", 0, MldContractStorage::Bytes, 64, MldContractBasis::CopyLayoutUnresolved, MldContractCondition{}, {"packed", "callbacks"} });
      l.storageComplete = false; l.notes = {"Same copied extent as type 2; runtime descriptor mode differs."};
      c.layouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "record-type-4"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Fixed;
      l.extent.bytes = 4;
      l.fields.push_back({ "halfword_00", 0, MldContractStorage::I16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks"} });
      l.fields.push_back({ "halfword_01", 2, MldContractStorage::I16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks"} });
      l.storageComplete = true; l.notes = {};
      c.layouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "record-type-5"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Affine;
      l.extent.baseBytes = 8;
      l.extent.strideBytes = 8;
      l.extent.count = MldContractValue::field("halfword_01");
      l.fields.push_back({ "halfword_00", 0, MldContractStorage::Raw16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks"} });
      l.fields.push_back({ "halfword_01", 2, MldContractStorage::Raw16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks"} });
      l.fields.push_back({ "word_01", 4, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks"} });
      { MldContractRepeat r; r.id = "pairs"; r.offset = 8; r.strideBytes = 8;
        r.count = MldContractValue::field("halfword_01"); r.countDescription = "halfword_01";
        r.fields.push_back({ "word_00", 0, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks"} });
        r.fields.push_back({ "word_01", 4, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks"} });
        l.repeats.push_back(std::move(r)); }
      l.storageComplete = true; l.notes = {"Callback requires payloadWords = 2*halfword_01 + 2; pair words are duration/value storage. Signed/count constraints beyond the checked equation remain explicit research work."};
      c.layouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "record-type-6"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Affine;
      l.extent.baseBytes = 8;
      l.extent.strideBytes = 8;
      l.extent.count = MldContractValue::field("halfword_01");
      l.fields.push_back({ "halfword_00", 0, MldContractStorage::Raw16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks"} });
      l.fields.push_back({ "halfword_01", 2, MldContractStorage::Raw16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks"} });
      l.fields.push_back({ "word_01", 4, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks"} });
      { MldContractRepeat r; r.id = "pairs"; r.offset = 8; r.strideBytes = 8;
        r.count = MldContractValue::field("halfword_01"); r.countDescription = "halfword_01";
        r.fields.push_back({ "word_00", 0, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks"} });
        r.fields.push_back({ "word_01", 4, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks"} });
        l.repeats.push_back(std::move(r)); }
      l.storageComplete = true; l.notes = {"Callback requires payloadWords = 2*halfword_01 + 2; pair words are duration/value storage. Signed/count constraints beyond the checked equation remain explicit research work."};
      c.layouts.push_back(std::move(l)); }
    { MldContractRule r; r.id = "record-stream"; r.kind = MldContractRuleKind::Extent;
      r.basis = MldContractBasis::CodeSupported; r.description = "Shared signed-halfword length/type record stream begins at parameter[8], byte 0x24 from count word.";
      r.evidence = {"packed", "callbacks"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically."};
      c.stream = MldContractStreamKind::SharedGc;
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "doorwall"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010b238";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "drop"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800cc770";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "record-type-2"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Fixed;
      l.extent.bytes = 32;
      l.fields.push_back({ "float_words", 0, MldContractStorage::F32, 5, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "drop-detail"} });
      l.fields.push_back({ "halfwords", 20, MldContractStorage::Raw16, 6, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "drop-detail"} });
      l.storageComplete = true; l.notes = {"Neutral lanes preserve physical width; signedness/visual meanings are not invented."};
      c.layouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "record-type-3"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Fixed;
      l.extent.bytes = 12;
      l.fields.push_back({ "float_words", 0, MldContractStorage::F32, 2, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "drop-detail"} });
      l.fields.push_back({ "halfwords", 8, MldContractStorage::Raw16, 2, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "drop-detail"} });
      l.storageComplete = true; l.notes = {"Neutral lanes preserve physical width; signedness/visual meanings are not invented."};
      c.layouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "record-type-4"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Fixed;
      l.extent.bytes = 32;
      l.fields.push_back({ "float_words", 0, MldContractStorage::F32, 2, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "drop-detail"} });
      l.fields.push_back({ "word_lanes", 8, MldContractStorage::Raw32, 4, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "drop-detail"} });
      l.fields.push_back({ "halfwords", 24, MldContractStorage::Raw16, 4, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "drop-detail"} });
      l.storageComplete = true; l.notes = {"Neutral lanes preserve physical width; signedness/visual meanings are not invented."};
      c.layouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "record-type-5"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Fixed;
      l.extent.bytes = 20;
      l.fields.push_back({ "float_words", 0, MldContractStorage::F32, 2, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "drop-detail"} });
      l.fields.push_back({ "word_lanes", 8, MldContractStorage::Raw32, 2, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "drop-detail"} });
      l.fields.push_back({ "halfwords", 16, MldContractStorage::Raw16, 2, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "drop-detail"} });
      l.storageComplete = true; l.notes = {"Neutral lanes preserve physical width; signedness/visual meanings are not invented."};
      c.layouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "record-type-6"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Affine;
      l.extent.baseBytes = 4;
      l.extent.strideBytes = 8;
      l.extent.count = MldContractValue::field("halfword_00");
      l.fields.push_back({ "halfword_00", 0, MldContractStorage::Raw16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "drop-detail"} });
      l.fields.push_back({ "halfword_01", 2, MldContractStorage::Raw16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "drop-detail"} });
      { MldContractRepeat r; r.id = "pairs"; r.offset = 4; r.strideBytes = 8;
        r.count = MldContractValue::field("halfword_00"); r.countDescription = "halfword_00";
        r.fields.push_back({ "halfwords", 0, MldContractStorage::Raw16, 4, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "drop-detail"} });
        l.repeats.push_back(std::move(r)); }
      l.storageComplete = true; l.notes = {"Callback requires payloadWords = 2*pairCount + 1."};
      c.layouts.push_back(std::move(l)); }
    { MldContractRule r; r.id = "record-stream"; r.kind = MldContractRuleKind::Extent;
      r.basis = MldContractBasis::CodeSupported; r.description = "Shared length/type stream begins at parameter[8]. Record types 2 through 6 are code-supported; per-mode presence/order is not inferred from type recognition.";
      r.evidence = {"packed", "drop-detail"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically."};
      c.stream = MldContractStreamKind::SharedGc;
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_camera"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800ae000";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "parameter-read-fields"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      l.fields.push_back({ "word_08", 36, MldContractStorage::F32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_camera.parameter-read-fields.word_08", "Checked normal camera path; parameterCount >= 10."), {"living", "camera-common"} });
      l.fields.push_back({ "word_09", 40, MldContractStorage::I32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_camera.parameter-read-fields.word_09", "Checked normal camera path; parameterCount >= 10."), {"living", "camera-common"} });
      l.storageComplete = false; l.notes = {};
      c.layouts.push_back(std::move(l)); }
    { MldContractRule r; r.id = "normal-count"; r.kind = MldContractRuleKind::Minimum;
      r.basis = MldContractBasis::CodeGuarded; r.description = "Normal checked path requires at least 10 serialized parameter words.";
      r.evidence = {"living", "camera-common"};
      r.list = "parameters";
      r.minimumSlots = 10;
      r.check = MldContractCheck::MinimumCount;
      r.condition = MldContractCondition::path("eff_camera.normal", "Normal checked path requires at least 10 serialized parameter words.");
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "motion-timing-pair"; r.kind = MldContractRuleKind::Selection;
      r.basis = MldContractBasis::CodeGuarded; r.description = "Raw NMDMList[1] and [2] are document slots 0 and 1; the checked normal camera path reads their timing data.";
      r.evidence = {"living", "camera-common"};
      r.list = "motionSlots";
      r.primaryMotionSlots = {0, 1};
      r.check = MldContractCheck::Binding;
      r.condition = MldContractCondition::path("eff_camera.normal", "Raw NMDMList[1] and [2] are document slots 0 and 1; the checked normal camera path reads their timing data.");
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically.", "No object-to-motion animation pairing is implied by these camera timing reads."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "Eff_FadeWipe"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8011b448";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_Grum"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800b7900";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "Eff_LightLocus"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8011c858";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_man"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800a3c68";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_motLight"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c0acc";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "parameter-read-fields"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      l.fields.push_back({ "word_16", 68, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_motLight.parameter-read-fields.word_16", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_17", 72, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_motLight.parameter-read-fields.word_17", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_18", 76, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_motLight.parameter-read-fields.word_18", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_20", 84, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_motLight.parameter-read-fields.word_20", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_21", 88, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_motLight.parameter-read-fields.word_21", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_22", 92, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_motLight.parameter-read-fields.word_22", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_23", 96, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_motLight.parameter-read-fields.word_23", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_24", 100, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_motLight.parameter-read-fields.word_24", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_26", 108, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_motLight.parameter-read-fields.word_26", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.storageComplete = false; l.notes = {};
      c.layouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "keyframe-row-shape"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      { MldContractRepeat r; r.id = "rows"; r.offset = 112; r.strideBytes = 36;
        r.count = MldContractValue{}; r.countDescription = "effective signed/count-flag interpretation of parameter[26], capped at 8; exact normalization unresolved";
        r.fields.push_back({ "vector_words", 0, MldContractStorage::F32, 3, MldContractBasis::CodeSupported, MldContractCondition::path("eff_motLight.keyframe-row-shape.rows.vector_words", "Consumed in mode 1, mode 5 and indexed-light modes."), {"living"} });
        r.fields.push_back({ "extra_words", 12, MldContractStorage::F32, 2, MldContractBasis::CodeSupported, MldContractCondition::path("eff_motLight.keyframe-row-shape.rows.extra_words", "Consumed in mode 5 and indexed-light modes."), {"living"} });
        r.fields.push_back({ "channel_words", 20, MldContractStorage::Raw32, 3, MldContractBasis::CodeSupported, MldContractCondition{}, {"living"} });
        r.fields.push_back({ "duration_word", 32, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"living"} });
        l.repeats.push_back(std::move(r)); }
      l.storageComplete = false; l.notes = {"Rows start at parameter[27]. The observed 99-word array capacity is eight rows, not a new size cap or unconditional required length."};
      c.layouts.push_back(std::move(l)); }
    { MldContractRule r; r.id = "normal-count"; r.kind = MldContractRuleKind::Minimum;
      r.basis = MldContractBasis::CodeGuarded; r.description = "The checked normal path requires parameterCount >= 0x1b.";
      r.evidence = {"living"};
      r.list = "parameters";
      r.minimumSlots = 27;
      r.check = MldContractCheck::MinimumCount;
      r.condition = MldContractCondition::path("eff_motLight.normal", "The checked normal path requires parameterCount >= 0x1b.");
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically.", "The signed/count-flag normalization and branch-specific accepted storage extent need promotion before executable validation."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_polyBoard"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800b88f8";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_polyBoard2"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800b63a4";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_putmodel2"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800abfd4";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_putmodel3"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800bd9e4";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_putmodelEx"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800bbeac";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_ropeact"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80123a44";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "Eff_ScreenFX1"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8011cc74";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "Eff_ShamLensFx"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8011dd9c";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_smoke"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800ada60";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_smoke2"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800acbc8";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_smoke3"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800bf9a0";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_smoke3clip"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800b96d8";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_sparcAnim"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800ab280";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_sparcLine"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800ab934";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_Sprite2D"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800a9d24";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "parameter-read-fields"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      l.fields.push_back({ "word_15", 64, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_15", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_16", 68, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_16", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_18", 76, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_18", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_19", 80, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_19", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_20", 84, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_20", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_21", 88, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_21", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_22", 92, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_22", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_23", 96, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_23", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_24", 100, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_24", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_25", 104, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_25", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_26", 108, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_26", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_27", 112, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_27", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_28", 116, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_28", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_29", 120, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_29", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_30", 124, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_30", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_31", 128, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_31", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_32", 132, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_32", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_33", 136, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_33", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_34", 140, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_34", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_35", 144, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_35", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_36", 148, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_36", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_37", 152, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_37", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_38", 156, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_38", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_39", 160, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_39", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_40", 164, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_40", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_41", 168, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_41", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_42", 172, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_42", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_43", 176, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_43", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_44", 180, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_44", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_45", 184, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_45", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_46", 188, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_46", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_47", 192, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_47", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_48", 196, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_48", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_49", 200, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_49", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_50", 204, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_50", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_51", 208, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_51", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_52", 212, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_52", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_53", 216, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_53", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_54", 220, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_54", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_55", 224, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_55", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_56", 228, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_56", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_57", 232, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_57", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_58", 236, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_58", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_59", 240, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_59", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_60", 244, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_60", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_61", 248, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_61", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_62", 252, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_62", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_63", 256, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_63", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_64", 260, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("eff_Sprite2D.parameter-read-fields.word_64", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.storageComplete = false; l.notes = {};
      c.layouts.push_back(std::move(l)); }
    { MldContractRule r; r.id = "normal-count"; r.kind = MldContractRuleKind::Minimum;
      r.basis = MldContractBasis::CodeGuarded; r.description = "The checked normal path requires at least 0x42 parameter words; observed 193-word profiles do not make all 193 words universally mandatory.";
      r.evidence = {"living"};
      r.list = "parameters";
      r.minimumSlots = 66;
      r.check = MldContractCheck::MinimumCount;
      r.condition = MldContractCondition::path("eff_Sprite2D.normal", "The checked normal path requires at least 0x42 parameter words; observed 193-word profiles do not make all 193 words universally mandatory.");
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "resource-selector"; r.kind = MldContractRuleKind::Selection;
      r.basis = MldContractBasis::CodeSupported; r.description = "Resource selection can use TKString/object context or an existing worksheet object; its namespace must not be inferred as an archive ordinal.";
      r.evidence = {"living"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically.", "Remaining tail records, source/runtime resource substitutions and all color/vertex word meanings remain partial. Colors narrowed into runtime bytes remain serialized words."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_SS_Cntrl2"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800b2588";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "effSilverShild"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800b5064";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "esahaiti"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800eaaac";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eventhook"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c6474";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldAster"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c6b04";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldAsterWall"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800dc828";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldCloud2"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800998f4";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldColorsky"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8009a700";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldColorsky2"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80099f28";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldEfcontrol"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8009c518";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractRule r; r.id = "logical-bytes"; r.kind = MldContractRuleKind::Selection;
      r.basis = MldContractBasis::CodeSupported; r.description = "After the count word, each U32 supplies logical byte lanes low-byte-first. Logical byte k uses word floor(k/4), shift 8*(k mod 4).";
      r.evidence = {"living", "fldefcontrol"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "table-address"; r.kind = MldContractRuleKind::Selection;
      r.basis = MldContractBasis::CodeSupported; r.description = "Logical byte = scenario*0x3f0 + heightBand*0x150 + zGrid*0x38 + xGrid*8 + lane - 1. Grid coordinates are not clamped by the checked calculation.";
      r.evidence = {"living", "fldefcontrol"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "ordinary-pages"; r.kind = MldContractRuleKind::Extent;
      r.basis = MldContractBasis::CorpusObserved; r.description = "Ordinary authored storage contains 504 U32 values: 2016 logical bytes, pages 0 and 1 of 1008 bytes each. Code accepts scenario 2 but ordinary third-page storage/reachability is not established.";
      r.evidence = {"living", "fldefcontrol"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically.", "Do not reinterpret the physical big-endian bytes as an unchanged byte stream. Target byte-lane conventions need independent qualification."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldFish1"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c9e40";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldFish2"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c926c";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "parameter-read-fields"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      l.fields.push_back({ "word_00", 4, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldFish2.parameter-read-fields.word_00", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_01", 8, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldFish2.parameter-read-fields.word_01", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_02", 12, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldFish2.parameter-read-fields.word_02", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_03", 16, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldFish2.parameter-read-fields.word_03", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_04", 20, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldFish2.parameter-read-fields.word_04", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_05", 24, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldFish2.parameter-read-fields.word_05", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_06", 28, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldFish2.parameter-read-fields.word_06", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_07", 32, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldFish2.parameter-read-fields.word_07", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_08", 36, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldFish2.parameter-read-fields.word_08", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_09", 40, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldFish2.parameter-read-fields.word_09", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_10", 44, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldFish2.parameter-read-fields.word_10", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_11", 48, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldFish2.parameter-read-fields.word_11", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_12", 52, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldFish2.parameter-read-fields.word_12", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.storageComplete = false; l.notes = {};
      c.layouts.push_back(std::move(l)); }
    { MldContractRule r; r.id = "first-object"; r.kind = MldContractRuleKind::Binding;
      r.basis = MldContractBasis::CodeGuarded; r.description = "Checked object/motion relationship; slot numbers exclude the count word.";
      r.evidence = {"living", "multi-object"};
      r.objectSlot = 0;
      r.primaryMotionSlots = {0};
      r.secondaryMotionSlots = {1};
      r.check = MldContractCheck::Binding;
      r.condition = MldContractCondition::path("fldFish2.first-object", "Normal fish record path.");
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "optional-second-object"; r.kind = MldContractRuleKind::Binding;
      r.basis = MldContractBasis::CodeGuarded; r.description = "Checked object/motion relationship; slot numbers exclude the count word.";
      r.evidence = {"living", "multi-object"};
      r.objectSlot = 1;
      r.primaryMotionSlots = {2};
      r.secondaryMotionSlots = {3};
      r.check = MldContractCheck::Binding;
      r.condition = MldContractCondition::path("fldFish2.optional-second-object", "Optional special record path.");
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically.", "Word field guards and any family-reserved words are not a completeness claim; consult the retained parameter notes."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldFlycloud"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800d4984";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldFogch"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800d5348";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldGansyo"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800dbb4c";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldGeneral"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800d934c";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "parameter-read-fields"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      l.fields.push_back({ "word_03", 16, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneral.parameter-read-fields.word_03", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_04", 20, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneral.parameter-read-fields.word_04", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_08", 36, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneral.parameter-read-fields.word_08", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_09", 40, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneral.parameter-read-fields.word_09", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_10", 44, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneral.parameter-read-fields.word_10", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_11", 48, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneral.parameter-read-fields.word_11", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_12", 52, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneral.parameter-read-fields.word_12", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_13", 56, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneral.parameter-read-fields.word_13", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_14", 60, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneral.parameter-read-fields.word_14", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.storageComplete = false; l.notes = {};
      c.layouts.push_back(std::move(l)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically.", "Observed 15/17-word profiles are not promoted to universal required lengths; word values narrowed into runtime shorts retain 32-bit serialized storage."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldGeneralAlpha"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800d8e1c";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "parameter-read-fields"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      l.fields.push_back({ "word_03", 16, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneralAlpha.parameter-read-fields.word_03", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_04", 20, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneralAlpha.parameter-read-fields.word_04", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_08", 36, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneralAlpha.parameter-read-fields.word_08", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_09", 40, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneralAlpha.parameter-read-fields.word_09", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_10", 44, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneralAlpha.parameter-read-fields.word_10", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_11", 48, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneralAlpha.parameter-read-fields.word_11", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_12", 52, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneralAlpha.parameter-read-fields.word_12", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_13", 56, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneralAlpha.parameter-read-fields.word_13", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_14", 60, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneralAlpha.parameter-read-fields.word_14", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_15", 64, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneralAlpha.parameter-read-fields.word_15", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_16", 68, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("fldGeneralAlpha.parameter-read-fields.word_16", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.storageComplete = false; l.notes = {};
      c.layouts.push_back(std::move(l)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically.", "Observed 15/17-word profiles are not promoted to universal required lengths; word values narrowed into runtime shorts retain 32-bit serialized storage."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldGeneralAR"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800d8924";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldGoscript"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c7744";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldHakken"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800dd5b4";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldHakken2"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800dcf18";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldIsland"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c79c4";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldLightch"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800f0a18";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldManshipA"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800fd63c";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldManshipD"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800fa9ec";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldManshipE"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800f9d58";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldManshipF"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800f8a50";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldMoon2"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010a834";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldMultiple"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010d8c0";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldName"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800d9ba0";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldRain"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8011a2d4";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldSfilter"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80169608";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldShip"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800d1e58";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractRule r; r.id = "part-style"; r.kind = MldContractRuleKind::Selection;
      r.basis = MldContractBasis::CodeSupported; r.description = "For raw object slot i, read parameter[8+i] when available, otherwise use style 6.";
      r.evidence = {"living", "multi-object"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "part-motion-cursor"; r.kind = MldContractRuleKind::Selection;
      r.basis = MldContractBasis::CodeGuarded; r.description = "A style-0 part consumes the next two pointers from a separate sequential motion cursor. Other checked styles do not advance that cursor. A checked authored entry has a null secondary motion.";
      r.evidence = {"living", "multi-object"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "part-count"; r.kind = MldContractRuleKind::Extent;
      r.basis = MldContractBasis::CodeSupported; r.description = "Construct one 0x2c-byte runtime part record per raw object slot. This runtime allocation is not serialized parameter payload.";
      r.evidence = {"living", "multi-object"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically.", "Dynamic style-array field coverage is not flattened into fixed fields; extra authored motions may have external or currently unresolved uses."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldSilverShild"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800d9e00";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldSky"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c7230";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldStorm1"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800dcb78";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldTouch"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8019c424";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldWave"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8019ccb8";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fscranim"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800d6390";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "record-type-2"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Affine;
      l.extent.baseBytes = 4;
      l.extent.strideBytes = 8;
      l.extent.count = MldContractValue::field("halfword_01");
      l.fields.push_back({ "halfword_00", 0, MldContractStorage::Raw16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks", "fscranim-record-2"} });
      l.fields.push_back({ "halfword_01", 2, MldContractStorage::I16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks", "fscranim-record-2"} });
      { MldContractRepeat r; r.id = "entries"; r.offset = 4; r.strideBytes = 8;
        r.count = MldContractValue::field("halfword_01"); r.countDescription = "halfword_01";
        r.fields.push_back({ "halfword_00", 0, MldContractStorage::I16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks", "fscranim-record-2"} });
        r.fields.push_back({ "halfword_01", 2, MldContractStorage::I16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks", "fscranim-record-2"} });
        r.fields.push_back({ "word_01", 4, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks", "fscranim-record-2"} });
        l.repeats.push_back(std::move(r)); }
      l.storageComplete = true; l.notes = {"Assembly proves two I16 reads at first entry offsets 0/2. A nonnegative second halfword indexes the loaded resource record array, not the MLD archive directly.", "First-entry reads occur during initialization; callback length equality alone is not proof that zero entries are safe."};
      c.layouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "record-type-3"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Affine;
      l.extent.baseBytes = 4;
      l.extent.strideBytes = 4;
      l.extent.count = MldContractValue::field("byte_03");
      l.fields.push_back({ "unresolved_00_01", 0, MldContractStorage::Bytes, 2, MldContractBasis::CopyLayoutUnresolved, MldContractCondition{}, {"packed", "callbacks", "fscranim-record-2"} });
      l.fields.push_back({ "byte_02", 2, MldContractStorage::U8, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks", "fscranim-record-2"} });
      l.fields.push_back({ "byte_03", 3, MldContractStorage::U8, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks", "fscranim-record-2"} });
      { MldContractRepeat r; r.id = "entries"; r.offset = 4; r.strideBytes = 4;
        r.count = MldContractValue::field("byte_03"); r.countDescription = "byte_03";
        r.fields.push_back({ "halfword_00", 0, MldContractStorage::Raw16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks", "fscranim-record-2"} });
        r.fields.push_back({ "halfword_01", 2, MldContractStorage::I16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks", "fscranim-record-2"} });
        l.repeats.push_back(std::move(r)); }
      l.storageComplete = false; l.notes = {"The callback count equation simplifies to payloadWords = byte_03 + 1. The first entry is read during initialization.", "Header byte meanings and all end-flag handling are not promoted from prose alone."};
      c.layouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "record-type-4"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Affine;
      l.extent.baseBytes = 8;
      l.extent.strideBytes = 8;
      l.extent.count = MldContractValue::field("halfword_03");
      l.fields.push_back({ "unresolved_00", 0, MldContractStorage::Bytes, 1, MldContractBasis::CopyLayoutUnresolved, MldContractCondition{}, {"packed", "callbacks", "fscranim-record-2"} });
      l.fields.push_back({ "bytes_01_03", 1, MldContractStorage::U8, 3, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks", "fscranim-record-2"} });
      l.fields.push_back({ "halfword_02", 4, MldContractStorage::Raw16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks", "fscranim-record-2"} });
      l.fields.push_back({ "halfword_03", 6, MldContractStorage::I16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks", "fscranim-record-2"} });
      { MldContractRepeat r; r.id = "entries"; r.offset = 8; r.strideBytes = 8;
        r.count = MldContractValue::field("halfword_03"); r.countDescription = "halfword_03";
        r.fields.push_back({ "unresolved_00", 0, MldContractStorage::Bytes, 1, MldContractBasis::CopyLayoutUnresolved, MldContractCondition{}, {"packed", "callbacks", "fscranim-record-2"} });
        r.fields.push_back({ "bytes_01_03", 1, MldContractStorage::U8, 3, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks", "fscranim-record-2"} });
        r.fields.push_back({ "word_01", 4, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"packed", "callbacks", "fscranim-record-2"} });
        l.repeats.push_back(std::move(r)); }
      l.storageComplete = false; l.notes = {"Callback equation simplifies to payloadWords = 2*halfword_03 + 2. First-entry reads require corresponding storage.", "The callback at 800d6138 reads a full U32 at payload+0x0c and then narrows it to a runtime short. The earlier prose halfword-6 description is not used as a serialized U16 rule."};
      c.layouts.push_back(std::move(l)); }
    { MldContractRule r; r.id = "record-stream"; r.kind = MldContractRuleKind::Extent;
      r.basis = MldContractBasis::CodeSupported; r.description = "Shared stream begins at parameter[8]; types 2/3/4 select separate sequences. Nullability and cross-record dependencies remain partial.";
      r.evidence = {"packed", "callbacks", "fscranim-record-2"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically."};
      c.stream = MldContractStreamKind::SharedGc;
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fstone"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800d7190";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "goscript"; c.route = MldContractRoute::Fallback;
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractRule r; r.id = "fallback-not-alias"; r.kind = MldContractRuleKind::Dispatch;
      r.basis = MldContractBasis::CodeSupported; r.description = "Exact name is absent from the named table. Checked low-TBLID fallback is normally FUN_8010092c; it is not a rename to fldGoscript.";
      r.evidence = {"living", "shared-setup"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically.", "No handler-owned payload fields are promoted. Shared setup may consume serialized words 5/6/7; longer tails remain preserved and unresolved."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "ground"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800d99b4";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "parameter-read-fields"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      l.fields.push_back({ "word_00", 4, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("ground.parameter-read-fields.word_00", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "shared-setup"} });
      l.fields.push_back({ "word_01", 8, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("ground.parameter-read-fields.word_01", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "shared-setup"} });
      l.storageComplete = false; l.notes = {};
      c.layouts.push_back(std::move(l)); }
    { MldContractRule r; r.id = "linked-entry-guard"; r.kind = MldContractRuleKind::Selection;
      r.basis = MldContractBasis::CodeGuarded; r.description = "word_00 > 0 enables the checked linked-entry path; word_01 is the signed linked target value, with a negative value clearing the link.";
      r.evidence = {"living", "shared-setup"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically.", "ParamList2 semantic ownership remains disputed in old summaries; no additional consumer is promoted here."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "haikei_kumo-oku."; c.route = MldContractRoute::UnresolvedExactName;
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "haikei_kumo-temajn.e"; c.route = MldContractRoute::UnresolvedExactName;
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "haikei_tuki-ao.n"; c.route = MldContractRoute::UnresolvedExactName;
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "haikei1_tuki-aka"; c.route = MldContractRoute::UnresolvedExactName;
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "hakkenTexture"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800de00c";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractRule r; r.id = "texture-only"; r.kind = MldContractRuleKind::Selection;
      r.basis = MldContractBasis::CodeSupported; r.description = "The checked path uses texture resources rather than object/motion resources.";
      r.evidence = {"living"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "one-zero-word"; r.kind = MldContractRuleKind::Preservation;
      r.basis = MldContractBasis::CorpusObserved; r.description = "Observed one-word zero parameter blocks are preserved; absence of direct reads is not proof that every route accepts an absent parameter list.";
      r.evidence = {"living"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "hasi"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80103c10";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "hasigo1"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010e240";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "hasigo2"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010e214";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "hasigo3"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010e1e8";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "hikaritubu"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80108c9c";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "hload"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800df5c0";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "house"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800e0c58";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "housein1"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800e0aa8";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "housein2"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800e060c";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "kagi"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80103ff8";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "kisiue"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010f4f4";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "kmap"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800e23b0";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "kyoriB"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800db9e4";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "linePut"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800f1ad8";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "record-type-1"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::BoundedRecord;
      l.storageComplete = false; l.notes = {"Accepted no-op/success record. Retain any body; zero body length is not asserted here."};
      c.layouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "record-type-2"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Affine;
      l.extent.baseBytes = 4;
      l.extent.strideBytes = 8;
      l.extent.count = MldContractValue::field("halfword_00");
      l.fields.push_back({ "halfword_00", 0, MldContractStorage::Raw16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
      l.fields.push_back({ "halfword_01", 2, MldContractStorage::Raw16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
      { MldContractRepeat r; r.id = "points"; r.offset = 4; r.strideBytes = 8;
        r.count = MldContractValue::field("halfword_00"); r.countDescription = "halfword_00";
        r.fields.push_back({ "float_00", 0, MldContractStorage::F32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
        r.fields.push_back({ "float_01", 4, MldContractStorage::F32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
        l.repeats.push_back(std::move(r)); }
      l.storageComplete = true; l.notes = {"Point count must match the current type-5 point buffer for checked transitions."};
      c.layouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "record-type-3"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Affine;
      l.extent.baseBytes = 4;
      l.extent.strideBytes = 8;
      l.extent.count = MldContractValue::field("halfword_00");
      l.fields.push_back({ "halfword_00", 0, MldContractStorage::Raw16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
      l.fields.push_back({ "halfword_01", 2, MldContractStorage::Raw16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
      { MldContractRepeat r; r.id = "points"; r.offset = 4; r.strideBytes = 8;
        r.count = MldContractValue::field("halfword_00"); r.countDescription = "halfword_00";
        r.fields.push_back({ "float_00", 0, MldContractStorage::F32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
        r.fields.push_back({ "float_01", 4, MldContractStorage::F32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
        l.repeats.push_back(std::move(r)); }
      l.storageComplete = true; l.notes = {"Point count must match the current type-5 point buffer for checked transitions."};
      c.layouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "record-type-4"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Affine;
      l.extent.baseBytes = 4;
      l.extent.strideBytes = 20;
      l.extent.count = MldContractValue::field("halfword_00");
      l.fields.push_back({ "halfword_00", 0, MldContractStorage::Raw16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
      l.fields.push_back({ "halfword_01", 2, MldContractStorage::Raw16, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
      { MldContractRepeat r; r.id = "points"; r.offset = 4; r.strideBytes = 20;
        r.count = MldContractValue::field("halfword_00"); r.countDescription = "halfword_00";
        r.fields.push_back({ "xyz", 0, MldContractStorage::F32, 3, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
        r.fields.push_back({ "word_03", 12, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
        r.fields.push_back({ "word_04", 16, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
        l.repeats.push_back(std::move(r)); }
      l.storageComplete = true; l.notes = {"Second halfword controls runtime descriptor-slot allocation; do not replace it with the authored point count."};
      c.layouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "record-type-5"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Affine;
      l.extent.baseBytes = 4;
      l.extent.strideBytes = 8;
      l.extent.count = MldContractValue::field("word_00");
      l.fields.push_back({ "word_00", 0, MldContractStorage::U32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
      { MldContractRepeat r; r.id = "points"; r.offset = 4; r.strideBytes = 8;
        r.count = MldContractValue::field("word_00"); r.countDescription = "word_00";
        r.fields.push_back({ "float_00", 0, MldContractStorage::F32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
        r.fields.push_back({ "float_01", 4, MldContractStorage::F32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
        l.repeats.push_back(std::move(r)); }
      l.storageComplete = true; l.notes = {"Type 6 has the same shape as type 5 but stops parsing after application; it is code-supported and absent from the inspected corpus."};
      c.layouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "record-type-6"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Affine;
      l.extent.baseBytes = 4;
      l.extent.strideBytes = 8;
      l.extent.count = MldContractValue::field("word_00");
      l.fields.push_back({ "word_00", 0, MldContractStorage::U32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
      { MldContractRepeat r; r.id = "points"; r.offset = 4; r.strideBytes = 8;
        r.count = MldContractValue::field("word_00"); r.countDescription = "word_00";
        r.fields.push_back({ "float_00", 0, MldContractStorage::F32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
        r.fields.push_back({ "float_01", 4, MldContractStorage::F32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
        l.repeats.push_back(std::move(r)); }
      l.storageComplete = true; l.notes = {"Type 6 has the same shape as type 5 but stops parsing after application; it is code-supported and absent from the inspected corpus."};
      c.layouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "record-type-7"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Fixed;
      l.extent.bytes = 4;
      l.fields.push_back({ "word_00", 0, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
      l.storageComplete = true; l.notes = {};
      c.layouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "record-type-8"; l.base = "record-payload-after-four-byte-header";
      l.extent.kind = MldContractExtentKind::Fixed;
      l.extent.bytes = 28;
      l.fields.push_back({ "bytes_00_03", 0, MldContractStorage::U8, 4, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
      l.fields.push_back({ "halfwords", 4, MldContractStorage::Raw16, 2, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
      l.fields.push_back({ "words_02_06", 8, MldContractStorage::Raw32, 5, MldContractBasis::CodeSupported, MldContractCondition{}, {"lineput"} });
      l.storageComplete = true; l.notes = {"The first four bytes have separate accesses; they must not be endian-swapped as a single numeric word."};
      c.layouts.push_back(std::move(l)); }
    { MldContractRule r; r.id = "record-stream"; r.kind = MldContractRuleKind::Extent;
      r.basis = MldContractBasis::CodeSupported; r.description = "Separate parser begins at parameter[8]. GC header high halfword is word length and low halfword is type; target-platform physical ordering is unqualified.";
      r.evidence = {"lineput"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "observed-order"; r.kind = MldContractRuleKind::Extent;
      r.basis = MldContractBasis::CorpusObserved; r.description = "Inspected streams begin with type 4 and include 7/5, optionally 8 and transition records 2/3. This is not a complete accepted-order grammar.";
      r.evidence = {"lineput"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically."};
      c.stream = MldContractStreamKind::LinePutGc;
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "lockfstn"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800d6618";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "man"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800f87a0";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractRule r; r.id = "ordinary-motion-root"; r.kind = MldContractRuleKind::Binding;
      r.basis = MldContractBasis::CodeSupported; r.description = "The checked ordinary motion path retains object slot 0. Extra local objects are not paired with same-index motions.";
      r.evidence = {"living", "multi-object"};
      r.objectSlot = 0;
      r.check = MldContractCheck::Binding;
      r.condition = MldContractCondition::path("man.ordinary-motion-root", "The checked ordinary motion path retains object slot 0. Extra local objects are not paired with same-index motions.");
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "extra-object-roles"; r.kind = MldContractRuleKind::Unresolved;
      r.basis = MldContractBasis::Unresolved; r.description = "Some extra local object roles, external selectors or resource substitutions remain unresolved; retain the slots.";
      r.evidence = {"living", "multi-object"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "modifi"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010a740";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "modifi2"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010a55c";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "modlight"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80108698";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "moonfish"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "801e8ca4";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "parameter-read-fields"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      l.fields.push_back({ "word_08", 36, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("moonfish.parameter-read-fields.word_08", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_09", 40, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("moonfish.parameter-read-fields.word_09", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_11", 48, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("moonfish.parameter-read-fields.word_11", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_13", 56, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("moonfish.parameter-read-fields.word_13", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_14", 60, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("moonfish.parameter-read-fields.word_14", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.storageComplete = false; l.notes = {};
      c.layouts.push_back(std::move(l)); }
    { MldContractRule r; r.id = "child-object-1"; r.primarySelectionContext = "moonfish.child-object-1.motionSlot"; r.kind = MldContractRuleKind::Binding;
      r.basis = MldContractBasis::CodeGuarded; r.description = "Checked object/motion relationship; slot numbers exclude the count word.";
      r.evidence = {"living", "multi-object"};
      r.objectSlot = 1;
      r.primaryMotionSlots = {10, 11, 12, 13};
      r.secondaryMotionSlots = {};
      r.check = MldContractCheck::Binding;
      r.condition = MldContractCondition::path("moonfish.child-object-1", "Selected child and state helper paths.");
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "optional-child-object-2"; r.kind = MldContractRuleKind::Binding;
      r.basis = MldContractBasis::CodeGuarded; r.description = "Checked object/motion relationship; slot numbers exclude the count word.";
      r.evidence = {"living", "multi-object"};
      r.objectSlot = 2;
      r.primaryMotionSlots = {14};
      r.secondaryMotionSlots = {};
      r.check = MldContractCheck::Binding;
      r.condition = MldContractCondition::path("moonfish.optional-child-object-2", "Optional child branch; condition is not reduced to a mandatory global slot count.");
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "effect-object-3"; r.kind = MldContractRuleKind::Binding;
      r.basis = MldContractBasis::CodeGuarded; r.description = "Checked object/motion relationship; slot numbers exclude the count word.";
      r.evidence = {"living", "multi-object"};
      r.objectSlot = 3;
      r.primaryMotionSlots = {};
      r.secondaryMotionSlots = {3};
      r.check = MldContractCheck::Binding;
      r.condition = MldContractCondition::path("moonfish.effect-object-3", "Effect child setup; null secondary storage was observed, but nullability is unqualified.");
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "motloop"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "801081bc";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "parameter-read-fields"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      l.fields.push_back({ "word_08", 36, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("motloop.parameter-read-fields.word_08", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "motion-audit"} });
      l.fields.push_back({ "word_09", 40, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("motloop.parameter-read-fields.word_09", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "motion-audit"} });
      l.fields.push_back({ "word_10", 44, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("motloop.parameter-read-fields.word_10", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "motion-audit"} });
      l.storageComplete = false; l.notes = {};
      c.layouts.push_back(std::move(l)); }
    { MldContractLayout l;
      l.id = "sequence-records"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      { MldContractRepeat r; r.id = "sequence"; r.offset = 48; r.strideBytes = 16;
        r.count = MldContractValue::context("parameter.10"); r.countDescription = "parameter[10]";
        r.fields.push_back({ "word_00", 0, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"living", "motion-audit"} });
        r.fields.push_back({ "word_01", 4, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"living", "motion-audit"} });
        r.fields.push_back({ "word_02", 8, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"living", "motion-audit"} });
        r.fields.push_back({ "word_03", 12, MldContractStorage::Raw32, 1, MldContractBasis::CodeSupported, MldContractCondition{}, {"living", "motion-audit"} });
        l.repeats.push_back(std::move(r)); }
      l.storageComplete = false; l.notes = {"Checked count equality: parameterCount = 11 + 4 * parameter[10]. Count two is observed, not the only representable count."};
      c.layouts.push_back(std::move(l)); }
    { MldContractRule r; r.id = "sequence-count"; r.kind = MldContractRuleKind::Extent;
      r.basis = MldContractBasis::CodeRequired; r.description = "The handler checks parameterCount = (recordCount - 1) * 4 + 15, equivalent to 11 + 4*recordCount; records start at parameter[11].";
      r.evidence = {"living", "motion-audit"};
      r.left = MldContractValue::context("parameters.count");
      r.right = MldContractValue::context("parameter.10"); r.right.multiplier = 4; r.right.addend = 11;
      r.check = MldContractCheck::Equality;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "motmv"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80101e64";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "motrand"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80106ee0";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "motscpt"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010b038";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "parameter-read-fields"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      l.fields.push_back({ "word_03", 16, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("motscpt.parameter-read-fields.word_03", "Read when the count guards permit the corresponding runtime slots; retain the handler-specific value tests."), {"living", "shared-setup"} });
      l.fields.push_back({ "word_04", 20, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("motscpt.parameter-read-fields.word_04", "Read when the count guards permit the corresponding runtime slots; retain the handler-specific value tests."), {"living", "shared-setup"} });
      l.storageComplete = false; l.notes = {};
      c.layouts.push_back(std::move(l)); }
    { MldContractRule r; r.id = "ordinary-motion-root"; r.kind = MldContractRuleKind::Binding;
      r.basis = MldContractBasis::CodeSupported; r.description = "The checked ordinary motion path retains object slot 0. Extra local objects are not paired with same-index motions.";
      r.evidence = {"living", "multi-object"};
      r.objectSlot = 0;
      r.check = MldContractCheck::Binding;
      r.condition = MldContractCondition::path("motscpt.ordinary-motion-root", "The checked ordinary motion path retains object slot 0. Extra local objects are not paired with same-index motions.");
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "extra-object-roles"; r.kind = MldContractRuleKind::Unresolved;
      r.basis = MldContractBasis::Unresolved; r.description = "Some extra local object roles, external selectors or resource substitutions remain unresolved; retain the slots.";
      r.evidence = {"living", "multi-object"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "motscptCol"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010ae90";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "motscptuv"; c.route = MldContractRoute::UnresolvedExactName;
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "Mtrain"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800d42b8";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "nametag"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80129058";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "NoPutfldIsland"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c7378";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "noritama"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010f924";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "parameter-read-fields"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      l.fields.push_back({ "word_08", 36, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("noritama.parameter-read-fields.word_08", "Read from the target entry by paired tamaue; not a direct top-level noritama read."), {"living"} });
      l.fields.push_back({ "word_09", 40, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("noritama.parameter-read-fields.word_09", "Read from the target entry by paired tamaue; not a direct top-level noritama read."), {"living"} });
      l.fields.push_back({ "word_10", 44, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("noritama.parameter-read-fields.word_10", "Read from the target entry by paired tamaue; not a direct top-level noritama read."), {"living"} });
      l.fields.push_back({ "word_12", 52, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("noritama.parameter-read-fields.word_12", "Read from the target entry by paired tamaue; not a direct top-level noritama read."), {"living"} });
      l.storageComplete = false; l.notes = {};
      c.layouts.push_back(std::move(l)); }
    { MldContractRule r; r.id = "paired-consumer"; r.kind = MldContractRuleKind::Selection;
      r.basis = MldContractBasis::CodeSupported; r.description = "The checked tamaue path consumes target noritama parameter words 8/9/10 and 12. Top-level no-direct-read notes do not make the target payload empty.";
      r.evidence = {"living"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically.", "Target word 11 and later target groups in longer observed profiles retain unresolved ownership."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "objPlayerAct"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80119ff4";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractRule r; r.id = "ordinary-motion-root"; r.kind = MldContractRuleKind::Binding;
      r.basis = MldContractBasis::CodeSupported; r.description = "The checked ordinary motion path retains object slot 0. Extra local objects are not paired with same-index motions.";
      r.evidence = {"living", "multi-object"};
      r.objectSlot = 0;
      r.check = MldContractCheck::Binding;
      r.condition = MldContractCondition::path("objPlayerAct.ordinary-motion-root", "The checked ordinary motion path retains object slot 0. Extra local objects are not paired with same-index motions.");
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "extra-object-roles"; r.kind = MldContractRuleKind::Unresolved;
      r.basis = MldContractBasis::Unresolved; r.description = "Some extra local object roles, external selectors or resource substitutions remain unresolved; retain the slots.";
      r.evidence = {"living", "multi-object"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically.", "Checked setup registers extra slots 1 through 7; teardown reaches slot 8. The asymmetry is not resolved."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "onemotion"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010850c";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "onepic"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80107b18";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "pchangemot"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "801073b4";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "pcharand"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80106428";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "pcharandever"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80105dd0";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "playersub"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010e074";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "promi"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800ce064";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "parameter-read-fields"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      l.fields.push_back({ "word_08", 36, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("promi.parameter-read-fields.word_08", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_09", 40, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("promi.parameter-read-fields.word_09", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_10", 44, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("promi.parameter-read-fields.word_10", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_11", 48, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("promi.parameter-read-fields.word_11", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_12", 52, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("promi.parameter-read-fields.word_12", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.fields.push_back({ "word_13", 56, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("promi.parameter-read-fields.word_13", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "multi-object"} });
      l.storageComplete = false; l.notes = {};
      c.layouts.push_back(std::move(l)); }
    { MldContractRule r; r.id = "active-parameter-count"; r.kind = MldContractRuleKind::Minimum;
      r.basis = MldContractBasis::CodeGuarded; r.description = "The checked active spawn path requires parameterCount > 13.";
      r.evidence = {"living", "multi-object"};
      r.list = "parameters";
      r.minimumSlots = 14;
      r.check = MldContractCheck::MinimumCount;
      r.condition = MldContractCondition::path("promi.active-spawn", "The checked active spawn path requires parameterCount > 13.");
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "active-object-count"; r.kind = MldContractRuleKind::Minimum;
      r.basis = MldContractBasis::CodeGuarded; r.description = "The checked active spawn path requires raw object slot count > 11.";
      r.evidence = {"living", "multi-object"};
      r.list = "objectSlots";
      r.minimumSlots = 12;
      r.check = MldContractCheck::MinimumCount;
      r.condition = MldContractCondition::path("promi.active-spawn", "The checked active spawn path requires raw object slot count > 11.");
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "active-motion-count"; r.kind = MldContractRuleKind::Minimum;
      r.basis = MldContractBasis::CodeGuarded; r.description = "The checked active spawn path requires raw motion slot count > 5.";
      r.evidence = {"living", "multi-object"};
      r.list = "motionSlots";
      r.minimumSlots = 6;
      r.check = MldContractCheck::MinimumCount;
      r.condition = MldContractCondition::path("promi.active-spawn", "The checked active spawn path requires raw motion slot count > 5.");
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "child-0"; r.kind = MldContractRuleKind::Binding;
      r.basis = MldContractBasis::CodeGuarded; r.description = "Checked object/motion relationship; slot numbers exclude the count word.";
      r.evidence = {"living", "multi-object"};
      r.objectSlot = 0;
      r.primaryMotionSlots = {0};
      r.secondaryMotionSlots = {3};
      r.check = MldContractCheck::Binding;
      r.condition = MldContractCondition::path("promi.child-0", "Small child index modulo 3 equals 0.");
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "child-1"; r.kind = MldContractRuleKind::Binding;
      r.basis = MldContractBasis::CodeGuarded; r.description = "Checked object/motion relationship; slot numbers exclude the count word.";
      r.evidence = {"living", "multi-object"};
      r.objectSlot = 1;
      r.primaryMotionSlots = {1};
      r.secondaryMotionSlots = {4};
      r.check = MldContractCheck::Binding;
      r.condition = MldContractCondition::path("promi.child-1", "Small child index modulo 3 equals 1.");
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "child-2"; r.kind = MldContractRuleKind::Binding;
      r.basis = MldContractBasis::CodeGuarded; r.description = "Checked object/motion relationship; slot numbers exclude the count word.";
      r.evidence = {"living", "multi-object"};
      r.objectSlot = 2;
      r.primaryMotionSlots = {2};
      r.secondaryMotionSlots = {5};
      r.check = MldContractCheck::Binding;
      r.condition = MldContractCondition::path("promi.child-2", "Small child index modulo 3 equals 2.");
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "other-objects"; r.kind = MldContractRuleKind::Selection;
      r.basis = MldContractBasis::CodeSupported; r.description = "Other effect callbacks select object slots 3 through 11; no parallel motion mapping is inferred.";
      r.evidence = {"living", "multi-object"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "roll1"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010493c";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "rollax"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "801046d4";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "rollmot"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80104450";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "parameter-read-fields"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      l.fields.push_back({ "word_08", 36, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("rollmot.parameter-read-fields.word_08", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_09", 40, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("rollmot.parameter-read-fields.word_09", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.storageComplete = false; l.notes = {};
      c.layouts.push_back(std::move(l)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "rope1"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010e1bc";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "rope2"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010e190";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "salenter"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80108e30";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "salexit"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80108df8";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_arm"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80127994";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_croot"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "801295ec";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractRule r; r.id = "phase-selector"; r.kind = MldContractRuleKind::Selection;
      r.basis = MldContractBasis::CodeSupported; r.description = "The current timeline phase selects a bounded motion slot; there is no ordinary object root in the checked handler.";
      r.evidence = {"living", "multi-object"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "eight-zero-words"; r.kind = MldContractRuleKind::Preservation;
      r.basis = MldContractBasis::CorpusObserved; r.description = "Observed parameters are eight zero words. They are not a required eight-word camera selector schema.";
      r.evidence = {"living", "multi-object"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_enemy02"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80127f20";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractRule r; r.id = "ordinary-motion-root"; r.kind = MldContractRuleKind::Binding;
      r.basis = MldContractBasis::CodeSupported; r.description = "The checked ordinary motion path retains object slot 0. Extra local objects are not paired with same-index motions.";
      r.evidence = {"living", "multi-object"};
      r.objectSlot = 0;
      r.check = MldContractCheck::Binding;
      r.condition = MldContractCondition::path("sb_enemy02.ordinary-motion-root", "The checked ordinary motion path retains object slot 0. Extra local objects are not paired with same-index motions.");
      c.rules.push_back(std::move(r)); }
    { MldContractRule r; r.id = "extra-object-roles"; r.kind = MldContractRuleKind::Unresolved;
      r.basis = MldContractBasis::Unresolved; r.description = "Some extra local object roles, external selectors or resource substitutions remain unresolved; retain the slots.";
      r.evidence = {"living", "multi-object"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_fun"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8014ddf4";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_gun"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8014bd90";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_lgun"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8014b6f8";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_other"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8014d1f4";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_point"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80153dc8";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_root"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "801296c4";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_rudder"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8014d9fc";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_ship00"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8014e0e4";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_tama00"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80120a90";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_tama01"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80121918";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_window"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8014d658";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_wing"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8014d398";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "smoke1"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "801052a8";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "stormgrd"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8019c190";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "tamaoti"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010250c";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "tamaue"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010f648";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "timingPmot"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80105800";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "train"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800d3f00";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "trainPic"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800d3c00";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "treasure"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8019df70";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "wall"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010427c";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "parameter-read-fields"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      l.fields.push_back({ "word_03", 16, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("wall.parameter-read-fields.word_03", "Read when the count guards permit the corresponding runtime slots; retain the handler-specific value tests."), {"living", "shared-setup"} });
      l.fields.push_back({ "word_04", 20, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("wall.parameter-read-fields.word_04", "Read when the count guards permit the corresponding runtime slots; retain the handler-specific value tests."), {"living", "shared-setup"} });
      l.storageComplete = false; l.notes = {};
      c.layouts.push_back(std::move(l)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "wallmot"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80108828";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "walluv"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "801089b8";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "parameter-read-fields"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      l.fields.push_back({ "word_03", 16, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("walluv.parameter-read-fields.word_03", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "shared-setup"} });
      l.fields.push_back({ "word_04", 20, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("walluv.parameter-read-fields.word_04", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "shared-setup"} });
      l.fields.push_back({ "word_08", 36, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("walluv.parameter-read-fields.word_08", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "shared-setup"} });
      l.fields.push_back({ "word_09", 40, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("walluv.parameter-read-fields.word_09", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "shared-setup"} });
      l.fields.push_back({ "word_10", 44, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("walluv.parameter-read-fields.word_10", "Checked handler/helper path; other branch guards are retained in research notes."), {"living", "shared-setup"} });
      l.storageComplete = false; l.notes = {};
      c.layouts.push_back(std::move(l)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically.", "Words 8/9 are serialized 32-bit values narrowed to coordinate halfwords at runtime; do not encode them as two adjacent I16 values."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "yuki"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010361c";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "plaDefaultAct"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010e26c";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "objPeopleAct"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010de84";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "stage0099"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c8998";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldbaseIsland"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c6ff8";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldCloud"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c7058";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldCloudScroll"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c7038";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldCloudScroll2"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c7018";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldWall"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c6fd8";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "stage5555"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c682c";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "vnn"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c67a8";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "vn8"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c6724";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldKaminari"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c69cc";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldStorm2"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c7398";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldMoon"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c6e68";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "stage0122"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "801090a8";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "salout"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80108cc4";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "kyoriA"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80108ca4";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "housi"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80108ca0";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "untei"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010e164";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "mapDrawMod"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010085c";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "mod2p"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80100768";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "kmodel"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800e29cc";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "stage0107"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800d4964";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "stage0209"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800d4944";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "kdoor1"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8009c3d0";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "door2"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8009bed8";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "pchangeuv"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800d57e8";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "chgptnmat"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800c6310";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "motrandse"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8010699c";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "parameter-read-fields"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      l.fields.push_back({ "word_08", 36, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("motrandse.parameter-read-fields.word_08", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_09", 40, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("motrandse.parameter-read-fields.word_09", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_10", 44, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("motrandse.parameter-read-fields.word_10", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_11", 48, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("motrandse.parameter-read-fields.word_11", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_12", 52, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("motrandse.parameter-read-fields.word_12", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_13", 56, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("motrandse.parameter-read-fields.word_13", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_14", 60, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("motrandse.parameter-read-fields.word_14", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_15", 64, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("motrandse.parameter-read-fields.word_15", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_16", 68, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("motrandse.parameter-read-fields.word_16", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_17", 72, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("motrandse.parameter-read-fields.word_17", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.storageComplete = false; l.notes = {};
      c.layouts.push_back(std::move(l)); }
    { MldContractRule r; r.id = "variable-tail-start"; r.kind = MldContractRuleKind::Extent;
      r.basis = MldContractBasis::CodeSupported; r.description = "The shared variable motion-control tail starts at parameter[18] and extends to the declared parameter count; its element semantics and all branch guards are not flattened here.";
      r.evidence = {"living"};
      r.check = MldContractCheck::Description;
      c.rules.push_back(std::move(r)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically.", "No authored row in this survey corpus. Code-supported behavior is separate from observed storage."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_man2"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800a39e0";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_putmodel"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800ac474";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_Sprite3D"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800b2428";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "mapSilverShild"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800b2c1c";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "eff_SS_Control"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800b29ac";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "PadVibration"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80122b34";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldManshipB"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800fc8ec";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldManshipC"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800fb6f4";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldTouch2"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8019d678";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "GeneralAlpha"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "800d8584";
      c.normalization = MldContractNormalization::ReviewedPartial;
    { MldContractLayout l;
      l.id = "parameter-read-fields"; l.base = "parameter-count-word";
      l.extent.kind = MldContractExtentKind::ParameterCount;
      l.fields.push_back({ "word_08", 36, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("GeneralAlpha.parameter-read-fields.word_08", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_09", 40, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("GeneralAlpha.parameter-read-fields.word_09", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_10", 44, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("GeneralAlpha.parameter-read-fields.word_10", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_11", 48, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("GeneralAlpha.parameter-read-fields.word_11", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_12", 52, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("GeneralAlpha.parameter-read-fields.word_12", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_13", 56, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("GeneralAlpha.parameter-read-fields.word_13", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_14", 60, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("GeneralAlpha.parameter-read-fields.word_14", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_15", 64, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("GeneralAlpha.parameter-read-fields.word_15", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.fields.push_back({ "word_16", 68, MldContractStorage::Raw32, 1, MldContractBasis::CodeGuarded, MldContractCondition::path("GeneralAlpha.parameter-read-fields.word_16", "Checked handler/helper path; other branch guards are retained in research notes."), {"living"} });
      l.storageComplete = false; l.notes = {};
      c.layouts.push_back(std::move(l)); }
      c.unresolved = {"Complete handler payload coverage is not established. Unlisted bytes/words are retained as unresolved, including zero-filled tails.", "Dreamcast and other regional handler equivalence is unassessed; this profile must not be inherited automatically.", "Observed 15/17-word profiles are not promoted to universal required lengths; word values narrowed into runtime shorts retain 32-bit serialized storage.", "No authored row in this survey corpus. Code-supported behavior is separate from observed storage."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "fldRipple"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8019d330";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_tama"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80129560";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_enemyxx"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80124108";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_ene_partsxx"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "80123f30";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_geff_smoke3"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "8014996c";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    { MldEntryContract c; c.name = "sb_geff_man"; c.route = MldContractRoute::NamedTable;
      c.functionAddress = "801491cc";
      c.normalization = MldContractNormalization::EvidenceOnly;
      c.unresolved = {"Handler-specific fields and resource relationships are not normalized in this edition."};
      p.contracts.push_back(std::move(c)); }
    return { std::move(p) };
}
} // namespace spice::mld::detail
