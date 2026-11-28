# Laser line initialization and preserving script binding

This package follows the exact base/line construction owners. It supplies actual
providers required by line initializer4287C0/758 before the real area split path.
Concrete family dispatch, canonical descriptor data and whole-product closure
remain independent obligations.

## Newly discovered sprite callback

4287C0 stores address428AC0 at first VM+4AC and owner this at VM+4B0. Actual
infinite initializer42AB80 uses the same callback address. Read-only Ghidra has
only a label at428AC0, not a function; the previous inventory therefore omitted
this genuine owner. The new candidate is the complete59-byte range through
428AFA:16 instructions, one internal conditional branch, a final RET, ten leading
and five following CC bytes. It overlaps neither the preceding initializer nor
the next428B00 owner. The ledgers add only this focused candidate; no maintained
row, source, exact match or origin classification was refreshed wholesale.

Native ECX is the actual VM and EDX is the incoming sprite index. These are the
two real inputs already consumed by the interpreter's spriteSelector callback
type; no artificial register parameter was introduced. The callback reads its
owner pointer from VM+4B0 and signed words descriptor/variant at owner+450/+452.

The table at4AF280 has an observed0D0h row: one script index followed by17 triples
of sprite indices. If the first mapping is negative, the callback returns its
incoming index unchanged without using the variant. Otherwise it selects
`row.sprites[variant][input]`. Native arithmetic uses input+3*variant. There is
no invented range clamp, fallback on a later negative entry, or unsigned word
reinterpretation. The full canonical row count/data owner remains unclosed;
the source declaration and synthetic input rows do not supply that native data.

`LaserLineSprite.cpp` is cold normal-COFF exact59 with both table DIR32 fields
and their genuine+4 addends. A flattened51-element view produced52 bytes with
one pointer reference; the meaningful17-by-3 view reproduces the full native
indexing and both references. Native boundary, actual address uses, interpreter
callback ABI, origin and full raw interior-reference review found no interior
entry candidate. Original authorship and production TU remain indeterminate.

## Actual preserving binding at454EE0

`BindSceneAnimationScriptPreservingVm` supplies the complete185-byte owner.
Its private native inputs are ECX file, EAX VM and EDX script; RET has no stack
cleanup. Natural public source and a real three-input caller recover that ABI
without fake declarations. Both script/busy branches are retained.

On success it preserves the VM rather than calling Reset: set scriptId and low
16-bit fileId, clear flags0C00h, store the actual file, capture one script pointer
for both start/instruction, reset its real timer to frame-1, clear flags bit0,
execute the actual interpreter and then increment the actual renderer's+0A0
counter. The renderer is loaded after execution, not cached across a callback.
Uninitialized timers bind the canonical scale and preserve upper flag bits;
initialized timers retain their scale pointer. If the script entry is null or
the file is busy, it clears the entire4B4h VM without execution/count increment.
This failure behavior is not Reset's nonzero defaults.

The full cold185-byte primary PE/MAP/PDB owner matches with every byte and all
four fields: time scale, actual interpreter, renderer and memset. Two separate
script-pointer assignments initially produced194 bytes because the compiler
reloaded the file table across VM writes. The native captures one value, so the
natural chained assignment fixes both ordering and full codegen. Ordinary COFF
with public stack inputs was213 bytes; these size diagnostics grant no exactness.
Full native entry/RET/adjacency, six actual callers and raw interior scans were
reviewed. No interior candidate was found; origin stays indeterminate.

The actual ANM/VC9 real-CRT driver passes both timer initialization branches,
preserved ID/layer/scales/position/flags/opaque values and selector owner, actual
script arithmetic and sprite binding through the real selector, low16 fileId,
halt state and renderer count. It also passes a negative first mapping's identity
branch and complete4B4h clearing for both null script and busy file. Descriptor
rows and owner fields are explicitly synthetic inputs; these examples do not
supply canonical table data, native family construction or original/rebuilt
runtime equivalence. No owned game function is replaced.

## Initializer contract still to supply

4287C0 copies the complete1E8h input to object+454 before resetting either VM.
Observed input offsets are position+0, angle+C, length+14, value+1C, speed+20,
signed descriptor/variant+24/+26, offset distance+28, sound+1E0 and an opaque
final word+1E4. Unreviewed bytes remain part of the copy. It writes state2 and
unknown+10=0, snapshots descriptor/variant to base+450/+452, then prepares the
first VM with the preserving binding so its selector/owner fields survive.

The first script comes from the descriptor row. The second script is signed
variant+35h through the existing reset-capable BindScript. Each binding first
executes its script, then the initializer invokes any actual event callback with2,
writes event2 and executes again before applying the observed flag masks.
Protection time becomes30; optional positioned sound uses x=0;
the two other timers reset to frame-1. It copies position, optionally offsets
x/y using the actual polar primitive when offset distance !=0, stores the motion
inputs, chooses0.01f for positive length and zero otherwise, and computes velocity
with the actual angle/speed pair. The native method returns zero with RET4.
Complete source/codegen and the live concrete split path remain open.

```bash
scripts/repo-python scripts/build-match-unit.py --unit select-laser-line-sprite --unit bind-scene-animation-script-preserving-vm
scripts/repo-python scripts/compare-coff-function.py --unit select-laser-line-sprite
scripts/repo-python scripts/compare-linked-function.py --unit bind-scene-animation-script-preserving-vm
scripts/repo-python scripts/test-animation-vm-execution.py
```
