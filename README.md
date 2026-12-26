# SPICE

SPICE is the Skies Package Interchange and Content Encoder, a Windows C++20 toolkit for inspecting, converting, and editing assets from *Skies of Arcadia* and *Skies of Arcadia Legends*.

## Features

- Dedicated libraries for supported Dreamcast and GameCube file formats.
- Platform-neutral editable models where safe rewriting is supported.
- `SpiceGrinder`, a command-line interface for conversion and export workflows.
- `SpiceRack`, a Qt desktop application for MLD and paired SST/SML inspection plus GVR/PVR texture editing.
- PNG, JSON, Blender IR, and selected ALX CSV interchange workflows.

## Building

SPICE uses CMake 3.26 or newer with Ninja, MSVC v145 and the Windows SDK on Windows x64. The full build includes SpiceRack, which uses Qt 6 Widgets (tested with Qt 6.10.3 for MSVC 2022 x64). CMake locates Qt directly. GoogleTest and LodePNG are included in the checkout.

From the repository root in an elevated x64 Developer PowerShell, set `Qt6_ROOT` to your Qt kit directory if needed. Configure and build with the same preset name.

```powershell
$env:Qt6_ROOT = 'C:\Qt\6.10.3\msvc2022_64'
cmake --preset debug
cmake --build --preset debug
ctest --preset debug

cmake --preset release
cmake --build --preset release
ctest --preset release
```

The presets write to `out/build/debug` and `out/build/release`. To build a single target after configuring, use a command such as `cmake --build --preset debug --target SpiceStd`. SpiceRack deploys its Qt runtime and plugins alongside the executable on Windows.

### Optional targets

All four options default to `ON` in a standalone checkout and `OFF` when embedded. For a standalone build without Qt, configure with `cmake --preset debug -DSPICE_BUILD_GUI=OFF`. CMake remembers the setting in that build directory until you change it.

| Option | Targets |
| --- | --- |
| `SPICE_BUILD_CLI` | `SpiceGrinder` |
| `SPICE_BUILD_GUI` | `SpiceRack` |
| `SPICE_BUILD_SCANNERS` | `SpiceBinCorpusScan`, `SpiceMllCorpusScan`, `SpiceStdCorpusScan` |
| `SPICE_BUILD_TESTS` | `SpiceTests` and its CTest entry |

### Embedding SPICE

Add the pinned checkout as a subdirectory and link the libraries whose APIs you use. The example builds STD, Root and Compression when you build `reader`.

```cmake
add_subdirectory(external/SPICE EXCLUDE_FROM_ALL)
add_executable(reader main.cpp)
target_link_libraries(reader PRIVATE SPICE::Std)
```

Use includes such as `#include <SpiceStd/StdDocumentImporter.h>`. Targets propagate include directories, a C++20 minimum and required static link dependencies. A C++23 consumer can keep its own standard and output directory. Libraries exposing SPICE headers to callers should link the corresponding targets with `PUBLIC`.

| Library group | Public CMake targets |
| --- | --- |
| Battle resources | `SPICE::Encounter`, `SPICE::SCT`, `SPICE::Trade`, `SPICE::SstSml`, `SPICE::Std`, `SPICE::MLD` |
| Binary, model and texture support | `SPICE::Compression`, `SPICE::Root`, `SPICE::Modeling`, `SPICE::Gvm`, `SPICE::Pvm` |
| Other resource formats | `SPICE::Bin`, `SPICE::Ect`, `SPICE::Mlk`, `SPICE::Mll`, `SPICE::WMap` |
| Shared application libraries | `SPICE::ContentGraph`, `SPICE::Mix` |

Each alias maps to a static build target named `Spice` plus the suffix, including `SpiceCompression`. When multiple dependencies bring their own SPICE checkouts, give each `add_subdirectory` call a distinct binary directory. The first checkout supplies all targets. Later calls reuse them if all 18 aliases are visible and each target declares `SPICE_API_VERSION` equal to `1`. A missing target or incompatible version stops configuration. The version identifies the public API contract. Bump it when making incompatible changes and pin a single compatible provider for the build.

### Ground encounters

