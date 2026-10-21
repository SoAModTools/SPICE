# MLD structural contracts

`MldContractRegistry` describes MLD entry storage and known handler expectations. `MldContractInspector` provides read-only, explicitly invoked inspection. Neither changes document validation, writing, conversion, import or deduplication behavior.

```cpp
#include "SpiceMLD/SpiceMLD.h"

const auto& contracts = spice::mld::MldContractRegistry::builtIn();
const auto* definition = contracts.find("gc-us-existing-research", "motloop");

spice::mld::MldContractInspectionContext context;
context.profileId = "gc-us-existing-research";
context.storageEndian = spice::root::Endian::Big;
const auto inspection = spice::mld::MldContractInspector::inspectEntry(
    contracts, document, entryId, context);
```

## Definitions and qualification

The built-in profile covers 193 researched sections: 184 exact named handlers, three comm-route records, one fallback record and five unresolved exact-name records. Thirty-two sections contain reviewed partial definitions; the other 161 expose evidence-only status. There are 48 layouts, 57 rules and 21 packed record bodies, including common definitions. No handler has complete payload coverage. The profile describes existing US GameCube static research; selecting it does not qualify another region, Dreamcast, or game execution.

Lookups are exact and case-sensitive. The registry does not substitute an unknown name with a guessed handler. Entry inspection identifies the known `comm` prefix route without inventing a specialized payload contract. A recorded fallback classification describes research; it does not emulate the game's unresolved dispatch conditions.

Physical scalar widths are separate from semantic meaning. `Raw16` and `Raw32` preserve numeric bit patterns. `F32` inspection returns raw bits, including NaNs and signed zero. `Bytes` describes a bounded span; `CopyLayoutUnresolved` and `Unresolved` spans do not establish endian invariance or padding. Neutral names remain intentional.

Fields, records and rules retain stable evidence IDs and research snapshot fingerprints. These are provenance, not runtime proof or automatic refresh instructions. The library has no dependency on local research files or game assets. Maintain the compiled definitions as reviewed source; do not regenerate them silently against changed research.

## Inspection and applicability

Rule outcomes are `Satisfied`, `Violated`, `NotApplicable` and `Unresolved`. There is no aggregate runtime-validity result. Failed requirements are advisory warnings. A missing branch fact remains unresolved, and a false fact makes its rule inapplicable. Description-only rules remain unresolved even when their observations or relationships are useful to a tool.

Conditions use typed comparisons and boolean combinations; count expressions use checked signed 64-bit multiplication and addition. Descriptive research expressions are never executed. Inspect the selected definition's `condition.fact` to discover caller-supplied path facts. Examples include `common.index-thread`, `common.binder`, `promi.active-spawn`, `eff_camera.normal`, and `moonfish.child-object-1`. Affirm a fact only when inspecting that checked path. These facts are not inferred from resource counts. Field-specific facts retain separately documented guards instead of inventing one universal handler mode.

Entry inspection derives `parameters.count`, other `<list>.count` values and `parameter.<index>` values from the document. Caller values cannot override those facts. Null object/motion/ground slots count toward list length. List presence also accounts for `presentEmptyLists`. A required resource binding checks selected slots and referenced resource IDs, without pairing other object/motion slots by index. Parent-aware missing motion lookup remains unresolved when parent state is unavailable. Unknown secondary nullability is separate from explicitly allowed or required secondary motions. Candidate motions selected by state require a selection context value; for example, `moonfish.child-object-1.motionSlot` identifies one candidate slot rather than requiring all four state alternatives simultaneously.

Parameter blocks are reconstructed from U32 bit patterns using explicit native storage endian. This supports mixed-width packed records without interpreting a host U32 array as native bytes. The selected profile must match the supplied endian. Parameter offsets include the count word; parameter `i` begins at `4 + 4*i`. The count excludes itself. Physically absent parameter lists have no block to inspect.

`inspectLayout` accepts one bounded block beginning at the selected layout's declared base. The block must contain exactly that layout, with no unrelated trailing bytes. It checks owning extents, fields and repeats; it never follows native pointers outside the block. Pointer relationships requiring native allocation locations are not reconstructed from document IDs. Use common layouts to query the 0x68-byte entry, count-first resource lists, pointer-then-count entry texture lists and texture archive records. Embedded Ninja layouts remain SpiceModeling's responsibility.

Located fields own their bit-pattern results and block-relative ranges. `unresolvedRanges` covers bytes without an applicable, understood storage description. Applicability and storage completeness are independent: `declaredStorageComplete` repeats the selected definition's claim, while diagnostics can still identify malformed lengths. A complete record shape does not establish safe zero counts, accepted record order or whole-handler validity.

Packed-stream inspection starts at parameter 8 and retains the separate shared and `linePut` descriptions. Unknown records, negative lengths, invalid extents and unresolved body behavior stop affected traversal. Known `linePut` type 6 stops after its body. Established bodies may still contain unknown copied fields. Stream grammar remains explicitly incomplete. In particular, copied `deformv` descriptors, partial `fscranim` fields, light count-flag decoding and various runtime selectors remain unresolved.

## Custom registries

Construct an `MldContractRegistry` from public `MldContractProfile` values. Definitions are owned and exposed as const references; there is no global registration or implicit override precedence. Compose a replacement profile explicitly when changing a built-in definition. `validate()` returns schema diagnostics; construction throws `std::invalid_argument` atomically for invalid definitions.

Validation checks identities, evidence references, integer count references, condition arity, checked constant arithmetic, field bounds, overlap and completeness claims. Exact aliases require `aliasOf` and matching physical scalar elements; a byte span cannot alias numeric elements. Alternative physical interpretations belong in separate layouts. Corpus observations cannot become executable requirements.

JSON loading, parameter editing, entry factories, native serialization and handler-guided conversion are separate capabilities. Generic raw editing and writing remain available regardless of handler coverage. No file-size budgets or automatic repairs are introduced.

## Verification

Core synthetic tests exercise the migration inventory, malformed custom schemas, guards and expressions, list presence and holes, bindings, packed body extents, mixed widths, explicit endian, raw float bits, unresolved spans and non-mutation. Existing MLD/modeling regressions separately protect packaging and native behavior. No game/corpus files are required by these tests.
