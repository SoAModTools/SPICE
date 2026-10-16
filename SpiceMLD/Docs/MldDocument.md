# MLD document API

`MldDocument` is the consumer-neutral, mutable representation of an MLD container. It does not contain a source platform, region, byte order, compression flag, source path, parse status, diagnostics, or whole source/decoded byte image.

The document owns separate entry, object, motion, ground, texture-list, texture-archive, and opaque-member collections. Every member has a stable document-local ID. Entry slots refer to resources through those IDs, and the top-level `layout` records cross-category ordering without storing source offsets in semantic objects.

Objects and motions use strict decoded-or-opaque payload variants. Decoded model and motion payloads are read-only `SpiceModeling` documents in this release. MLD-owned entry fields, lists, GRND/GOBJ data, texture lists, textures, and opaque bytes remain directly mutable.

Decoded model and motion encodings contain their bounded native units and embedded dependencies, rather than the remainder of a backing read view. Tagged chunk headers establish the intrinsic payload extent; an immediately following bounded `POF0` belongs to that chunk. Object wrappers can additionally own an embedded texture-list chunk and explicitly bounded uninterpreted prefix, gap, or tail bytes. Each chunk's relative pointers use its own payload base, independently of the containing MLD's byte order or file address.

The internal source evidence distinguishes the inferred backing view, declared wrapper allocation, owned encoding, dependency chunks, relocation blocks, and opaque attachments. These observations remain outside the semantic document. Bytes between an asset's owned end and the next independent resource remain separate document-owned opaque members, so they survive preserving output without becoming part of the model or motion encoding. Independent archive, ground, index, and counted-list boundaries also bound undecoded resources; malformed lengths do not establish ownership of a following archive. Resources without established native ownership import as opaque payloads. If both byte orders imply plausible but different chunk ends, ownership remains unresolved and a diagnostic identifies the ambiguity.

Preserving output retains an unchanged native object wrapper and its opaque attachments when the requested texture-list binding still matches. Repacking a known wrapper also retains its owned opaque gaps and tail, and reports that unknown references inside those attachments are not repaired.

`MldDocumentImporter` automatically identifies Dreamcast little-endian raw input and GameCube big-endian raw or AKLZ-wrapped input. Region is not an MLD parsing concept. Source observations and layout evidence are returned in the copyable `MldImportReceipt`, separately from the document.

Output is explicit through `MldDocumentWriter::write(document, target, receipt)`. Dreamcast output is raw; GameCube output may be raw or AKLZ-wrapped. `MldWriteTarget::layout` defaults to `MldContainerLayout::Automatic`: compatible source layouts retain the preservation path, while entry bindings, entry order, resource identities, and native extent changes trigger fresh assembly. Select `MldContainerLayout::Rebuild` to request fresh assembly explicitly. A supplied receipt must match the document's source identity; it supplies provenance and entry-owned encoding details rather than fixing the entry or resource counts.

Fresh assembly places the selected native units and dependencies, encodes GRND/GOBJ and the texture archive, emits independent counted lists, and regenerates the index and container references. Entry order comes from `entries`; `layout` controls cross-category resource ordering. Unassigned objects, motions, grounds, and texture lists remain available in the in-memory document but have no native entry reference and are omitted from rebuilt output. The explicit texture archive and retained opaque members are still emitted. Texture records retain their native record words and encoded prefix/tail attachments. There is no implicit content deduplication or unused-image removal.

`MldContainerEditor` provides `insertEntry`, `removeEntry`, and `moveEntry`, plus object, motion, and ground append/replace operations. Insertion and move positions are zero-based final positions. Entry IDs are document-local identities; native `entryId` and `tableId` remain independent fields. The editor maintains layout membership and retains retired IDs so a new entry cannot reuse removed source metadata. It does not infer gameplay meaning or rewrite values in opaque/function-parameter payloads.

Appending or replacing an asset creates a fresh resource ID and updates only the selected entry slot. Other entries and other slots keep their assigned content. `packageObject` extracts a model's explicit texture-list dependency and matching named images; `MldObjectPackage` carries the replacement payload, optional model texture list, and images into the destination document. Package IDs are reassigned internally. Entry and model texture lists remain independent. Images are appended without deduplication. When an unambiguous imported image name collides with the destination archive, the editor assigns a unique name within the native 32-byte field and remaps the package's explicit model list, reporting the rename. Duplicate names within the source package, or collisions without an explicit model list, remain unresolved with diagnostics. Unresolved names remain visible through texture-resolution diagnostics. A decoded motion's variants must encode the same native unit to share one resource.

For example, after decoding an edited native model through `ModelDocumentCodec`, replace an entry's assignment using the package workflow:

```cpp
auto package = MldContainerEditor::packageObject(document, sourceObjectId);
package->payload = editedNativeModel.document;
auto replaced = MldContainerEditor::replaceObject(document, entryId, slot, std::move(*package));
auto written = MldDocumentWriter::write(document, target, &receipt);
```

`MldEntry::presentEmptyLists` distinguishes a null list pointer from a present zero-count list for each of the six counted entry lists. New empty lists default to absent; import retains native presence. Nonempty vectors always emit present lists, including vectors containing only null asset slots. An empty container has a zero entry count and an index-table offset of `0x14`; the writer emits a valid empty archive count. Import and output accept this structural representation, without certifying how a particular game handler uses an empty container.

Automatic output with opaque content requires its matching receipt. Explicit rebuilding can also accept newly supplied opaque content. Rebuilding copies retained opaque bytes verbatim and warns that unknown embedded references and byte order are not repaired. Removing opaque members is an explicit document edit. Malformed imported lists require explicit rebuilding to emit the current semantic values with diagnostics. Native models and motions keep their input encoding: schema-aware native endian conversion and semantic model/motion serialization remain separate capabilities. Container counts and locations are bounded by their actual 32-bit fields and available encoded bytes rather than source-size ceilings or game-memory budgets.

`MldBlenderIrProjector` is the supported one-way Blender bridge. It accepts only an `MldDocument`; Blender-specific state and Blender IR are not canonical MLD content.

The older `MldFile`, `MldParser`, and `MldFileWriter` types are retained only as internal migration machinery and are intentionally absent from the `SpiceMLD.h` public umbrella.