Link `SPICE::Encounter` and include [SpiceEncounter/Encounter.h](SpiceEncounter/Encounter.h). Supply decoded bytes from a caller-qualified US GameCube revision 0 source. Decompress AKLZ members first. The functions do not detect editions or infer a member identity from its layout.

```cpp
auto result = spice::encounter::parse_us_gc_rev0_enp(bytes);
if (!result) return report(result.error, result.offset);
for (const auto& row : result.value->encounters)
    inspect(row.index, row.initiative, row.header, row.enemies);
```

`parse_us_gc_rev0_enp` retains eight enemy slots. `parse_us_gc_rev0_evp` supplies `events` with four player and seven enemy positions, metadata and the following byte used by the native copy. Both preserve physical row indices, vacancies (ID 255), repeated IDs and source offsets. Check `cd_fill` for event records containing only fill bytes. An incomplete directory, missing formation boundary, partial row or short referenced definition yields a diagnostic without publishing a partial table. The smallest occupied definition offset delimits the rows. Trailing input bytes are allowed for resident memory views.

Each occupied directory entry produces a definition with its original descriptor index, including aliases. For a standalone EBINIT or ECINIT record use `parse_us_gc_rev0_enemy(bytes, id)` with the ID resolved by the caller. Decision ordinal `i` is zero-based and has member offset `definition.offset + decision_start + i * decision_stride`. All 64 decision triples and four potential drop triples are retained. Runtime selection, eligibility, reward rolls and item grants are outside this reader.

### Visual Studio compatibility

The existing `SPICE.sln` and project files remain available for downstream repositories using MSBuild. Keep source lists and dependencies in sync while both builds are supported. The legacy solution requires Qt VS Tools with the `6.10.3_msvc2022_64` kit registered.

```powershell
& "C:\Program Files\Microsoft Visual Studio\18\Community\MSBuild\Current\Bin\amd64\MSBuild.exe" SPICE.sln /p:Configuration=Debug /p:Platform=x64
```

## Testing

The public `SpiceTests` suite is self-contained: its inputs are constructed synthetically and it does not require game files, extracted assets, or environment-variable opt-ins.

```powershell
ctest --preset debug
# Run a filtered suite directly from the repository root
.\out\build\debug\SpiceTests\SpiceTests.exe --gtest_filter=SpiceRootBinary.*
```

Compatibility testing against real game material is maintained separately in a private test repository. Corpus files remain outside every Git working tree and are never required for the public build or test workflow.

## Usage

Use the command-line help for the current command list and command-specific options:

```powershell
.\out\build\debug\SpiceGrinder\SpiceGrinder.exe --help
```

The cross-platform research audit accepts explicit Dreamcast and GameCube corpus roots and writes only manifests and semantic comparison reports:

```powershell
.\out\build\debug\SpiceGrinder\SpiceGrinder.exe audit-dreamcast-parity --dreamcast-us <dir> --gamecube-us <dir> --output <dir>
```

Launch the desktop application with:

```powershell
.\out\build\debug\SpiceRack\SpiceRack.exe
```

SpiceRack currently opens MLD, paired SST/SML, GVR, and PVR documents and can create GVR or PVR textures from PNG images. Opening either member of an SST/SML pair requires its same-directory, same-stem companion and presents the pair as one read-only battle-stage document.

## Blender importing

SpiceRack is able to export the contents of MLD files for import into Blender using a Blender IR .json format. To use this, load the blender importer script at `SpiceMLD\blender\spice_blender_ir_importer.py` as an addon in blender (Using `Edit -> Preferences -> Add-ons`). You can then use `File -> Import -> Spice Blender IR (.json)` to import Blender IR files. This is still under active development, so it is not yet fully accurate.

## Supported formats

Support varies by format. Some formats have semantic editors and writers, while others currently provide conservative parsing or research exports only.

