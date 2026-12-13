# Stage drawing, cameras and layer traversal

TH11's StageDrawing, PerspectiveCamera and layer traversal supplied structural
references for six independently reviewed TH12 owners. TH12 uses different
renderer/Stage offsets, consumes the primary tint alpha, uses animation layers
26/27 in the overlay and requests a transition with six words, ending in draw
priority eleven. R03 C2 corrected the earlier incomplete five-word declaration.

| Entry | Owner | Native bytes | Candidate bytes | Result |
| --- | --- | ---: | ---: | --- |
| 004036F0 | DrawStageSceneStorage | 1133 | 1134 | frontier; six-word transition corrected |
| 00403B60 | DrawStageSceneOverlay | 854 | 854 | exact |
| 00406550 | SelectRuntimeCamera | 62 | 70 | frontier |
| 00430A70 | ApplyStagePerspectiveCamera | 361 | 361 | frontier: fifteen differences |
| 004611D0 | DrawSceneAnimationLayer | 126 | 125 | frontier |
| 00464A20 | AddStageTimerOffset | 96 | 96 | exact |

All six complete native extents have contiguous instruction/CFG coverage with
no external interior references or inline tables. Every decoded instruction is
reachable. Following padding is excluded. Original authorship, names, nominal
classes and production translation units remain indeterminate. Source presence
does not imply exact codegen, complete product linkage or runtime equivalence.

## Physical views and camera behavior

The existing Stage storage/header stays unchanged. Separate projections name
draw count/tint/accent at Stage +2770/+2774/+2778, the 0x118-byte camera at +360C
and renderer tint/enabled at +88ED4C/+88ED50. Three runtime cameras begin at +204,
with active pointer/index at +54C/+550 and fog cache at +990. All project the
existing MainRuntime and renderer cells; none introduces duplicate storage.

The perspective camera retains the established CameraView matrix/viewport
layout. Its first 0x4C bytes hold position, target offset, up, direction, right,
eye offset and field of view. Fog start/end/color are +FC/+100/+114, while the
update vector occupies +F0. Perspective application conditionally flushes,
computes at/eye relative to position, builds both D3DX matrices with near/far
30/1800 and sets VIEW before PROJECTION. It then normalizes target-offset cross
up into right, and reloads the renderer before publishing camera offsets.

Runtime camera selection uses `runtime + 0x204 + index * 0x118`, publishes the
active pointer, applies the existing ordinary camera owner, sets its viewport
and only then stores the index. Stage drawing explicitly applies the perspective
owner after the temporary ordinary-camera embedded-VM pass. Neither selector
nor layer drawing invents an index guard.

## Primary and overlay ordering

Flag 8 returns one immediately. Flag 4 with timer current at least 60 skips the
initial camera/state setup. Otherwise both entries preserve runtime camera
offsets in the Stage camera, copy all 0x118 bytes back, apply perspective and set
the active viewport/index. Every render-state setter is preceded by a flush;
fog enable also consults and updates its physical cache.

Primary drawing sets depth writes, LESSEQUAL and the three fog parameters, then
clears the viewport. Flag 4 and reset counter below 34 select black; other
cases select fog color. Flag 4 with timer below 30 requests `(3,30,0,0,0,11)`, sets
flag 1 and calls the real current-frame timer setter with one. At 30 or above,
it clears tint alpha and flag 1.

A nonzero tint alpha enables the renderer tint, copies the complete color and
immediately clears Stage tint alpha. Draw offset is zeroed. Flag 1 opens the
Stage layers 0..7. The embedded eight-VM pass additionally requires the first
VM's sprite to be nonnull; later VMs alone cannot open it. Only individual
nonnull sprites draw. Fog is disabled for this pass, then depth writes and the
perspective camera are restored. After Stage layers, the renderer is reloaded
and a nonzero draw count increments. Tint resets to 80808080/disabled, or
FF404040/enabled for accent. Depth writes end disabled with ALWAYS depth test.

Overlay setup disables fog/depth writes, draws animation layer 26 under ALWAYS,
then layer 27 under LESSEQUAL, repeats LESSEQUAL and sets fog parameters.
Its flag-1 path draws Stage layers 8..11 under fog. It restores tint before
decrementing a positive timer by -1 through the real offset owner. Completion
briefly writes alpha FF, sets flag 8 when flag 2 was set, clears flags 2/4 and
then writes tint 00FFFFFF. Preserve that final overwrite. Depth writes, depth
test and fog finish disabled/ALWAYS/disabled in the native order.

## Timer arithmetic and callback traversal

Timer offset first stores current into previous. Scale strictly between the
native promoted 0.99f and 1.01f bounds uses the amount directly; other values
multiply and round amount to float first. Fraction accumulation rounds to float
before truncation toward zero into current. Flags, scale and lazy initialization
are untouched.

