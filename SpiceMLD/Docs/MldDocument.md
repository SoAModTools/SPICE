# MLD document API

`MldDocument` is the consumer-neutral, mutable representation of an MLD container. It does not contain a container-wide source platform, region, byte order, compression flag, source path, parse status, diagnostics, or whole source/decoded byte image. Individual native resources can retain packaging evidence, including wrapper byte order and bounded chunk ranges, independently of the container receipt.

The document owns separate entry, object, motion, ground, texture-list, texture-archive, and opaque-member collections. Every member has a stable document-local ID. Entry slots refer to resources through those IDs, and the top-level `layout` records cross-category ordering without storing source offsets in semantic objects.

Objects and motions use strict decoded-or-opaque payload variants. Decoded model and motion payloads are read-only `SpiceModeling` documents in this release. MLD-owned entry fields, lists, GRND/GOBJ data, texture lists, textures, and opaque bytes remain directly mutable.

Decoded model and motion encodings contain their bounded native units and embedded dependencies, rather than the remainder of a backing read view. Tagged chunk headers establish the intrinsic payload extent; an immediately following bounded `POF0` belongs to that chunk. Object wrappers can additionally own an embedded texture-list chunk and explicitly bounded uninterpreted prefix, gap, or tail bytes. Each chunk's relative pointers use its own payload base, independently of the containing MLD's byte order or file address.

The source evidence distinguishes the inferred backing view, declared wrapper allocation, owned encoding, dependency chunks, relocation blocks, and opaque attachments. Imported native resources retain a bounded, offset-zero copy of this layout as packaging evidence, outside their modeling/display projection. Bytes between an asset's owned end and the next independent resource remain separate document-owned opaque members, so they survive preserving output without becoming part of the model or motion encoding. Independent archive, ground, index, and counted-list boundaries also bound undecoded resources; malformed lengths do not establish ownership of a following archive. Resources without established native ownership import as opaque payloads. If both byte orders imply plausible but different chunk ends, ownership remains unresolved and a diagnostic identifies the ambiguity.

Preserving output retains an unchanged native object wrapper and its opaque attachments when the requested texture-list binding still matches. Repacking a known wrapper also retains its owned opaque gaps and tail, and reports that unknown references inside those attachments are not repaired.

`MldDocumentImporter` automatically identifies Dreamcast little-endian raw input and GameCube big-endian raw or AKLZ-wrapped input. Region is not an MLD parsing concept. Source observations and layout evidence are returned in the copyable `MldImportReceipt`, separately from the document.

Output is explicit through `MldDocumentWriter::write(document, target, receipt)`. Dreamcast output is raw; GameCube output may be raw or AKLZ-wrapped. `MldWriteTarget::layout` defaults to `MldContainerLayout::Automatic`: compatible source layouts retain the preservation path, while entry bindings, entry order, resource identities, and native extent changes trigger fresh assembly. Select `MldContainerLayout::Rebuild` to request fresh assembly explicitly. A supplied receipt must match the document's source identity; it supplies provenance and entry-owned encoding details rather than fixing the entry or resource counts.

Fresh assembly places the selected native units and dependencies, encodes GRND/GOBJ and the texture archive, emits independent counted lists, and regenerates the index and container references. Entry order comes from `entries`; `layout` controls cross-category resource ordering. Unassigned objects, motions, grounds, and texture lists remain available in the in-memory document but have no native entry reference and are omitted from rebuilt output. The explicit texture archive and retained opaque members are still emitted. Texture records retain their native record words and encoded prefix/tail attachments. There is no implicit content deduplication or unused-image removal. Optional output-only package deduplication is described in [PackageDeduplication.md](PackageDeduplication.md).

`MldContainerEditor` provides `insertEntry`, `removeEntry`, and `moveEntry`, plus object, motion, and ground append/replace operations. Insertion and move positions are zero-based final positions. Entry IDs are document-local identities; native `entryId` and `tableId` remain independent fields. The editor maintains layout membership and retains retired IDs so a new entry cannot reuse removed source metadata. It does not infer gameplay meaning or rewrite values in opaque/function-parameter payloads.

Appending or replacing an asset creates a fresh resource ID and updates only the selected entry slot. Other entries and other slots keep their assigned content. `packageObject` extracts a model's explicit texture-list dependency and matching named images; `MldObjectPackage` carries the replacement payload, optional model texture list, and images into the destination document. Package IDs are reassigned internally. Entry and model texture lists remain independent. Images are appended without deduplication. When an unambiguous imported image name collides with the destination archive, the editor assigns a unique name within the native 32-byte field and remaps the package's explicit model list, reporting the rename. Duplicate names within the source package, or collisions without an explicit model list, remain unresolved with diagnostics. Unresolved names remain visible through texture-resolution diagnostics. A decoded motion's variants must encode the same native unit to share one resource.

