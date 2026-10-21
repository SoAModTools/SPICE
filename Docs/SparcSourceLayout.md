# SPARC source layout

The physical payload is exactly `0x164` bytes. The earlier four-byte displacement correction is retained: there is no padding at `+0x1C`, and the two trailing halfwords are separate from the 64-entry sequence.

| Source span | Representation |
| --- | --- |
| `+0x00..+0x07` | Shared action-selection prefix |
| `+0x08` | Encoded MLD filename key |
| `+0x0C..+0x0F` | `preserved0c`, raw transport bytes |
| `+0x10` | `childMetadataRaw` word |
| `+0x14 / +0x16` | Signed `sparcDelayTicks` / `effectLifetimeTicks` |
| `+0x18 / +0x1A` | Signed `anchorParameterRaw` / `childParameterS16` |
| `+0x1C..+0x27` | Three bit-exact `positionOrOffset` floats |
| `+0x28..+0x33` | Three bit-exact `velocityVector` floats |
| `+0x34 / +0x36` | Signed `spawnCount` / `randomRange` |
| `+0x38 / +0x3A` | Signed `spawnMode` / `raw3a` |
| `+0x3C` | Bit-exact `childDivisorOrParameter` |
| `+0x40..+0x47` | Two `childParameters40` floats |
| `+0x48..+0x53` | Three `vectorMultipliers` floats |
| `+0x54..+0x5F` | Three `secondaryVector` floats |
| `+0x60..+0x15F` | 64 signed selector/duration pairs in `selectorSequence` |
| `+0x160 / +0x162` | Separate signed `sequenceFirstRaw` / `sequenceLastRaw` |

The normal-child selector table advances deterministically and terminates on zero duration. It is not a weighted RNG choice table, and this contract does not describe every child branch. Current evidence does not establish `+0x18` as a duration or activation count; the API retains a neutral anchor parameter name. Constructor transport of `+0x0C` does not establish numeric interpretation, so those four bytes remain preserved.

SPARC MODEL shares this physical codec while retaining its encoded `0x00030046` record key. Both keys require their original import receipt, original source profile context, and source byte order for writing. Known fields can be edited and the payload can be relocated or rewrapped. These contracts do not certify arbitrary cross-release conversion or runtime behavior.

Schema 8 intentionally replaces the probability-oriented API and the two assumed setup halfwords. See [migration details](StdStructuredPayloads.md). Independent synthetic native-byte tests distinguish adjacent offsets, every physical sequence slot, suffix fields, signed values, and f32 bits; native corpus checks live in the private test repository.
