# Drawing execution — R03 B batches

R03 B follows the actual drawing graph established by R03 A2. B1 integrates
generated strips/fans and the six dispatcher primitive modes; B2 integrates
quad, billboard/projected, fogged and world families, the world-buffer services
and direct polyline consumption. Wider rendering resource/reset services remain
explicit follow-up obligations.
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
until review, then discard caches according to the artifact policy. Keep
remaining vector/aggregate/ABI questions for genuine caller and TU evidence;
exact strip/fan codegen alone does not settle them.

## B2 connects every dispatcher family and world-buffer lifetime

The driver now includes 58 actual provider sources. All twenty explicit drawing
dispatch modes execute owned lower providers, with SDK inputs controlled at the
external boundary. Modes 0/1/2/3 verify rounded/unrounded and adaptive geometry
through actual submission. Mode 0 retains the rounded half-pixel result; modes
2/4/6 retain the unrounded tested corners. Billboard projection consumes actual
camera/translation inputs and an SDK-provided projected center/right pair.

Mode 5 checks all three dirty-matrix rotation/multiply calls in order, aliasing
of output and left operand, flag clearing and published world translation. The
SDK supplies identity rotation markers. This is a call/dataflow check, not D3DX
numerical validation. The native transform helper does not write quad positions:
submission consumes the preexisting scratch corners. Enqueued RHW retains its
earlier value while the wrapper resets the four global RHW fields to one.
Do not insert a missing quad builder to make this protocol look more conventional.

Modes 6/7 execute real fog distance, channel conversion and submission. The
controlled distance-100 billboard example verifies partial-fog RGB and alpha;
the projected example reaches both partial and fully fogged vertices while
retaining primary alpha. Full billboard fog and out-of-depth projection reject
before enqueue. Existing narrow drivers retain additional rounding-mode, NaN,
reentrant camera/color and tint observations.

World modes 8/17 consume the actual initialized vertex buffer. The initializer
creates, locks, uploads all 80 bytes, unlocks and binds through SDK inputs. The
test checks 20-byte uploaded vertices, their distinct 24-byte global template,
the untouched template word and the constructor template's retained RHW. Actual
world state/drawing supplies matrix/texture setup and two-primitive strip draws;
mode 17 brackets drawing with real fog enable/disable. The actual release helper
clears the buffer and suppresses a repeated release. Initialization and release
are test-caller operations; this does not assert that the standalone release
helper is called by the native renderer destructor or production shutdown.

Direct polyline examples use the actual global renderer, state selection and
submission. They check two point/color copies, 20-byte buffer consumption,
equality rejection at the strict capacity sentinel and native unsigned
FFFFFFFF submission for an admitted zero count. No new count guard is added.

Both locking modes pass the full renderer/drawing source protocols with real
CRT/Win32 services and E_FAIL SDK methods that supply the expected outputs.
All owned drawing and buffer providers are actual maintained sources. This
passes the scoped dispatcher-family source gate; Stage, broader resources/device
recovery, full presentation, exact combined codegen and original/reconstructed
runtime remain separate obligations.

## B2 actual wrapper contexts

The four alternate contexts use the actual renderer lifecycle, callbacks,
dispatch, complete R02 VM and lower drawing providers. The existing dynamic
construction/camera probe retains genuine logical inputs. Shared square root
and angle providers keep their normal-TU profiles. Original independent wrapper
producers are unchanged.

| Wrapper | Candidate/native bytes | Candidate fields | Complete result |
| --- | --- | ---: | --- |
| Adaptive | 47/45 | 6 | Full-size rejection |
| Adaptive unrounded | 47/45 | 6 | Full-size rejection |
| Billboard | 33/33 | 2 | Cold exact, zero differences |
| Projected | 47/48 | 6 | Full-size rejection |

Every candidate is a complete primary-source PE/MAP/PDB contribution with all
bytes/fields decoded. Billboard now naturally preserves the native ESI VM,
stack renderer and RET4; both actual callee bindings and all code bytes replay
with zero differences. Its reviewed boundary/origin records are unchanged and
origin remains indeterminate. Only this alternate billboard unit becomes
canonical; the old 39-byte producer remains a frontier. Projected's former
independent 48-byte/seven-difference context is also retained, rather than
treating a smaller actual context as acceptance. The two adaptive extents do not
improve. No production source or comparison rule was changed for these results.

```bash
scripts/repo-python scripts/build-match-unit.py --unit draw-adaptive-animation-vm-execution-context --unit draw-adaptive-unrounded-animation-vm-execution-context --unit draw-billboard-animation-vm-execution-context --unit draw-projected-animation-vm-execution-context
scripts/repo-python scripts/compare-linked-function.py --unit draw-adaptive-animation-vm-execution-context
scripts/repo-python scripts/compare-linked-function.py --unit draw-adaptive-unrounded-animation-vm-execution-context
scripts/repo-python scripts/compare-linked-function.py --unit draw-billboard-animation-vm-execution-context
scripts/repo-python scripts/compare-linked-function.py --unit draw-projected-animation-vm-execution-context
```

Only billboard returns zero. The complete source driver is cold-built and run
after its bounded initial integration check. Continue R03 C1 with the flagged
render-target release/recreation, surface capture and baseline device-state
owners identified in the dependency register, then Stage acquisition/update/
culling/layer integration. Conditional timing/record obligations belong to
R05/R07 before R08's full frame closure.
