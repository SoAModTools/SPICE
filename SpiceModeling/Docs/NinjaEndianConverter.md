# Native Ninja endian conversion

`NinjaEndianConverter`, available through `SpiceModeling.h`, converts a bounded native Ninja unit without rebuilding its semantic model. It preserves the input length, pointer values, sharing, command order, sparse key schedules, and numeric bit patterns. The source span is never modified.

## Input and context

Pass exactly one tagged block beginning at offset zero, optionally followed by its POF0 block. Supported primary tags are NJCM, NMDM, NSSM, NCAM, NJTL, and GJTL. Exclude container wrappers, other assets, and bytes outside that owned unit. Tags are preserved as byte strings; converting a texture list does not rename its tag or change its bindings.

Source and target byte order must be supplied explicitly. No platform inference or endian detection occurs in the converter. Motions additionally need one or more `NinjaMotionInterpretation` values carrying `MotionTargetLayout` and `EulerRecordWidth`. A shape channel requires explicit vertex/normal counts for each applicable target lane. An empty target layout explicitly describes zero lanes; the service does not infer counts from address spacing.

```cpp
#include "SpiceModeling/SpiceModeling.h"

using namespace spice::modeling;
NinjaEndianContext context(Structs::Endian::Big);
// For motions, add context.motionInterpretations with the target layout and Euler width.
auto inspection = NinjaEndianConverter::inspect(nativeBytes, context);
auto converted = NinjaEndianConverter::convert(nativeBytes, context, Structs::Endian::Little);
if (converted.ok()) {
    // converted.bytes contains a complete, verified native unit.
}
```

## Atomic results and diagnostics

`Converted` and `AlreadyTarget` contain output bytes. `Incomplete` and `Invalid` contain no output bytes. Same-endian requests undergo the same completeness checks and return an exact copy only when successful. Preserving `ModelDocumentCodec::encode` and `MotionDocumentCodec::encode` behavior is unchanged and remains available independently.

`inspect` returns `complete`, `valid`, unique numeric field/byte counts, preserved byte count, unresolved ranges, and diagnostics. Diagnostics carry a stable `NinjaEndianDiagnosticCode`, severity, source range, and description. `Incomplete` identifies unavailable schema or context, including unsupported tags and unexplained storage. `Invalid` identifies malformed structures, contradictory field descriptions, invalid pointers/lengths, or failed target verification.

Field maps and collectors are internal. `convert` reinspects its own input, applies each distinct numeric operation once in a separate buffer, and inspects that output using the requested endian. It checks field widths, raw scalar bits, pointer relationships, fixed bytes, and lengths before returning bytes. A failed inspection or verification discards the output.

## Native storage rules

The existing parsers collect primitive U16/U32 reads and declare storage that their semantic projections omit. Signed and float helpers delegate to these canonical reads. Packed headers swap as containing integers; paired 16-bit colors and intensities swap independently. Fourth Vec4 components, null vertex words, material/strip size words, motion reserved fields, and null-slot counts are included. The quaternion node's scalar at offset `0x34` is included.

Spotlight keys are 20 bytes: frame, two distances, and two angles. Strip normals occupy three 16-bit components. Vertex intensity forms contain separate 16-bit diffuse/specular fields. These rules apply to raw storage; conversion does not normalize or synthesize semantic values.

Shape references are described before duplicate-frame maps and array caches can discard them. Multiple compatible motion interpretations merge their storage descriptions. Width/endian conflicts fail atomically, including overlapping 16-bit and 32-bit interpretations of the same bytes.

POF0 is a fixed-order encoded stream. Its bytes remain unchanged while its tagged size field changes endian. Relocations must identify parser-described native pointer fields within the owning payload. The service does not require every pointer or null field to appear in POF0. Missing or empty POF0 is accepted by the standalone contract.

Only structurally established alignment is retained as padding: a short gap immediately preceding a declared aligned record, or final four-byte payload alignment. Unexplained storage remains unresolved even when filled with zeros. The service does not discard, compact, or guess how to swap such bytes.

## Boundaries

NJBM basic geometry and other tags without complete native parser descriptions return precise diagnostics. This service supplies no texture image transcoding, semantic serialization, deduplication, container placement, or runtime compatibility certification. It imposes no source-size budget; bounds follow available input and the native reader's 32-bit address representation.

SpiceMLD integration is separate. SpiceMLD owns container entries, assignments, wrappers, list associations, archives, and final placement. It must pass bounded native units and interpretation context to this service rather than duplicate Ninja field rules.

## Tagged texture-list encoding

`NinjaTextureListCodec::encode(records, targetEndian, tag)` emits a bounded NJTL/GJTL list plus POF0 from names and two retained native record words per slot. It creates canonical fields and delegates endian conversion and verification to `NinjaEndianConverter`. Empty lists use a null record pointer. Embedded nulls, unsupported tags, and nonrepresentable sizes return diagnostics and no bytes. This API owns native relative pointers and relocation emission; it has no MLD dependency, texture-image codec, or container-absolute placement policy.