| Format           | Project       | Current support                                                                                                                    |
| ---------------- | ------------- | ---------------------------------------------------------------------------------------------------------------------------------- |
| AKLZ             | `Compression` | Compresses and decompresses the wrapper used by many GameCube assets.                                                              |
| `.bin`           | `SpiceBin`    | Provides endian-aware read-only probing for known indexed HRS/UI families; `.bin` is not treated as one universal format.          |
| `WMAPAREA.BIN`   | `SpiceWMap`   | **Import: yes. Edit: yes. Write: yes.** Supports the headerless `3 x 24 x 28` world-map grid as raw or AKLZ data.                    |
| `.ect`           | `SpiceEct`    | **Import: yes. Edit: yes. Write: yes.** Dreamcast and GameCube encounter tables share one platform-neutral model.                  |
| `.enp`, `.evp`, EBINIT / ECINIT | `SpiceEncounter` | Read-only US GameCube revision 0 formations, enemy records, decision rows and potential rewards. |
| `.gvm` / `.gvr`  | `SpiceGvm`    | Parses GVM archives and decodes, creates, or edits GVR textures with PNG interchange.                                              |
| `.mld`           | `SpiceMLD`    | **Import: yes. Edit: MLD-owned content. Write: supported targets.** Embedded `SpiceModeling` documents remain read-only; Blender IR is a one-way projection. |
| `.mlk`           | `SpiceMlk`    | Provides endian-aware read-only battle-resource inspection, corpus reports, and embedded-MLD Blender IR exports.                   |
| `.mll`           | `SpiceMll`    | Parses big- and little-endian member archives and conservatively rebuilds them in their source endian.                             |
| `.pvm` / `.pvr`  | `SpicePvm`    | Parses, decodes, and encodes Dreamcast texture archives and textures.                                                              |
| `.sct`           | `SpiceSCT`    | **Import: yes. Edit: yes. Write: yes.** Canonical and preserving export paths are available while some opcode semantics remain incomplete. |
| `.sml` / `.sst`  | `SpiceSstSml` | **Import: yes. In-memory mutation: yes. Paired write: no.** Validation, analysis, and secondary materialization do not constitute container persistence. |
| `.std`           | `SpiceStd`    | **Import: yes. Edit: yes. Write: yes.** Either byte order and raw or AKLZ output are supported, subject to documented opaque-content restrictions. |
| ALX 5.0.0 `.csv` | `SpiceTrade`  | **Import: yes. Edit: yes. Write: no.** Fifteen whitelisted tables are published atomically as typed semantic models.                |

## Applications and supporting projects

| Project         | Purpose                                                                                                                   |
| --------------- | ------------------------------------------------------------------------------------------------------------------------- |
| `SpiceGrinder`  | Command-line interface for conversions, exports, and research operations.                                                 |
| `SpiceRack`     | Qt desktop interface for inspecting ECT, MLD, and paired SST/SML documents and editing standalone or embedded GVR/PVR textures. |
| `SpiceMix`      | Frontend-neutral operation and editable-document layer shared by SpiceGrinder and SpiceRack.                              |
| `SpiceRoot`     | Common endian, alignment, FourCC, and binary I/O primitives.                                                              |
| `SpiceModeling` | Read-only C++ model and motion documents plus the supported Skies of Arcadia block codecs; editing is intentionally disabled in this release. |
| `SpiceTests`    | Corpus-free GoogleTest suite using synthetic inputs only.                                                                 |

## Documentation

- [`Docs/`](Docs/) contains format layouts, implementation status, and known gaps.
- [`SpiceMLD/blender/`](SpiceMLD/blender/) contains the Blender IR importer and its usage notes.
- [`SpiceTrade/README.md`](SpiceTrade/README.md) documents the intentionally narrow ALX CSV compatibility surface.

## Acknowledgements

SPICE incorporates or builds on work from:

- [SA3D.Modeling](https://github.com/X-Hax/SA3D.Modeling) and the X-Hax contributors, which provide the upstream model and animation reference for `SpiceModeling`.
- SALSA, which provides reference metadata and terminology for SCT instructions.
- ALX 5.0.0, which provides the compatibility target for selected CSV tables.
- LodePNG, used for PNG encoding and decoding.

Third-party components remain subject to their respective licenses and notices.

SPICE is an independent fan and research project and is not affiliated with or endorsed by the rights holders of *Skies of Arcadia*.
