# Generated animation storage and polar owners — R01 C

This package supplies both distinct polar owners, the generated-storage creator,
and its update/draw callbacks. Source is in `GeneratedAnimation.cpp`,
`AnimationVmPolar.cpp` and `GeneratedAnimationPolar.cpp`, with physical views in
`GeneratedAnimation.hpp`. Original names, nominal classes and authorship remain
indeterminate. The newly tracked draw callback is registered and reviewed before
its comparisons; no analyzer definition or original target byte is changed.

## Ownership and storage

| Native owner | Complete extent | Native interface |
| --- | --- | --- |
| AnimationVmPolarPair::SetPolar | `004594B0..004594CD`, 30 bytes | ECX pair; stack angle/radius; RET8; EAX pair address |
| GeneratedAnimationPolarPair::SetPolar | `0045DF50..0045DF6D`, 30 bytes | Same interface, distinct owner |
| CreateGeneratedAnimation | `0045D9A0..0045DCC4`, 805 bytes | EBX VM; EAX zero; RET |
| GeneratedAnimationVmView::UpdateGeneratedVertices | `0045DCD0..0045DF25`, 598 bytes | ECX VM; EAX zero; RET |
| GeneratedAnimationVmView::DrawGeneratedVertices | `0045DF30..0045DF49`, 26 bytes | ECX VM; EAX zero; RET |

The update extent includes its six-byte internal alignment instruction. The new
26-byte draw owner has nine instructions, one external call and a renderer
address field. Its sole incoming mapped reference is the creator's callback
publication at `0045D9E7`. There are no external interior references. Ten INT3
bytes after the update and six before the following polar member separate the
neighbors. Origin remains indeterminate despite supported behavior and storage.

The VM projection retains color +3BC, position +424, offset +430, generated
pointer +478 and update/draw slots +488/+48C. Partial single-inheritance member
callback representations are four bytes under the pinned i386 compiler and are
asserted. They implement the observed thiscall machine boundary without changing
the complete allocation or unrelated callback fields in `SceneAnimationVmView`.

Generated allocation is `4B0h` bytes. Thirty-three 28-byte vertices occupy
`000..39B`; radii start at +3A0, per-frame radius changes at +424, and the two
sampled texture-drift values at +4A4/+4A8. The views preserve intervening/trailing
storage; only 31 radius/change pairs are initialized and updated. Center is
vertex 0, ring vertices are 1..31, and vertex 32 closes the ring after update.
The fan callback forwards all 33 vertices to the existing draw service.

## Creator and update contracts

Creation frees a previous allocation and clears its pointer before allocating
`4B0h` with the real malloc provider. It stores the new pointer and both callback
addresses before drawing random values. There is no native allocation-failure
guard or blanket initialization of the block. The source retains this ordering.
The VM calls the creator at `00456E2B`; the earlier R00 example address `456E29`
was corrected when checking the actual instruction boundary.

All random draws use the existing secondary state `g_TextRandomState` at
`004CE568`, through real `RandomNext32` at `00464440`. Creation consumes 65
32-bit draws: two texture drifts, an initial radius-change value, then two per
ring point. Existing RNG source performs two generator steps per 32-bit draw.
The signed-unit float is rounded before its scale multiplication; radii also
round the product before adding 80. Constant widths and promoted float values
are retained, including pi, the 31-point angular step and the 1/120, 1/15 and
1/30 float scales. This is not a substitution of mathematical pi or unrounded
rational constants.

Creation installs center position from position+offset, RHW=1 and UV=.5. Each
ring vertex receives RHW=1, polar UV plus .5, Z=0, a sampled radius near 80 and
the current bounded radius change. The change then receives another random
increment and is clamped before the next point. Position+offset is reloaded
and added after the polar position call. Extra offset +43C is not part of this
owner's position calculation. Angle wraps once at pi before each creator point.
Color words and closing vertex 32 are not initialized by this creator.

Update writes center position, advances its U/V and sets center color. Both U
and V use the +4A4 drift; +4A8 is sampled during creation but not used by this
update. Whenever the just-updated coordinate is negative, all 33 vertices gain
1 on that coordinate, including previously processed vertices and the center.
There is no upper-bound wrapping or general modulo, and a later ring point can
cause another whole-buffer shift. Each ring color copies VM color then clears
its alpha byte. Radius advances before polar positioning. The polar operation
replaces X/Y but leaves Z, to which the current position Z is added again; the
native Z accumulation is retained. Update finishes by copying all seven words
of vertex 1 to vertex 32, and returns zero. Its angle step has no creator wrap.

Draw loads current `g_RenderBatch`, forwards VM/generated vertices/count 33 to
`DrawSceneAnimationVertexFan` at `0045C800`, ignores that result and returns zero.
The provider remains a separately tracked source frontier, not a fixture in the
native comparison graph.

## Native polar implementation and producer hypotheses

A natural cos/sin candidate emitted two CRT calls in 34 bytes instead of the
native 30-byte FSINCOS owner. This agrees with the earlier independent polar
frontiers documented for scripts and primitives; no compiler-flag sweep was
repeated. The native save/reload of this around a single x87 pair operation is
consistent with MSVC inline assembly. A bounded private hardware-primitive
experiment reproduced the complete 30-byte body, including compiler-generated
receiver storage and RET8.