`MldContainerEditor::packageEntry(source, entryId)` returns a detached `MldEntryPackage` and diagnostics. It collects one entry, selected objects/motions/grounds, all recorded motion interpretations, independent entry/model texture lists, and exactly the named image dependencies. Repeated resource slots remain aliases; holes and present-empty lists remain intact. Missing or ambiguous dependencies and incomplete source lists fail collection. Owned native wrapper attachments and `MldEntry::nativeOpaqueBytes` are retained, with warnings about unknown references. Unrelated source opaque members and unused archive images are excluded. The package retains immutable native documents and bytes after the source closes; no source receipt is needed to import it.

`importEntry(destination, package, position, options)` stages a complete edit, allocates fresh destination-local IDs (including motion variants and images), remaps all package references, and validates before updating the destination. Failures leave the destination unchanged. No content deduplication occurs. Imported texture names that collide with destination images or list names receive unique names and updates across both imported entry and model lists. Native entry/table identifiers are preserved with collision warnings unless explicitly replaced through `MldEntryImportOptions`. Parameters and ground-link values remain unchanged; gameplay/external relationships are not inferred. Removing the source entry remains a separate operation.

```cpp
auto collected = MldContainerEditor::packageEntry(source, selectedEntry);
if (!collected.ok()) { /* report collected.diagnostics */ return; }
auto imported = MldContainerEditor::importEntry(destination, *collected.package,
    destination.entries.size());
if (!imported.ok()) { /* report imported.diagnostics */ return; }
auto written = MldDocumentWriter::write(destination,
    {MldPlatform::Dreamcast, MldWrapper::Raw, MldContainerLayout::Rebuild});
```

`MldWriteTarget::nativeMode` defaults to `MldNativeWriteMode::MatchTarget`. The writer prepares selected native resources once, before selecting preservation versus reconstruction. Objects and tagged texture lists are passed as bounded units with optional POF0 to `SpiceModeling::NinjaEndianConverter`; motions supply every stored layout/Euler interpretation. Source order is established from bounded lengths and explicit inspection, independently of container order. Ambiguous source order, incomplete fields, invalid units, or conflicting interpretations return diagnostics and no output. Same-endian requests receive the same native completeness checks. Prepared bytes retain intrinsic lengths, raw scalar values, pointer relationships, and fixed byte streams. MLD wrapper/list placement and GRND/GOBJ encoding remain in SpiceMLD. This does not serialize semantic edits to model/motion documents.

Select `MldNativeWriteMode::Preserve` explicitly to retain source native encodings, including units lacking complete conversion coverage. Preservation emits a warning and does not claim those units match the target byte order. The low-level `MldFileWriter` always copies native units; its options identify whether its caller already prepared them, and cross-endian preservation is diagnosed.

Texture transcoding is not implemented by entry import or native preparation. Compatible image bitstreams are copied exactly. A target requiring PVR when supplied GVR, or vice versa, fails with a texture-encoding diagnostic and no output. Prepare matching encoded images separately; the future texture component will provide format and authored/regenerated mip policies. Native conversion, texture encoding, archive composition, and compression have separate effects on size and establish no game-runtime guarantee.

For example, after decoding an edited native model through `ModelDocumentCodec`, replace an entry's assignment using the package workflow:

```cpp
auto package = MldContainerEditor::packageObject(document, sourceObjectId);
package->payload = editedNativeModel.document;
auto replaced = MldContainerEditor::replaceObject(document, entryId, slot, std::move(*package));
auto written = MldDocumentWriter::write(document, target, &receipt);
```

`MldEntry::presentEmptyLists` distinguishes a null list pointer from a present zero-count list for each of the six counted entry lists. New empty lists default to absent; import retains native presence. Nonempty vectors always emit present lists, including vectors containing only null asset slots. An empty container has a zero entry count and an index-table offset of `0x14`; the writer emits a valid empty archive count. Import and output accept this structural representation, without certifying how a particular game handler uses an empty container.

Automatic output with opaque content requires its matching receipt. Explicit rebuilding can also accept newly supplied opaque content. Rebuilding copies retained opaque bytes verbatim and warns that unknown embedded references and byte order are not repaired; selected Ninja units must still pass target preparation unless explicit native preservation is requested. Removing opaque members is an explicit document edit. Malformed imported lists require explicit rebuilding to emit the current semantic values with diagnostics; whole-entry collection additionally requires explicit repair of `sourceListsComplete` after their values have been resolved. Container counts and locations are bounded by their actual 32-bit fields and available encoded bytes rather than source-size ceilings or game-memory budgets.

`MldBlenderIrProjector` is the supported one-way Blender bridge. It accepts only an `MldDocument`; Blender-specific state and Blender IR are not canonical MLD content.

The older `MldFile`, `MldParser`, and `MldFileWriter` types are retained only as internal migration machinery and are intentionally absent from the `SpiceMLD.h` public umbrella.
