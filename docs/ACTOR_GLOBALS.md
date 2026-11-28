# Secondary actor script globals

The real actor vtable's integer and float pointer accessors now have natural
member source in `SecondaryActorGlobalPointers.cpp`. They use the existing
declarations in `SecondaryActorConstructionView`: this in ECX, one integer
reference on the stack and RET4. They introduce no substitute virtual interface.

| Entry | Complete native bytes | Fields | Status |
| --- | ---: | ---: | --- |
| 419EF0 | 270 | 21 DIR32 | Cold normal-COFF exact |
| 41A560 | 278 | 19 DIR32 | Cold normal-COFF exact |

The checked `SecondaryActorVariables` projection identifies four integer cells
and eight float cells in construction's existing 48-byte state+23C storage.
Creation copies these twelve words without conversion. The integer accessor
exposes all four own cells, three master cells and four selected-actor cells;
the float accessor exposes all eight own cells and the selected actor's first
four float cells. The selected actor is the existing master+1C pointer.

| Reference range | Integer pointer | Float pointer |
| --- | --- | --- |
| -9985..-9982 | Own integers 0..3 | Null |
| -9981..-9978 | Null | Own floats 0..3 |
| -9949..-9947 | Master words +10/+14/+18 | Null |
| -9943..-9940 | Selected actor integers 0..3 | Null |
| -9939..-9936 | Null | Selected actor floats 0..3 |
| -9935..-9932 | Null | Own floats 4..7 |
| Other references | Null | Null |

These pointer ranges differ from the value-reader ranges. No value-reader body
or large instruction dispatcher is claimed by this checkpoint. Selected-actor
pointer formation preserves the original unchecked arithmetic; a new null-owner
guard would change behavior. The master and variable views project existing
storage rather than defining new global instances or original nominal classes.

## Complete ownership and fixed local destinations

The integer owner comprises 173 code bytes, three alignment bytes, a 48-byte
twelve-entry table and a 46-byte index map. The float owner comprises 176 code
bytes, a 52-byte thirteen-entry table and a 50-byte map. Both complete COMDATs
match these existing reviewed extents. No table/map or alignment is omitted.

Cold pinned VC9 normal-COFF replay has a current target/source/tool receipt and
zero differences across every byte of both extents. All 40 relocations are
replayed: seven canonical-master fields and fourteen local fields for the integer
owner; four canonical-master fields and fifteen local fields for the float
owner. Each local's actual COFF **symbol index**, defining section and value were
independently checked against the owning COMDAT and the fixed native destination.
Compiler `$LN` spellings repeat across functions; name-only lookup would select
the wrong definition. The manifest marks these scoped locals explicitly while
retaining every required offset, symbol and target. No field was freely rebound
to a different source offset to obtain a match.

The complete 617,173-byte raw text control-encoding scan finds one possible
interior branch encoding, starting at 423D1B. It is the second byte of the actual
FSUBP instruction at 423D1A, not a control instruction. Contiguous decoding from
that source owner's real entry confirms it. There is no decoded exterior
interior entry, and exhaustive raw whole-file pointer scanning finds none.
Original high-confidence boundary reviews and indeterminate origins are retained;
matching code does not establish authorship or original TU organization.

```bash
scripts/repo-python scripts/build-match-unit.py --unit secondary-actor-global-int-pointer --unit secondary-actor-global-float-pointer
scripts/repo-python scripts/compare-coff-function.py --unit secondary-actor-global-int-pointer
scripts/repo-python scripts/compare-coff-function.py --unit secondary-actor-global-float-pointer
```

Completed selected object/receipt families are removed after the local checkpoint.
The next package supplies the three geometry leaves and both complete value
readers. Those readers have deliberately different RNG, clock, conversion and
selected-actor fallback behavior; casting the float reader cannot reconstruct
the integer reader. The actual 4154C0 adapter and 4154D0 instruction dispatcher
remain required before the controller/state/creator/ending runtime gate.
