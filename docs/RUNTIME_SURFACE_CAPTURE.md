# Runtime surface capture — R03 C1 source gate

`CaptureRuntimeSurfaces` supplies the complete `431630..4316F1` native owner.
Target-attested read-only review covers all 194 bytes, zero external interior
entries, following CC padding and all three calls to the actual file BindScript
owner at 454D10. Five native callers are retained as later context obligations:
42EEA0, 44F560, 4501E0, 450580 and 450720. Names and original nominal types,
authorship, return declaration and production TU remain indeterminate.

The new receiver projection aliases existing MainRuntime storage: device +8,
surface cells +1AC/+1B0/+1B4, VM pointers +1BC/+1C0/+1C4, three 118-byte cameras
at +204 and file pointer +588. It does not add a second runtime root or alter
existing projections/independent producers.

## Capture and script order

A nonnull primary surface skips the entire owner, even if the other surfaces
are null. Otherwise the current file's texture row two receives
GetSurfaceLevel(0,&primary). The current file and primary-VM pointer are then
reloaded for actual script 81 binding/execution. After that call, a still-null
primary surface copies all 118 bytes from camera zero to camera two.

The current file's texture row three next receives GetSurfaceLevel for the
secondary cell. Fresh file and VM loads bind secondary script 82, then overlay
script 81. Finally the captured receiver's current device receives
GetBackBuffer(0,0,MONO,&backBuffer). This uses the receiver field, not an unrelated
global device cell. Every SDK HRESULT is ignored. No null-file/texture guard or
secondary-failure fallback is introduced.

File, VM and device values stay live across the external calls. A first surface
callback can replace the file and primary VM used for script 81, change camera
zero before fallback copying and replace the receiver device. A second callback
can choose a third file and another secondary VM for the following bindings.
The source preserves each of these reload points.

## Complete cold frontier

The cold producer links the actual R02 binding/interpreter graph and its 44
owned lower providers, plus an independent dynamic receiver probe. The complete
primary-source PE/MAP/PDB contribution is 198 bytes versus native 194, and all
three candidate fields are decoded. Strict complete-size acceptance rejects it;
no prefix or masked result receives exact credit.

The candidate uses a stack receiver/RET4 instead of native EAX/RET. It also saves
EDI only around the camera copy, whereas native saves it for the whole owner.
All three native call sites require BindScript's real file/VM/script protocol.
Keep this natural source declaration; the five actual callers above provide
meaningful future private-ABI context. No fake register convention, unused
argument, forced save, manufactured return or comparator exception is added.
The [ordinary binder](SCENE_ANIMATION_FACTORY.md#match-both-binders-through-the-actual-capture-caller)
now compares exact through the real normal-COFF surface-capture caller.
That callee match does not establish exactness for this capture owner.

## Actual source integration

The real-CRT driver uses 48 owned provider sources. Actual scripts 81/82 perform
reference assignments through the complete VM; file IDs, script IDs and written
markers prove execution occurred. No binding/interpreter fixture is used.
Examples cover primary-surface success, primary-null camera fallback, the
nonnull-primary early skip, live file/VM/device replacement, full camera bytes
and a receiver distinct from the global runtime. SDK methods return E_FAIL with
controlled output pointers, preserving the unchecked native protocol.

The same driver connects actual render-target release/recreation, baseline
pipeline state, surface capture/binding/execution and runtime-surface release.
It checks render-target outputs/pixel size, all 34 baseline calls, three actual
script executions and surface release/clear/repeated-call suppression. This is
a bounded source protocol, not evidence that the complete native reset/frame
caller has been reconstructed or that original-game runtime is equivalent.

```bash
scripts/repo-python scripts/build-match-unit.py --unit capture-runtime-surfaces
scripts/repo-python scripts/compare-linked-function.py --unit capture-runtime-surfaces
scripts/repo-python scripts/test-runtime-surface-capture.py
```

The strict comparison returns nonzero. C1's scoped resource/pipeline/capture
source gate passes; exact combined codegen, full device reset/presentation,
native-product and runtime gates remain open. Next prepare Stage execution's
actual missing dependencies before integrating its update/draw/lifecycle graph.


## Meaningful receiver-member exclusion

A bounded natural RuntimeSurfaceCaptureView::CaptureSurfaces member with the
legacy entry forwarding inline leaves the complete primary198/native194,
all3 fields and181 full differing/extra positions including4 extra. Receiver
is still stack/RET4; EDI remains saved only around the camera copy. Both
actual support providers and the independent dynamic receiver were retained.
The real startup context also remains update83/all6/full50 and draw99/109/all4/
full89, while startup238/all10 and both10-byte/one-field callbacks still pass
complete strict comparison. This does not recover native EAX input or early
register saves. The trial was discarded; source/header/recipe bytes are restored
to the preceding free-function checkpoint. Do not repeat that member spelling
alone. Read-only attested review reconfirmed the full194-byte owner, three fixed
script destinations, five real EAX/global-runtime caller windows, no analyzer
interior reference and14 following INT3 bytes. Source examples were not rerun
for the discarded spelling; no changed capture source is retained.
