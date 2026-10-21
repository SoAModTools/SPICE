# Texture preparation and authored mipmaps

`MldTexturePreparer::prepare` prepares one immutable encoded texture for a platform. `MldDocumentWriter` calls it once for each selected archive image before choosing a container layout and reuses the result in both writer paths. The source document, imported receipt, entry/model lists and texture identities are not modified. Codec bitstreams stay in SpiceGvm and SpicePvm; archive records, alignment, names and bindings stay in SpiceMLD.

```cpp
spice::mld::MldWriteTarget target{
    spice::mld::MldPlatform::Dreamcast,
    spice::mld::MldWrapper::Raw
};
// Default: retain authored levels; preserve already compatible images verbatim.
auto output = spice::mld::MldDocumentWriter::write(document, target, &receipt);
```

The default transcoding route uses direct 16-bit PVR, choosing among ARGB1555, RGB565 and ARGB4444 across all retained levels while considering alpha. Default reverse conversion uses GVR RGBA8. Color precision can change even when every authored mip is retained. Converted target images are decoded again, and per-level pixel changes and maximum channel error are reported. These are structural/image checks, not game-runtime certification.

## Explicit choices

`MldWriteTarget::textureOptions` sets defaults. `textureOverrides`, keyed by document-local `MldTextureId`, selects different choices for individual images. An override replaces the complete default options for that texture. Unknown override IDs are errors. Explicit codec options, `forceReencode`, or an image/mipmap transformation requests re-encoding even for a compatible source; otherwise compatible encoded images remain exact, including layouts the transcoder cannot decode. `allowTranscoding = false` retains the previous rejection behavior for incompatible images or requested re-encoding.

```cpp
auto& options = target.textureOverrides[textureId];
options.pvr = spice::pvm::encoding::PvrEncodeOptions{};
options.pvr->pixelFormat = spice::pvm::model::PixelFormat::Argb4444;
options.pvr->dataLayout = spice::pvm::model::DataLayout::TwiddledMipmaps;
// Only when explicitly wanted: retain existing levels and fill a missing tail.
options.mipPolicy = spice::mld::MldTextureMipPolicy::CompleteMissingTail;
```

| Choice | Behavior |
| --- | --- |
| `PreserveAuthored` | Retain all supplied levels. An incompatible target layout returns diagnostics without output. |
| `CompleteMissingTail` | Retain supplied levels and generate only the missing smaller levels. |
| `Regenerate` | Retain the base image, discard authored lower levels, and generate a new chain. |
| `BaseOnly` | Explicitly discard lower levels and select a non-mipmapped layout. |
| Alpha `Preserve`, `Binary`, `Opaque` | Retain source alpha before encoding, apply the selected binary threshold, or make alpha opaque. Target pixel-format precision is reported separately. |
| `ResizeNearest` | Resize each retained level to the requested halving dimensions. |
| `PadTransparent` | Place each level at the top-left of a larger transparent image. UVs are not repaired. |
| `Ordered4x4` | Dither RGB for direct PVR encoding. Alpha is not dithered. |
| VQ `MedianCut` / `MostFrequent` | Select deterministic weighted codebook quantization. Compression can introduce additional image differences. |

Generation uses a clamped 2×2 box filter. Resizing and padding require both target dimensions; shrinking via padding and retaining more levels than a resized chain can contain are errors. Source global indices are retained with the target's encoding. Known archive alignment controls are normalized on cross-platform conversion; source alignment replacement and retained uninterpreted archive controls/tails receive separate diagnostics.

## Mip storage

`spice::gvm::parsing::decodeGvrMipChain` accepts exactly one canonical bounded GVRT, optionally preceded by GCIX/GBIX. It exposes every decoded level and its padded physical range, validates complete palette storage, and has no checkerboard or partially decoded preview fallback. A chain ending at a complete stored level can be returned explicitly as partial. Unknown tags/layouts, partial blocks and unexplained trailing storage are errors, with stable diagnostic codes and byte ranges. External source palettes require explicit `GvrMipOptions` context; unrelated trailing data is not guessed to be a palette.

`spice::gvm::encoding::encodeGvr(span<images>, options)` accepts largest-first supplied levels, including valid rectangular or partial chains, without regeneration. The source palette for indexed GVR output is built across every supplied level. `generateMipmaps` is reserved for the existing single-image overload; `mipmapped` retains a singleton/partial source mip flag when needed. Existing browsing APIs remain available.

PVR mipmapped families use complete square power-of-two layouts. A partial GVR chain requires an explicit tail-completion or regeneration choice to fit those layouts; rectangular authored mips require an explicit dimension transformation or base-only choice. Ordinary twiddled mipmaps retain their two-byte prefix, and the DMA family retains its six-byte prefix. Stock Skies dimension observations are warnings, not arbitrary library size budgets.

The SDK-style VQ stream begins with a dummy zero byte before the 2×2 indices. The encoder reserves codebook entry zero for the logical 1×1 color and writes zero in that dummy location; it does not write an independent 1×1 index. The decoder obtains the logical color from entry zero and marks `PvrMipLevel::codebookDerived`. Its range points at the codebook color. Nonzero dummy bytes are reported and not interpreted as authored indices. This follows the Katana layout convention; it does not claim every historical SDK or third-party writer used the same convention.

## Results and limits

Successful standalone preparation returns an owned texture and a report. Failed preparation returns no texture. Writing fails atomically without container output if required preparation fails; diagnostics and available reports remain inspectable. Reports distinguish byte-preserved images, source/output encoded sizes, retained source-level identities, generated/dropped levels, and measured pixel differences. Dimension changes compare against the transformed reference where an authored pixel comparison is unavailable.

Stable diagnostic families include `gvr.header`, `gvr.palette_required`, `gvr.truncated_level`, `gvr.trailing_storage`, `texture.incomplete_chain`, `texture.square_mips`, `texture.layout_mips`, `texture.indexed_pvr_unsupported`, `texture.mips_generated`, `texture.mips_dropped`, `texture.pixels_changed`, and `texture.verify`. Writer diagnostics prefix the standalone code and texture name. A codec's unsupported operation is distinct from an advisory compatibility observation.

Indexed PVR decoding/encoding and palette installation remain separate work. Existing compatible indexed bytes can be preserved. Indexed GVR source images can be expanded to direct PVR, and existing GVR indexed encoding can be selected in the reverse direction. No palette resource is invented or installed into Dreamcast MLD by this component. There is no source-size ceiling, automatic deduplication, automatic resizing, runtime approval gate, or promise that arbitrary imported content will run in a game.