The retained Windows i386 source expresses that hardware operation using MSVC
inline x87: load the angle, compute sine/cosine together, multiply each extended
result by radius and store the two floats. It adds no byte arrays, padding,
synthetic returns or fake ABI parameters. The compiler supplies the receiver
save/reload and frame handling. This preserves the actual single hardware
reduction rather than assuming separate CRT trigonometry has identical behavior
for every input. These source identities remain reconstruction hypotheses;
byte equality does not establish original class names or authorship. Portability
of this primitive belongs to R11 after the native runtime baseline.

## Validation and continuation

| Unit | Complete candidate/native bytes | Result |
| --- | --- | --- |
| animation-vm-polar-pair | 30/30 | Exact, zero external fields |
| generated-animation-polar-pair | 30/30 | Exact, zero external fields |
| create-generated-animation | 775/805 | Frontier; full decoder covers 41 candidate versus 46 native fields |
| update-generated-animation-vertices | 604/598 | Frontier; complete decoder covers all three candidate fields |
| draw-generated-animation-vertices | 29/26 | Frontier; complete decoder covers both candidate fields |

Both polar owners pass target-bound cold primary PE/MAP/PDB zero-difference
comparison. The creator retains ESI VM and a 24h local frame instead of native
EBX VM and 28h; shared RNG reloads and scheduling differ. Update keeps VM in ESI
instead of EDX and prepares closure addresses again instead of retaining native
vertex pointers. Draw's real sourced provider chooses ESI renderer/EDI VM, which
adds saves and moves versus native EAX VM/stack renderer. The three length
mismatches are rejected before exact replay and earn no exact credit.

R01 C passes its source dependency gate with supported native behavior, data,
callees and interfaces. Only the two polar owners pass exact acceptance. Add the
actual complete VM caller context in R02 B as the next bounded experiment for
creation/update; use actual fan-provider callers and TU evidence in R03 for draw.
Retain independent contexts and unresolved questions for R09 convergence. The
hardware primitive is a concrete lead for other already sourced polar owners
when their own packages become active; no unrelated cohort was rebuilt here.

All five units have explicit native extents and complete native-field manifests.
The selected contexts include actual RNG and fan-draw source, with separate
primary-source contexts for the two polar owners. Every comparison checks a
complete PDB contribution; mismatched lengths never receive a truncated replay.
Full candidate decodes account for their complete fields when exact replay
rejects ownership size. Diagnostic address-anchor executables are not run.

The real-CRT source driver uses actual allocation/free, RNG, creation, update
and both polar bodies. A fixture replaces only the fan-draw service to assert
forwarded arguments and ignored status. It checks replacement allocation, RNG
consumption, callback publication, radius/change bounds, whole-buffer UV shifts,
no upper wrapping, native Z accumulation, alpha clearing and complete ring
closure. The test initializes the synthetic closing vertex before exercising
whole-buffer shifts; it does not change the creator's unwritten storage. This
is a source protocol test, not original/reconstructed game equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit create-generated-animation --unit update-generated-animation-vertices --unit draw-generated-animation-vertices --unit animation-vm-polar-pair --unit generated-animation-polar-pair
scripts/repo-python scripts/compare-linked-function.py --unit create-generated-animation
scripts/repo-python scripts/compare-linked-function.py --unit update-generated-animation-vertices
scripts/repo-python scripts/compare-linked-function.py --unit draw-generated-animation-vertices
scripts/repo-python scripts/compare-linked-function.py --unit animation-vm-polar-pair
scripts/repo-python scripts/compare-linked-function.py --unit generated-animation-polar-pair
scripts/repo-python scripts/test-generated-animation.py
```

The next package is R02 A's four argument/destination helpers. R02 B supplies the
actual full VM context for retained helper frontiers. Existing drawing-provider
ABI/TU questions remain assigned to R03/R09; other historical exact producers
are not enlarged or replayed solely because this package calls a shared service.

R02 B's [actual VM contexts](ANIMATION_VM_EXECUTION.md#actual-helper-caller-context-replays)
now give a complete 803/805-byte creator with 46 candidate fields, versus the
independent 775-byte/41-field context. Full instruction review still finds EDI
VM/38h local frame versus native EBX/28h and different center-position capture
lowering. Update/draw remain 604/598 and 29/26, with all 3/2 candidate fields.
All three fail strict complete acceptance. These retained contexts inform R03
rendering callers and R09 convergence; neither size nor field-count agreement
grants partial exact credit.

### Retain one position snapshot across generated creation

The creator uses the same three float homes for the center snapshot and
for the position sampled after each polar call. Write into the local
snapshot directly rather than assigning a second returned vector in the
loop. The update path can use the same capture helper without changing its
complete emitted body.

The current cold interpreter graph reproduces the retained-object result:
the creator remains **803/805** with all 46 roles, its local frame shrinks
from 38h to the native 28h, and role-bound differences drop from 600 to 589. The VM
receiver still uses EDI rather than EBX, and the snapshot has an 8-byte
stack-home displacement. The complete interpreter and both generated
callbacks are byte-identical to the previous selected graph in the
retained-object comparison, and the cold run reproduces all four complete
contributions. The VC9/CRT generated-animation fixture passes. Seven
selected accepted units also pass cold replay: both polar pairs, the VM
alpha tween, float reader and billboard draw contexts, the primary stage
transition and replay session creation. The creator is not exact.

Ordered center stores, a raw-copy control, explicit loop cursors and
member-call controls do not recover the missing layout. In
particular, the cursor controls preserve every role but grow the creator
to 829 bytes. Keep the original indexed loop.
