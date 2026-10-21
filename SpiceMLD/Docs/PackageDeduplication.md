# Optional MLD package deduplication

`MldDocumentWriter` can consolidate equivalent prepared resources during fresh assembly. Each category is opt-in through `MldWriteTarget::deduplication`; the default remains disabled. The source document, resource IDs, entry assignments, import receipt and immutable native documents stay unchanged. Any enabled category requests rebuilding, including when `layout` is `Automatic` and a receipt is supplied.

```cpp
spice::mld::MldWriteTarget target{
    spice::mld::MldPlatform::Dreamcast,
    spice::mld::MldWrapper::Raw
};
target.deduplication = {
    .objects = true,
    .motions = true,
    .textureLists = true,
    .textures = true
};
const auto output = spice::mld::MldDocumentWriter::write(document, target, receipt);
```

## Equivalence and placement

Target preparation precedes comparison. Hashes select candidates; complete encoded-byte and relevant metadata comparisons confirm matches. Representatives follow the existing output layout for objects, motions and direct entry texture lists, and archive order for images. Hash collisions never establish equivalence. Existing aliases and empty slots keep their ordering and meaning. Unassigned objects and motions are omitted under the usual assembly rules and do not become candidates. Unreferenced unique archive images are retained.

| Category | Sharing rule |
| --- | --- |
| Objects | Complete output packages with verified Ninja units must match byte for byte, including hierarchy, wrapper flags, native fields, embedded texture-list names, ordered slots, record words, texture-list location and all retained attachments. Byte-equal bounded opaque attachments can share with a warning; their embedded references remain uninterpreted. Incomplete ownership and preservation-only units remain separate. Equal display geometry is insufficient. |
| Motions | Target-verified bytes and motion kind must match. The sets of target layouts and Euler widths must also match; variant order and duplicate interpretations are ignored. Different interpretation sets remain separate even if their bytes happen to agree. Preservation-only or opaque motions are excluded. |
| Direct entry texture lists | Compare canonical relative list encoding, including ordered names and every native record word, before assigning absolute MLD pointers. Equal lists share one direct list. Model lists remain inside their complete object packages; entry/model list roles are never interchanged. |
| Images | Prepared encoded bytes, dimensions, format/palette/mip metadata, global-index state and native archive record words must match. All authored mip storage participates. Strict codec access must establish complete understood image storage; display pixels and the browsing `decoded` flag are not equivalence evidence. |

The native texture archive contains sequential records and image blocks. It does not provide independent image-address aliases. Consolidation therefore removes redundant records and remaps their names in a temporary copy of every known entry/model texture list. Slot count, slot order, repeated slots, native slot words and unresolved unrelated names remain intact. Different image names can consolidate, while ambiguous or empty archive names remain separate. No fuzzy name matching, lossy comparison, repalettization, mip regeneration, global-index reassignment or implicit unused-image removal occurs.

Images with unexplained tails, unknown archive controls or unexplained alignment prefixes remain separate. Established zero alignment under the known Dreamcast alignment control is regenerated during placement. Unknown codecs and unresolved external palette dependencies are preserved where normal writing supports them, but are not consolidated. Indexed PVR and palette integration remain separate work.

## Reports and editing

Successful output includes `MldDocumentWriteResult::deduplication`, with separate typed alias lists for objects, motions, direct texture lists and images. Each pair identifies an input resource and its representative. `payloadBytes` measures redundant encoded payload only; it excludes archive records, container alignment, wrapper compression and changes caused by other preparation choices. Compare final output lengths with optimization disabled to measure total file-size effects. Texture preparation reports still cover every input image, including consolidated images. Failed writes return no bytes and no applied deduplication report.

Replacing or appending an asset continues to allocate a fresh identity and change only the selected assignment. Writing with sharing does not merge editable document resources. Reimported output naturally reflects its physical aliases; `MldContainerEditor` replacement still splits the selected assignment from the others. Disabling optimization retains separate selected resource identities in output, while existing references to the same identity continue to share storage.

Sharing can be observable when game code mutates native resources. Texture consolidation also changes archive ordinals and names outside known lists; opaque or external references cannot be inferred. These are reported compatibility observations, not runtime guarantees or approval gates. Each category can be disabled independently. Ground resources, generic counted entry lists, internal vertex arrays and attaches are outside this phase.

Core checks cover enabled/disabled categories, both platforms, exact native fields, different source endian, independent bindings, all authored mip bytes, record metadata, ambiguous names and opaque attachments, motion interpretation sets, receipt rebuilding, deterministic output and replacement independence. Approved private Release regressions exercise full entry packages separately; no corpus files belong in this repository.
