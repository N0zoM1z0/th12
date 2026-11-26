# Stage mesh construction and VM rows

This batch reconstructs three complete native owners using the maintained TH11
mesh source as a structural reference and independent TH12 code evidence.

| Owner | Native extent | Interface |
| --- | --- | --- |
| `StageMeshVmCallback` | `40FF00..40FF0F`, 16 bytes | ECX VM, EAX zero, RET |
| `ConstructStageScriptMesh` | `40FF10..41001A`, 267 bytes | ESI receiver, EAX rows, stack columns, EAX this, RET4 |
| `CreateStageMeshRow` | `4314D0..43157A`, 171 bytes | EDI columns, EBX hidden ID output, EAX output, RET |

The callback was missing from the initial analyzer function inventory. Its
constructor address use at `40FFE4`, complete six-instruction body, preceding
padding and following constructor entry establish an independent owner; it
was added to all function/boundary/origin ledgers without changing the analyzer.
The constructor has 94 instructions, of which 93 are reachable. The three-byte
skipped LEA at `40FF9D` remains part of its full extent. All 57 row instructions
are reachable. There are no external interior entries; callers of `40FF10`
remain ordinary entries when the callback and constructor are reviewed
separately. Origins and original nominal types remain indeterminate.

`StageMeshRuntimeView` projects the existing main runtime: enabled word at
`1AC`, animation-file pointer at `588`. Disabled construction zeros all six
mesh fields and returns without allocation. Enabled construction stores rows
and columns, allocates both ID/pointer arrays with the observed expression
`rows * 4 - 1`, then allocates `rows * columns` 28-byte vertices and twelve-byte
positions. The unusual allocation expression is preserved, not replaced with
`(rows - 1) * 4`. The constructor creates `rows - 1` row VMs, obtains them through
the existing renderer lookup, stores callback/mesh references and clears flag
bits `E0`. There is no third flags input in TH12.

The independent VM projection names point count at `3FC`, generated vertices
at `478`, flags at `47C`, draw callback at `48C` and mesh at `498`. It does not
change the existing complete `4B4` VM allocation. The callback's sole logical
input is the VM in ECX; its natural one-argument fastcall declaration adds no
unused register argument. It republishes the whole mesh using the existing
`PublishStageMesh` source and returns zero. Thus drawing one row can refresh
every adjacent-row strip belonging to that mesh.

Row creation calls the maintained VM factory with the runtime file, script
`51`, layer `1C`, null position and zero flags. Lookup uses the existing global
renderer. It allocates `columns * 2` render vertices. For columns greater than
two, flags become `(flags & F67FFFFF) | 06000000`, point count becomes columns,
and all `2 * columns` vertices receive Z zero, RHW one and color all ones.
Other vertex fields are untouched until publication. For columns at most two,
flags are ANDed with `F07FFFFF`, point count remains unchanged, and the vertex
initialization loop is skipped. The native clears a missing ID but continues
using its VM pointer; no new fallback or allocation-failure behavior is added.

TH11's allocation shape and factory/lookup/publication structure are reusable;
its VM offsets, row layer, constructor flags input and flag masks are not.
TH12's script interpreter already uses `17 x 7` or `17 x 17` dimensions.
The interpreter and Stage update diagnostic graphs now include the actual
constructor, row creation, publication, lookup and VM factory bodies, replacing
those service anchors in the selected contexts. These diagnostic PE images
remain non-runnable address-binding harnesses.

The three native manifests contain one, nine and five linked fields, including
the callback address store. Full cold PDB-owned comparisons and exhaustive
candidate fields are retained privately alongside the two changed caller
contexts. Matching source presence, dimensions or function sizes alone grants
no exact credit.

| Current owner | Candidate / native bytes | Result |
| --- | --- | --- |
| Draw callback | 16 / 16 | Exact, zero differences, one complete linked field |
| Constructor | 231 / 267 | Complete-size rejection; eight candidate fields versus nine native |
| Row creation | 153 / 171 | Complete-size rejection; four candidate fields versus five native |
| Interpreter with actual mesh graph | 3088 / 3120 | Complete-size rejection, 92 candidate fields |
| Stage update with actual mesh graph | 1840 / 1742 | Complete-size rejection, 54 candidate fields |

The constructor retains its natural ESI receiver, but current code takes rows
on the stack and columns in EAX, reversing the native private placement.
Current lookup calls specialize away the renderer input/global load; the row's
VM factory call also specializes away constant script/layer/position/flags.
The original generic service interfaces remain concrete calling-context leads.
Preserve genuine independent service inputs when exploring the original TU;
do not invent unused parameters to force a register. The interpreter still has
an A8 local allocation versus native A0. Callback acceptance uses its complete
primary-TU PE/MAP/PDB owner, current cold receipts and actual maintained mesh
publisher binding; the other owners receive no exact credit.

`scripts/repo-python scripts/test-stage-mesh-construction.py` builds an owned,
real CRT-linked VC9 i386 executable. It exercises small/large rows, disabled and
single-row meshes, callback publication across multiple strips, mesh reset,
real binding-block destruction, and script-driven replacement from `17 x 7`
to `17 x 17`. The interpreter, constructor, row helper, timer/tweens, angle
math, VM factory/reset/binding/list publication/lookup and binding destructor
are maintained sources. Only production VM-pool allocation and ANM execution
are explicit service fixtures. These checks do not establish allocation-failure
safety, original-game runtime equivalence or complete renderer/VM ownership.
