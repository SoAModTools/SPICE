# Structured STD command payloads

SpiceStd exposes 106 researched command keys through 104 dedicated `StdEntryPayloadContent` shapes. The complete inventory is in [STD file records](StdFileRecords.md). The seven control payloads detailed below remain part of that inventory. They represent established source fields and explicit byte spans whose authored schema remains unresolved. Native source parsing no longer requires consumers to decode opaque payload bytes for these commands.

| Combined type | Binary name | Size | Variant |
| --- | --- | --- | --- |
| `0x0003000E` | FACECHANGE | `0x11C` | `StdFaceChangePayload` |
| `0x0003002E` | ICON CONTROLL | `0x20` | `StdIconControlPayload` |
| `0x0003003B` | STREAM SET | `0x24` | `StdStreamSetPayload` |
| `0x0003003D` | TOKUSHUTAIKI | `0x18` | `StdTokushutaikiPayload` |
| `0x00030027` | SET PAUSE | `0x3C` | `StdSetPausePayload` |
| `0x0003005A` | REVIVE STOP | `0x18` | `StdReviveStopPayload` |
| `0x00030024` | CALL EFFECT | `0x20` | `StdCallEffectPayload` |

The keys and physical contracts come from the `20261016_1321_std_ir` static research and the later `20261021_0455_std_raw_spans` native reviews. The latter includes GC US/EU/JP, DC US/EU/JP, and original EU Dreamcast debug scopes. Evidence depth and remaining alias/lifetime questions are field-specific; this is not runtime or arbitrary-target qualification. In particular, TOKUSHUTAIKI is `0x3D`; `0x3E` is the distinct CAMERA EFFECT command and is outside this batch.

## FACECHANGE source interface

`StdFaceChangePayload` contains the shared physical prefix, signed encoded `optionalResourceKey` at `+0x08`, twelve preserved bytes at `+0x0C`, all 64 `timeline` entries beginning at `+0x18`, and separate signed `repeatFirst`/`repeatLast` fields at `+0x118`/`+0x11A`. Each `StdFaceChangeTimelineEntry` holds signed `faceSelector` and `durationTicks` values. Inactive entries, negative values, and every physical slot remain represented.

Zero resource key selects the owner/fallback texture context. Resolving a nonzero key to a particular external resource requires release and loader context; no file is opened or selected by the payload codec. The timeline is a source sequence, distinct from model timelines and from an implemented evaluator. SPICE does not calculate visits, decide motion completion, mutate model tables, update visual counts, or simulate callback lifetime.

```cpp
const auto* table = std::get_if<spice::stdfile::StdEntryTableContent>(&document.content);
if (table != nullptr) {
    for (const auto& record : table->records) {
        if (!record.payload) continue;
        const auto* payload = spice::stdfile::findEntryPayload(*table, *record.payload);
        if (payload == nullptr) continue;
        if (const auto* face = std::get_if<spice::stdfile::StdFaceChangePayload>(&payload->content)) {
            // Consume face->optionalResourceKey, face->timeline,
            // face->repeatFirst and face->repeatLast as authored source values.
        }
    }
}
```

Conditional native negative repeat indices can read the twelve-byte pre-table span as signed halfwords. This establishes a conditional consumer, not a normal authored substructure or proof of shipped negative-index behavior. The codec retains `preserved0c` in physical order and does not normalize repeat indices, reinterpret the gap as extra timeline entries, or reject source values merely to simplify an evaluator. Consumers must qualify their own executable behavior.

## Other source fields

- ICON CONTROLL exposes `controlFlags`, activation/completion ticks, and the two helper transition parameters. Its three preserved spans remain distinct.
- STREAM SET exposes `pendingSlotDelay`. The selected stream comes from runtime pending slots; the source payload does not contain a new stream resource ID.
- TOKUSHUTAIKI exposes `behaviorFlags`, `requestedActionKey`, and `requestedSecondaryActionKey`. These two halfwords are action lookup arguments, not activation/completion timing.
- SET PAUSE exposes ten signed `targetActionIds` followed by ten signed `triggerTicks`. No runtime mutable list or target array is embedded in the document.
- REVIVE STOP exposes `enableTick` and `disableTick`. They bound the established global-bit operation; no broader interpretation of revival is imposed.
- CALL EFFECT exposes activation, two signed effect arguments, three separate unsigned byte controls (`targetSelectionMode`, `explicitCombatantSlot`, `repeatDelayTicks`), and a full numeric flag word. Unknown enum values and flag bits remain representable.

## Writing and preservation

All seven variants detailed above report `StdEntryPayload::hasPreservationOnlySpans() == true`. `StdDocument::hasOpaqueContent()` includes these spans even though the payload is structured. Writing requires the native document's original import receipt, the same source byte order, and the same source release profile. Ordinary document and receipt copies remain usable; a default receipt, an independent import of identical bytes, changed source metadata, or a fabricated payload ID cannot certify those spans. These checks apply even if the preserved arrays happen to contain zeros.

