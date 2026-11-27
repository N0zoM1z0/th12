# Drawing execution — R03 B batches

R03 B follows the actual drawing graph established by R03 A2. B1 integrates
generated strips/fans and the six dispatcher primitive modes; B2 follows with
quad, billboard/projected, fogged and world families. Direct polyline consumers
and rendering resource/reset services remain explicit follow-up obligations.
This split does not close all rendering, Stage, presentation or product/runtime
dependencies merely because individual source examples pass.

## B1 packed alpha and complete strip codegen

The native strip checks active bit 1, visible bit 2, then byte `VM+3BF` before
touching its sprite, state or device. The maintained `AnimationDrawVmView`
already exposes that byte as `color.bytes.alpha`; no new layout or ABI is needed.
Separate gates and this packed byte access replace the former word-shift test.
The behavior is unchanged, while VC9 now produces the native shared early return
and byte comparison naturally.

The selected cold build retains the complete actual fogged/projected/world/
primitive/Stage-layer diagnostic caller graph. All four owners of the changed
primary source are compared, without rebuilding unrelated historical units.

| Owner | Candidate/native bytes | Candidate fields | Complete result |
| --- | --- | ---: | --- |
| Vertex strip | 294/294 | 11 | Cold exact, zero differences |
| Vertex fan | 246/246 | 10 | Existing exact retained, zero differences |
| Drawing dispatcher | 1396/1264 | 57 | Full-size rejection, unchanged frontier |
| Position composition | 91/115 | 0 | Full-size rejection, unchanged frontier |

Strip acceptance covers the complete primary-source PE/MAP/PDB contribution,
every decoded linked operand, fixed local destinations, original callee/global
bindings and current cold producer provenance. Previously reviewed boundary and
origin records remain intact; origin is still indeterminate. The native ECX
renderer/EAX VM/stack vertices-count/RET8 interface emerges from the ordinary
logical C++ declarations and caller graph. No register-forcing declaration,
byte payload, padding or comparator change is involved.

## B1 actual provider execution

The renderer integration driver now calls the actual dispatcher with its live
factory-created VM. Modes 9/12/13 submit generated triangle strips, and mode 11
submits a fan. Real state selection, texture/cache behavior and DrawPrimitiveUP
inputs are observed at the synthetic SDK boundary. All six generated vertices,
their count/stride and their pointer are checked. Transparent primary color
rejects strip submission but still permits the fan; missing active/visible bits
reject before device calls. The existing narrow driver retains distinct-global,
reentrant device and wrapped-count observations.

Modes 14/18/19/20/15/16 run actual position composition, parent scale/translation,
world state, rectangle/circle/polar owners, flush and SDK submission. Assertions
check buffer consumption, primitive kinds/counts, 20-byte vertex layout, colors,
inherited coordinates and the two-pass outline's expanded half-alpha geometry.
The transparent solid-rectangle example confirms that these primitive dispatch
paths do not inherit the textured primary-alpha gate. Default modes 10/21/31
return zero without submission. Both real Win32 locking modes repeat the
protocol. Device HRESULTs are E_FAIL and retain the native ignored-result flow.

No owned drawing, geometry, world-state, flush or primitive provider is replaced
in this integration. Device/SDK methods remain input fixtures; the test is source
evidence rather than original-game graphics or runtime equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit draw-scene-animation-vertex-strip --unit draw-scene-animation-vertex-fan --unit draw-scene-animation-vm --unit get-scene-animation-position
scripts/repo-python scripts/compare-linked-function.py --unit draw-scene-animation-vertex-strip
scripts/repo-python scripts/compare-linked-function.py --unit draw-scene-animation-vertex-fan
scripts/repo-python scripts/compare-linked-function.py --unit draw-scene-animation-vm
scripts/repo-python scripts/compare-linked-function.py --unit get-scene-animation-position
scripts/repo-python scripts/test-renderer-execution-integration.py
```

The two frontier comparisons return nonzero. Preserve the complete families
until review, then discard caches according to the artifact policy. B2 must
connect actual quad/projected/fogged/world providers before advancing the scoped
drawing source gate. Keep remaining vector/aggregate/ABI questions for genuine
caller and TU evidence; exact strip/fan codegen alone does not settle them.