Layer traversal uses the real embedded head's +1C link, critical section 9 and
depth byte 9. A VM already marked 10000000 is skipped. Otherwise optional +48C
draw callback runs before the drawing service, and a callback that marks its
own VM does not suppress that current draw. The next pointer is read after
both calls, so mutations can skip or replace following VMs. The renderer
receiver remains captured. MainRuntime flag 8000 is reloaded before unlock;
clearing it during a callback leaves the lock/depth held, matching native.

## Exact timer offset at `00464A20`

Publish the rounded fraction before converting it to the integer frame.
Read the live fraction first in the near-unit path; in the scaled path,
round the product through the incoming amount's float home before adding
the previous fraction. Both paths convert a fresh read of the stored
fraction. This gives the native ESI timer, stack amount and `RET 4`.
A reload-only control gets the full 96-byte extent but commutes the first
x87 addition. A qualified store in both paths folds the separate returns.

Cold `add-stage-timer-offset` in the Stage drawing graph matches the
complete 96-byte PE/MAP/PDB contribution: both bound constants and both
`__ftol2_sse` calls replay with zero differences. The real-CRT Stage fixture
checks both strict near-unit endpoints, addition at `2^24`, and scaled
cancellation that would differ without the intermediate float rounding.
Separate support audits bind the same four fields and match all 96 bytes
inside the cold animation VM, actor state, and retained interpreter graphs.
Those enclosing owners still fail their complete-extent checks. All 13
previously exact source-dependent units passed targeted cold replay.

## Compiler and source examples

All fourteen affected units have complete cold reports and current input/tool/
producer receipts. The existing Stage constructor, creator and two seven-byte
callbacks retain exact comparison. Only the overlay's full zero-difference
owner enters the exact ledger. The unchanged Stage storage header does not
require replay of the wider scene-VM or historical camera/timer cohorts.

After R03 C2's required sixth argument, the primary drawing entry retains a
1134/1133 complete-owner rejection with all 80 candidate fields decoded. Camera
selection is 70/62. Perspective owns all 361 bytes and replays every native field,
but fifteen bytes differ because VC9 commutes x87 addition/multiplication
operands. Their floating-point and instruction-order differences are not waived.
Layer traversal remains 125/126. The earlier timer-offset comparison was
106/96: it kept the private timer ABI but forwarded a stack temporary instead
of reloading the fraction from the timer after storing it.

The exact [actor camera selector](ACTOR_INSTRUCTIONS.md) uses the real
variable-renderer flush graph. In that context, capturing `g_RenderBatch`
once before the conditional flush and leaving the post-transform reload
separate reduces the perspective draft to four differences at `+0x10B..+0x10E`
with all 12 fields bound. The remaining Y cross-product term loads the two
multiply operands in the opposite order. Simple commutation, double
intermediates and a scalar helper did not close it. The perspective draft
is not retained or accepted.

The initial overlay inherited TH11's animation layers 25/26; complete comparison
exposed the TH12 immediates 26/27 and the source/test fixtures were corrected.
Direct component assignment of the camera cross product initially produced
337 bytes. The native temporary vector stores followed by aggregate copying
support TH11's natural CameraCross helper; retaining it restores the complete
361-byte extent without inert padding. Overlay camera copy uses ordinary
member expressions, preserving the native store base and full zero difference.
A private compound-assignment timer spelling did not change its normal-COFF
size and was not retained. No artificial ABI argument or forced register was
introduced.

The producer includes actual Stage callbacks, both camera owners, batch flush,
fog disable, timer/easing and the six reviewed owners. An ordinary independent
producer retains dynamic camera indices, layers and timer amounts. Stage-layer drawing now has its own source and comparison in
[STAGE_OBJECTS.md](STAGE_OBJECTS.md). VM drawing and transition creation remain
external service interfaces with open implementations. Address-anchor comparison
images are never executed.

`scripts/test-stage-drawing.py` runs maintained Stage drawing, perspective and
ordinary cameras, fog disable, layer traversal, timer offset/setter and VM
construction with VC9 i386, real CRT and real Win32 critical sections. Explicit
fixtures record D3D9 device calls and D3DX arguments, batch flush, VM/Stage layer
drawing and transition requests. A normal linker alias binds the partial
MainRuntime symbol to the first member of a complete allocated runtime fixture,
including fog storage beyond that public view; it is not a diagnostic anchor.
The renderer fixture also reserves the newly observed tint tail.

Examples cover camera vectors/projection planes, null renderer, active camera
selection, full camera copy, tint consumption, embedded-VM gating, Stage layers,
callback/draw link mutation, lock-flag reload, renderer replacement, transition
thresholds, near-one/scaled timer arithmetic and overlay completion. They use
synthetic state and service fixtures, not original resources or the original
runtime. Stage update source now has independent review in STAGE_OBJECTS.md.
Complete VM/product ownership, original-resource play, dual-runtime validation
and portability remain open. Maintained VM drawing and Stage-script bodies are
covered in [the index](README.md).

Private target-bound reviews, complete fields, comparisons and logs remain in
`.analysis/stage-drawing/`. Superseded compiled snapshots were pruned during
handoff cleanup; see [artifact retention](RE_ARTIFACTS.md). Commits stay local;
do not push.
