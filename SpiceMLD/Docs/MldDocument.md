# MLD document API

`MldDocument` is the consumer-neutral, mutable representation of an MLD container. It does not contain a source platform, region, byte order, compression flag, source path, parse status, diagnostics, or whole source/decoded byte image.

The document owns separate entry, object, motion, ground, texture-list, texture-archive, and opaque-member collections. Every member has a stable document-local ID. Entry slots refer to resources through those IDs, and the top-level `layout` records cross-category ordering without storing source offsets in semantic objects.

Objects and motions use strict decoded-or-opaque payload variants. Decoded model and motion payloads are read-only `SpiceModeling` documents in this release. MLD-owned entry fields, lists, GRND/GOBJ data, texture lists, textures, and opaque bytes remain directly mutable.

Decoded model and motion encodings contain their bounded native units and embedded dependencies, rather than the remainder of a backing read view. Tagged chunk headers establish the intrinsic payload extent; an immediately following bounded `POF0` belongs to that chunk. Object wrappers can additionally own an embedded texture-list chunk and explicitly bounded uninterpreted prefix, gap, or tail bytes. Each chunk's relative pointers use its own payload base, independently of the containing MLD's byte order or file address.

The internal source evidence distinguishes the inferred backing view, declared wrapper allocation, owned encoding, dependency chunks, relocation blocks, and opaque attachments. These observations remain outside the semantic document. Bytes between an asset's owned end and the next independent resource remain separate document-owned opaque members, so they survive preserving output without becoming part of the model or motion encoding. Independent archive, ground, index, and counted-list boundaries also bound undecoded resources; malformed lengths do not establish ownership of a following archive. Resources without established native ownership import as opaque payloads. If both byte orders imply plausible but different chunk ends, ownership remains unresolved and a diagnostic identifies the ambiguity.

Preserving output retains an unchanged native object wrapper and its opaque attachments when the requested texture-list binding still matches. This ownership support does not enable entry addition/removal, target-endian asset conversion, or deduplication; those require the later container-packaging phases.

`MldDocumentImporter` automatically identifies Dreamcast little-endian raw input and GameCube big-endian raw or AKLZ-wrapped input. Region is not an MLD parsing concept. Source observations and layout evidence are returned in the copyable `MldImportReceipt`, separately from the document.

Output is explicit through `MldDocumentWriter::write(document, target, receipt)`. Dreamcast output is raw; GameCube output may be raw or AKLZ-wrapped. A receipt is required whenever opaque content must be preserved. `MldDocumentValidator` applies the same target rules before writing and rejects dangling IDs or collection mutations that the current encoder cannot represent.

`MldBlenderIrProjector` is the supported one-way Blender bridge. It accepts only an `MldDocument`; Blender-specific state and Blender IR are not canonical MLD content.

The older `MldFile`, `MldParser`, and `MldFileWriter` types are retained only as internal migration machinery and are intentionally absent from the `SpiceMLD.h` public umbrella.