Known fields and preserved bytes can be edited within the imported document. Writing rebuilds offsets and record layout and can relocate a payload or change raw/AKLZ storage while retaining its unresolved bytes. No source-structure proof allows arbitrary cross-endian rewriting of these spans yet, so a different target byte order is rejected. Removing all preservation-only content can restore the existing receipt-free writing rules for the remaining fully encoded content. A constructed document containing these new partially decoded variants has no native preservation evidence and is not writable through this path.

JSON export uses `spice_std_json_export` schema version 8. These seven payloads retain named fields and `preserved...Hex` spans. The additional shapes expose named fields, nested f32 bit/value pairs, preserved byte objects (`bytesHex`), and explicit representation/value objects for conditional halfwords. Type53 is now structured; its original source projection remains available with unchanged provenance requirements.

## Complete catalog and source profiles

`stdCommandCatalog()` and `StdCommandCatalog.inc` provide command identity, fixed extent, canonical physical key, and codec coverage from one registry. SPARC MODEL (`0x00030046`) shares the SPARC physical payload; FP SAMPLE (`0x00050000`) shares SYSTEM CAMERA. Their encoded command keys remain unchanged. DAMAGE SET, FLAIREWING, MLDLINK SET, and MOTION LOAD are recognized fixed-size opaque null/stub payloads. END CODE (`0x0003005B` and `0x00050013`) has no fixed payload contract; positive descriptor records and the negative-location container terminator remain separate concepts.

Set `StdImportOptions::releaseProfile` explicitly when the source release is known. Supported values are GameCubeUS/EU/JP, DreamcastUS/EU/JP, and DreamcastEUDebugOriginal. A conflicting byte-order override is rejected. `StdWriteTarget::releaseProfile` is optional; omission retains receipt context. Supplying a different profile does not adapt unresolved fields or their native callbacks.

`StdProfiledHalfword` holds either a raw physical pair, a numeric u16/s16, or a byte with its preserved adjacent byte. UPSMOKE DX's `+0x40`, PUL PACK's `+0x24`, and EXT CHARA's `+0x20`/`+0x24` are GC halfwords versus DC bytes. PUTITEM and DRAQMA HAND cleanup flags at `+0x06` are numeric in the qualified six extended targets and preserved for DC JP; omitted profiles retain raw bytes. FP FADE's `+0x06` is numeric only for DC US/EU; other profiles retain the pair. Zero raw bytes do not imply a qualified numeric interpretation. Validation rejects variant representations that disagree with the explicit profile.

The latest source contracts also expose PUTCOPYMODEL `+0x50` as bit-exact f32 and HIGH SHD's full fifteen-word mask at `+0x6C`. Conditional SH4 wide footprints in SYS CAMERA2 do not turn source operands into f64 fields; its unresolved tail stays preserved. FACECHANGE's conditional negative-index lookup does not establish an ordinary extra serialized table, so `+0x0C..+0x17` stays raw.

## Schema 8 migration

Rebuild all consumers of `StdEntryPayloadContent`; exhaustive visitors must handle the expanded alternatives. The 86 additional structures are in `StdAdditionalPayloads.inc`, and existing public headers expose the same variant. Do not retain assumptions that known type53 is opaque: use `StdPutModelMinusPayload` for editing and `StdType53Projector` for source-qualified resource projection. Malformed type53 extents now fail import at the command contract boundary.

SPARC's `choices`/`StdSparcChoice` becomes `selectorSequence`/`StdSparcSequenceEntry`, with `selectorValue` and `durationTicks`. `choiceFirstRaw`/`choiceLastRaw` becomes `sequenceFirstRaw`/`sequenceLastRaw`; `durationOrActivationCount` becomes `anchorParameterRaw`. The old `setupWord0`/`setupWord1` interpretation is replaced by the four physical `preserved0c` bytes. The normal-child table is a deterministic, zero-duration-terminated sequence, not a weighted random choice table; this does not define every child branch. Reimport native sources rather than mechanically renaming old JSON.

SPARC, PUTMODEL, MOTION PAUSE, MOVE MODEL, HIT WEAPON, and POINT LIGHT now join the preservation-bound shapes because their unresolved spans cannot safely be promoted to target-independent numeric fields. Constructed payloads without native evidence are writable only when their entire source layout is established and no preserved content remains. Preserve the receipt when editing or relocating partial shapes. This API revision implements source coverage; it introduces no cross-release adapters.

## Verification boundary

Public tests use independent synthetic native byte layouts in both byte orders. They check scalar widths, all FACECHANGE pairs and suffix fields, exact raw/AKLZ round trips, localized edits, relocation, malformed sizes, JSON representation, original-receipt binding, and cross-endian rejection. These tests establish codec mechanics; they do not certify game execution or complete cross-release visual equivalence. Real-data validation belongs in the separate private corpus test repository.
