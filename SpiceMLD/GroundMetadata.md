# MLD ground triangle metadata

GRND and ground-role GOBJ triangle streams retain three raw `u16` words per triangle. The third word is the authored decimal ground value plus the stream winding bit. Raw words remain authoritative; `decodeTriangleMetadataWord()` computes the runtime-derived view when needed.

The source `0x8000` bit is separated as stream winding before decoding. The low 15 bits are split into decimal ones, tens, hundreds, and thousands positions. Ones, tens, and hundreds table contributions are combined with bitwise OR; the thousands contribution is added afterward. There is no ten-thousands lookup, so values in that position are reported but ignored by the decoder.

Static GameCube consumers establish the following useful descriptions:

- Ones: packed collision and camera modifier family.
- Tens: encounter selector. The movement consumer accepts `1..9`; selector `9` is statically supported but absent from the analyzed corpora.
- Hundreds: surface-response payload. GameCube audio behavior is directly observed, and payload one has an additional effect path.
- Thousands: high-bit ground-class contribution, observed in Area 99 data.

The Dreamcast executable independently confirms the same decoder tables and arithmetic. Equivalent downstream meanings on Dreamcast are a strong cross-version inference, not a directly traced Dreamcast consumer result.

## GRND and GOBJ vertex layouts

The ground-stream parser and canonical writer support these observed vertex chunks:

- `0x22`: position, three 32-bit words.
- `0x29`: position and normal, six 32-bit words.
- `0x2A`: position, normal, and ARGB8 diffuse color, seven 32-bit words.
- `0x2B`: position, normal, and raw user attributes, seven 32-bit words.

Diffuse color and raw user attributes are separate model fields. Canonical writing rejects mixed or partially populated records rather than converting between `0x2A` and `0x2B`.

## Patch output

Triangle selector edits operate on decoded MLD offsets and preserve winding plus every non-tens decimal position. Uncompressed GameCube and Dreamcast files receive endian-correct two-byte replacements. AKLZ GameCube files are decompressed, patched with the same expected-byte checks, recompressed, and verified by decompression before the replacement file is returned.

Patch planning does not attach disc, filename, area, resource-role, or content-identity policy to an edit.

## Reading field evidence

Link `SPICE::MLD` and include `SpiceMLD/MldFieldEvidenceProjection.h` from the repository root or `MldFieldEvidenceProjection.h` from the library include directory. Project once after importing or editing. The result owns its observations and does not require a reparse or export.

```cpp
#include "SpiceMLD/MldFieldEvidenceProjection.h"

void inspect(const spice::mld::MldDocument& document,
             const spice::mld::MldImportReceipt& receipt) {
    using namespace spice::mld;
    const auto facts = MldFieldEvidenceProjector::project(document, receipt);
    if (facts.bindingStatus != MldSourceBindingStatus::Matched) return;
    for (const auto& row : facts.entries) {
        if (!row.sourceOrdinal || row.groundSlots.stale) continue;
        if (row.groundSlots.status != MldFieldListStatus::PresentNonempty) continue;
        for (std::size_t i = 0; i < row.groundSlots.decodedCount(); ++i) {
            const auto word = row.groundSlots.words[i];
            const auto id = row.groundSlots.sourceSlots[i];
            // A zero word is a hole. Join a populated ID to facts.grounds by id.
            // A nonzero word without an ID is unresolved.
        }
    }
    for (const auto& ground : facts.grounds) {
        if (ground.stale || ground.sourceKind != MldGroundKind::Grnd) continue;
        const auto first = ground.cellStatus(0);
        // Missing, Empty, Complete and the failure states are distinct.
    }
}
```

- `Matched` verifies the private import identity, source digest, sizes, platform, wrapper and endian. A second import of identical bytes has a different identity. A foreign receipt or invalid resource identities return no observations. Omitting the receipt yields `ReceiptRequired` with unqualified rows and grounds.
- Rows follow current vector order. Use `id` to join rows, `sourceOrdinal` for original order, and `sourceEntryId` and signed `sourceTableId` for physical keys. New rows have no source ordinal. `moved` and `contentChanged` are independent. The document holds current values.
- Check each of `groundSlots`, `groundLinks`, `motionSlots`, `objectSlots`, `functionParameters` and `parameterList2` separately. The optional pointer is zero for absence. `declaredCount` may be missing. `decodedCount()` counts readable words, including holes and duplicates. Truncated lists expose only the readable prefix and do not drive resource discovery. Links are full-width words with no 16-slot cap. The entry-wide `sourceListsComplete` flag remains available.
- A list edit sets its own `stale` flag. A geometry edit sets the ground's `stale` flag even when every entry is unchanged. The snapshot still describes the original import. Reproject after edits and check freshness before joining source triangle indices to current meshes.
- Ground coverage is `Unqualified`, `Unreadable`, `Partial`, `Empty` or `Complete`. A usable mesh can have partial coverage. Older unframed SPICE streams may yield editable geometry with unsupported framing. A verified empty GRND has no referenced triangles. A valid attachment-free GOBJ tree is empty.
- GRND keeps grid extent, declared cell and set counts, backed cells and sparse set status separately. Vector indices are physical ordinals. `cellStatus(i)` returns `Missing` outside the backed prefix. A cell's `references.size()` is its decoded count. Signed set and stream fields retain their raw 16-bit words. Negative values never select a set or window. Vertex indices are unsigned. A resolved reference indexes the original mesh and `triangles`. Set translation is already included in the mesh.
- GOBJ uses root, child, sibling traversal. Node evidence retains parent, lookup tag, link failures, attachment status and declared and decoded group counts. Triangle sources index the original node mesh. Node, attachment and cell offsets are resource-relative. Triangle flag offsets are absolute in the decoded MLD.
- Canonical rebuilds use counted strips or groups, with a three-pair window per triangle. GRND can split sets by vertex format or index capacity. Original strip partitioning and unknown group-header fields are not guaranteed after a rebuild. No gameplay, registration, activation or pathfinding policy is implied by structural coverage.
