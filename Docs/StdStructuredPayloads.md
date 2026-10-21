# Structured STD command payloads

SpiceStd exposes seven additional commands through dedicated `StdEntryPayloadContent` variants. They represent established source fields and explicit byte spans whose authored schema remains unresolved. Native source parsing no longer requires consumers to decode opaque payload bytes for these commands.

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

All seven variants currently report `StdEntryPayload::hasPreservationOnlySpans() == true`. `StdDocument::hasOpaqueContent()` includes these spans even though the payload is structured. Writing requires the native document's original import receipt and the same source byte order. Ordinary document and receipt copies remain usable; a default receipt, an independent import of identical bytes, changed source metadata, or a fabricated payload ID cannot certify those spans. These checks apply even if the preserved arrays happen to contain zeros.

Known fields and preserved bytes can be edited within the imported document. Writing rebuilds offsets and record layout and can relocate a payload or change raw/AKLZ storage while retaining its unresolved bytes. No source-structure proof allows arbitrary cross-endian rewriting of these spans yet, so a different target byte order is rejected. Removing all preservation-only content can restore the existing receipt-free writing rules for the remaining fully encoded content. A constructed document containing these new partially decoded variants has no native preservation evidence and is not writable through this path.

JSON export advances `spice_std_json_export` to schema version 7. New payloads use named kinds and fields plus `preserved...Hex` spans instead of whole opaque hex. This is an additive C++ variant change and a JSON representation change; rebuild consumers and re-export native sources. Other command variants retain their existing field representations. Type53 remains the separate receipt-backed source projection.

## Verification boundary

Public tests use independent synthetic native byte layouts in both byte orders. They check scalar widths, all FACECHANGE pairs and suffix fields, exact raw/AKLZ round trips, localized edits, relocation, malformed sizes, JSON representation, original-receipt binding, and cross-endian rejection. These tests establish codec mechanics; they do not certify game execution or complete cross-release visual equivalence. Real-data validation belongs in the separate private corpus test repository.
