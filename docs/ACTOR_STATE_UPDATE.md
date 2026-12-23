# Complete secondary actor state update

`SecondaryActorStateUpdate.cpp` supplies the complete behavior of `00413840`,
whose reviewed native extent is 4,773 bytes. It preserves the existing
`UpdateSecondaryActorState(SecondaryActorStateView *)` interface: the state is
on the stack and the native return removes four bytes. Three optional hooks
receive the state in ECX, rather than the enclosing actor. Original nominal
types, authorship and production TU partition remain open.

The checked projections reuse construction's state and opaque storage. They
identify sixteen position offsets at +120, parent indices at +1E0, runtime
translation at canonical MainRuntime+2F4, the master's animation file at +48,
and the distortion owner's frame at +78 and full flag word at +7C. The older
contact projection's elapsed frame at +28 is a different access. No new global
storage, actor allocation or virtual implementation is introduced.

## Native order and findings

The reentry bit 20000h causes an immediate zero return; otherwise it is set and
the full previous world motion is copied. Pair tweens run in order 0, 2, 1, 3.
Local/offset vector tweens or motion advancement precede local composition,
optional runtime translation, offset composition and actual world-position
update. The updater leaves the reentry bit set, including early exits.

The primary VM's height times scaleY supplies state +15EC, while width times
scaleX supplies +15F0. Both products round to float before absolute value. The
existing hitWidth/hitHeight role names must not silently reverse these writes.
Ordered viewport comparisons use X [-192, 192] and Y [0, 448]. The 8000h entry
flag and separate X/Y exemptions determine retirement after leaving the view.

Selection-dependent rebinding precedes actual script scheduling and the optional
update hook. The protected distortion interval is inclusive 103..112, requiring
selection, state bit 400000h and clear reference bit 4. Its auxiliary animation
uses ID slot 15, script 50, layer 10 and the master's +48 file. Leaving that
interval signals event 1 and restores extents only when validation finds a VM.

Damage retains both signed divisions by five: reference states 0/2, and the
inclusive distortion interval 93..99 with the observed selection/status gate.
The host's +6D30 pointer suppresses damage. Importantly, a nonzero actual
`SecondaryActorDistortionStatus()` divides the remaining damage by **30**;
the decompiler's unused-return appearance was incorrect. The 1690 timer and
state bit 10h gate counter subtraction. Threshold selection can restart the
main script immediately; the later unconditional threshold check resets it
without immediately executing it. Both ending calls retain the real actor
callback chain. Contact classification and every-third-frame graze follow.

Directional animation retains the -0.03f/+0.03f thresholds and unordered-to-zero
case, two actual missing-ID lookups, saved VM position/file, release, allocation,
script binding and primary-back publication under lock 9. Fourteen IDs receive
position updates. The ordinary branch clears missing own/parent IDs and still
dereferences the native parent result; no speculative null guard is added. The
runtime-translation branch skips missing VMs without clearing those IDs.
Automatic tracking selects the actor with the larger absolute horizontal
distance, as the original comparison specifies, and locks the captured reference
owner. Flash suppression, color alternation and sounds 35/36 retain their
independent counter thresholds and reloads.

The mesh uses the **old** progress as its radius while alpha uses progress after
the optional increment by two. Progress below 32 yields zero alpha, [32,64)
uses truncation of `(progress-32)*255/32`, and the rest retains 255. Geometry
reset includes the 20-unit margin and 40-unit diameter extension. Each point
uses the float-rounded squared distance and remainder, the actual SDK normalizer,
original RGB mixing, two sine waves and per-vertex phases. The negative/unordered
remainder branch makes only alpha zero. Distortion frame 111 switches amplitude
from 8 to 1 and radial displacement from 32 to 4, with radial alpha. Positive
late timers decrement; the final frame increment preserves the near-unit scale
window and float-rounding before the CRT integer conversion.

## Complete comparison and remaining obligations

The earlier direct-provider recipe linked all 34 direct game providers and
independent incoming inputs. Its historical pinned VC9 primary PE/MAP/PDB
contribution was **4,755 bytes** against all **4,773 native bytes**. Native review enumerates **141 external linked fields**,
including zero-filled virtual-data globals and absolute critical-section
addresses. File-backed bytes alone do not enumerate BSS references.

All **133 candidate fields** have unique canonical symbol/addend assignments.
There are no unidentified fields. The compiler expands the two actual
SetStageTimer(0) calls, introducing a TimeScale address, and caches five renderer,
one selection-owner and one distortion-owner load. The remaining differences
include private register/hidden-result ABI, frame/register allocation, store
order and floating-point scheduling. Complete diagnostic replay includes the
18 missing native bytes; it grants no exact credit. The strict comparator
rejects the complete owner size. No target-size edit, masked comparison,
padding, return fabrication or register-forcing declaration is used.

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-secondary-actor-state
scripts/repo-python scripts/compare-linked-function.py --unit update-secondary-actor-state
```

Cold replay after the positioned script binder match leaves state at
4,783/4,773 with 137 linked fields and 135 native roles. Adding the general
factory and real surface capture to this graph does not recover the private
position arguments at the state call: the binder contribution there is
235/228, unlike its dedicated exact graph. Capturing the animation ID by
reference and naming the publication result also leave the state extent
unchanged. Do not transfer the dedicated binder's ABI proof to this caller.
Replacing the independent vector-tween probe with the real Stage script and
record-position callers (separately and together) still leaves a stacked
hidden result at the state call sites. The real easing provider is present;
`StepStageVectorTween` remains 906/883 in these contexts and state remains
4,783/4,773. This does not invalidate the separately exact tween recipe.

A later retained-object dispatcher re-link separates the callable timer entry
from the assignments that inline inside `StageTween.cpp`. With the creator's
existing timer stores expressed directly, the state updater in that graph
shrinks from 4,833 to 4,673 bytes against 4,773 native and restores both
`SetStageTimer` calls. All native direct-call roles are present, but its
unaligned frame is unchanged and it decodes only 139 of the 141 required
linked fields. The enclosing dispatcher remains 17,640/17,740 with the same
486 direct-call multiset; the creator remains 582/582 with 14 differences.
This control does not replace the selected graph or its existing acceptance.
Adding `/Oy-` to the updater produces a conventional EBP frame, but not the
native 8-byte realignment or ESI state register. Explicitly aligning the actual
mesh-radius double has the same observed result: 4,508 bytes, all 141 fields,
and an unaligned `0x68` frame instead of the native aligned `0x5C`. The field
count is not field-by-field agreement. Neither control is selected.

The address-anchor image is never executed. The separate source fixture
below does not establish recursive controller behavior, native product
closure or original-game equivalence.
The actual [00412990 creator](ACTOR_CONSTRUCTION.md) now has complete source,
retaining its state call before node publication. All four actor global overrides
and the instruction adapter also have source. Vtable 0049FC50 points to
4154C0 (11 bytes), 419A20 (1,232), 419EF0 (270), 41A000 (1,364) and 41A560 (278),
followed by the existing deleting destructor. Base defaults or test-only aborts
cannot supply the remaining full4154D0 dispatcher. The original582-byte creator's
20-byte switch table and58-byte index map are included in its complete comparison.
The [actual dispatcher](ACTOR_DISPATCHER.md) now has complete source but
still fails strict comparison. Completed historical comparison families
and receipts were removed under the artifact policy.


## Actual state-member callback context

The eight actual callbacks now have complete source and thin four-byte member
pointers; updater invokes each on the real state, consuming update/damage and
ignoring the contact result. See [callback contracts](ACTOR_INSTRUCTION_HOOKS.md).
The affected selected cold context includes the real tables and all three
callback source groups. Complete primary PE/MAP/PDB is4727/native4773, all132
candidate fields uniquely bound versus141 native, full4469 differing/missing
positions including46 missing bytes. This supersedes the earlier4755/4773
context; it does not add exact credit or execute the full actor cycle.
The state constructor4123C0/126 independently remains full cold exact after
the field-type refinement. No historical header cohort was replayed.

## Renderer input in the real offset-accessor graph

All calls to the binding-list lookup in the old selected graph passed the
same global renderer. LTCG folded that input into the lookup body: the
candidate lookup took only the ID, loaded `g_RenderBatch` internally, and
owned 86/79 bytes. This removed all five references to the renderer from
the state-update body. The selected probe now reaches the real
`GetAnimationVmOffset` with its own renderer and ID. This is a native
caller of the same lookup and does not substitute a private ABI adapter.
The integrated lookup again receives EDX and matches 79 bytes with zero
fields; its 27-byte caller also agrees after binding the sole direct call.

The selected cold state update now owns **4,769/4,773** bytes, with all
five native renderer loads present. The decode accounts for 137 candidate
fields: 135 native roles and two extra time-scale loads introduced by
inlining `SetStageTimer(0)`. Six native roles still differ (those two calls,
two contact-owner loads, one selection-owner load and one distortion-owner
load). The native 5Ch aligned frame and private state/motion registers
also differ; strict extent rejects the owner. A real variable-frame timer
caller did not preserve the two calls. Disabling inlining across the timer
and tween TU recovered both but shrank the state to 4,628 bytes, and was
not retained. A separate diagnostic combined explicit live owner reloads
with a callable timer provider and decoded all 141 native field roles.
Both reset paths used EAX timer and a stacked zero; nothing remained
unbound. The body was 4,685/4,773 with a different register/FP schedule;
those source and provider variants are not retained. The linked diagnostic
is not executed.

## Mesh reset snapshot and row guard

The mesh reloads the live world vector after `ResetStageMesh`, but passes the
pre-reset position and captured mesh to that call. The same XYZ scratch then
holds the displacement center. The native column check precedes the per-row
radius square: an empty row skips that calculation as well as the vertices.
The source now expresses that guard and the nonempty row's do/while loop.
The per-point phases advance only after a vertex has been processed.

The selected cold contribution is 4,783/4,773. The reset vector uses native
stack homes `+50h/+54h/+58h`, the captured radius `+28h`, and the rounded
square `+38h`; the native branch around the first denominator reload is also
present. All 137 fields still decode with 135 native roles, including all five
renderer reads. The aligned 5Ch native frame, private tween-result inputs and
remaining field and FP schedules are not exact. Removing the direct tween
probe cases did not change their selected stack-input ABI, and making the
probe's pair write aggregate rather than scalar did not restore EBX. Strict
extent rejects the full updater. The real stage-mesh CRT fixture and both
affected exact cold replays pass: the seven-byte ending callback and the
1,228-byte script viewer. The retained-object dispatcher relink still has
17,612/17,740 bytes and 143 ordered classes; the creator's 582-byte extent
and ordered call roles also hold. Neither large owner earns exact credit.

## Actual scheduler, master caller and targeted state examples

A receipt-checked dispatcher re-link retains the actual scheduler and
interpreter. The scheduler still replays 142 bytes and all three fields,
but the state updater remains 4,833/4,773 bytes with both reset calls inlined
in this graph; the dispatcher remains 17,640/17,740 with its full call roster.
Taking the interpreter's separate math providers moves state to 4,823 bytes
and the dispatcher to 17,644, without restoring the resets. Adding the
actual master update as the second incoming owner leaves state at 4,833
bytes; the master itself is 116/102 here. Do not transfer its independent
comparison to this graph.

The native mesh path samples distortion once for the initial amplitude and
again after the reset and color mix for each covered vertex. In the combined
state graph the candidate folds two distortion-address reads across the flash
and mesh paths. Qualifying only the later mesh read restores both address
roles but enlarges state to 4,874 bytes and the frame to `0xA8`; the volatile
control is not selected. Capturing the damage interval owners explicitly
also does not justify its larger frame and changed code layout.

`scripts/test-secondary-actor-state.py` compiles and runs the actual state
body with the VC9 CRT and angle provider. The fixture observes the host,
script, mesh, and renderer boundaries. It covers both active and ordinary
flash thresholds and exclusion bit 8, reentry, a reset that changes the mesh
center and distortion frame, live owner reads after the reference-status
call, and threshold reset before the second scheduler call. It does not run
an anchored PE or compare original-game execution.

### Scheduler and tween operand captures

Each scheduler call captures the live float time scale before setting up the
manager argument. In the actual-scheduler graph VC9 restores the native
float stack spill and reload into the outgoing slot in both paths. The
threshold restart makes a fresh capture after reset, not a reuse of the
entry delta. Both position tween branches also capture the position address
before calling the stepper and read its live coordinates afterwards. The
fixture uses distinct stepper writes and changes the scheduler scale between
calls to distinguish both orders.

At that checkpoint the primary updater cold-built at **4,783/4,773** with
137 fields and rejected on size. In the receipt-checked dispatcher graph with
the actual scheduler, state shrinks from **4,833 to 4,817**: the two scheduler
prefixes recover eight native bytes each, while the tweens recover 32 bytes
of aggregate offset/address scheduling. The scheduler's complete 142-byte
body still agrees and the dispatcher retains 17,640 bytes and all 486 call
roles. All three affected accepted units cold-replay with zero differences:
the scheduler, ending update callback, and script viewer. The two callable
timer resets, native aligned frame and private vector-return ABI remain open;
none of these measurements is an exact
match for the updater. Adding the real ANM interpreter to the primary
state graph, even after removing the direct tween probes, leaves state at
4,783 bytes, the vector step at 906/883 and the pair step at 688/673. Its
scheduler uses a different 140-byte contribution, not the accepted actor
caller graph's 142-byte owner.

### Preserve the normal-COFF reference-accessor call boundary

The latest baseline cold replay before the profile change was
**4,639/4,773** with 137/141 decoded and bound roles. Both timer reset calls
were already present; repeating the earlier `/Ob0` control on the timer
provider did not change this baseline. The remaining gap was four owner
loads in the damage phase, including the live reads after
`SecondaryActorReferenceStatus`.

The selected state-update recipe links the existing
`SecondaryReferenceAccessors.cpp` as normal COFF, keeping its two
already-exact accessors visible as actual separately compiled calls. The
real status call remains; VC9 no longer reuses the earlier contact,
selection and distortion owners across this call and its joined path.
This also changes caching later in the body: two flash/mesh-phase address
loads of the distortion gate are still missing. The resulting complete
owner is **4,654/4,773**, with **139/141** roles, no extra or unbound fields,
and a 60h unaligned frame (native aligned 5Ch). The same-offset bound
byte difference count is 4,513 (before: 4,493). Both PDB contributions
have the native extents (21 and 32 bytes). The actual support object's
complete function bytes and relocations agree with the two independently
cold-replayed exact COFF units. Strict complete-size comparison rejects
state update; this is a selected graph correction, not an exact match or
proof of the original translation-unit partition.

Targeted volatile-owner controls can retain all 141 roles but introduce
an unaligned 78h frame and larger same-offset differences. They are not
selected. The real-CRT source fixture passes 16 post-callback combinations
with replacement contact, selection and distortion owners, frames
102–113 around the inclusive 103–112 window, and both selection and
contact gates. It also distinguishes the earlier active-bit sample from
the replacement frame read. The fixture does not run the diagnostic PE.

### Publish the distortion slot through the actual file creator

Use the file member for the slot-15 creation call instead of the old free
adapter. Keep the validated slot address across the factory call, load the
returned ID from its local result, and publish it before positioning the
VM. The cold build reproduces the retained-object result: **4,654/4,773**
bytes, **139/141** roles and 4,483 differing positions after role binding
(previously 4,497 with the current providers). The factory still receives
layer on the stack in this graph, rather than native EAX. A dynamic factory-root control does
not restore the native layer/position registers and is not selected.

The CRT state fixture covers creation, reuse of an existing ID and
retirement just outside the active frame window. The creation stub changes
the world position, and the following positioning stub observes the new
position and the published ID through the validated slot address. The
three directly affected exact units cold-replay unchanged: the actor
scheduler, ending update callback and script viewer.

In an independent mesh control, forcing the squared radius into an
explicitly aligned volatile double restores the two missing distortion
address roles, but expands the local frame instead of reproducing native
aligned 5Ch. The complete owner shrinks to 4,528 bytes, or 4,523 with the
member call. That control is not selected.

## Alignment, tween output register and branch layout, 2026-12-23

The selected updater is **4,828/4,773** with a `64h` frame against native
`5Ch`. This supersedes the earlier 4,654-byte result and its statement that
the frame is unaligned. Strict extent still rejects the owner.

Two link-graph corrections matter more than any source edit:

- The context probe now returns the updater address in one case. Without it
  LTCG lifted the stack alignment into the only caller. The native
  `and esp,0FFFFFFF8h` prologue is restored.
- `SecondaryScriptMath.cpp` and `LaserLineInitialization.cpp` were removed
  from the support list. With either one linked, the vector and pair tween
  results are passed on the stack and the state pointer lives in EBX. Without
  them the output is EBX and the state pointer ESI, as in the target.

Retained source forms, each checked against the native block: the horizontal
direction classifier; `direction ? 2 : 3`; the warning-life predicate built on
an inline distortion accessor; the damage gate capture before the reference
status callback; the bitwise `counter <= 0` and flag 80h test; the X parent
addition order; the flash and sound branch order; the visible-vertex branch
first; a vertex color accessor instead of a held channel pointer; and the
position, column, vertex increment order. The CRT state fixture passes.

Rejected: a tween return type with a user-declared constructor makes both
callers read the returned components in place and gives **4,780/4,773**, the
native `5Ch` frame and 927 aligned instructions. It changes commutative operand
order in `StepStageVectorTween` mode 17, which is an accepted exact owner. See
[the stage tween record](STAGE_TWEENS.md#the-return-type-read-in-place-by-native-callers).

## Tween result type and private motion convention, 2026-12-23

The updater is at **4,764/4,773** bytes, 1,259/1,261 instructions and the native
`5Ch` frame; 1,082 instructions align once stack displacements are ignored.
Findings behind this step:

- `StepStageVectorTween` returns a non-POD type, see
  [stage tweens](STAGE_TWEENS.md#the-return-type-read-in-place-by-native-callers).
  The pair tween results bind to `const AnimationFloatPair &`.
- `ComposeSecondaryMotion` receives its motion in EBX. With only the position
  updater and the probe as other callers, VC9 picks ESI. Linking the real ribbon
  update caller restores EBX, so the unit now carries those support sources.
- The host offset is added through a reference to `offset.position`.
- The horizontal bound uses the world motion reference while the vertical bound
  reads `self->world` directly.
- The two selection-gate arms are separate conditions
  (`gate && !bit`, `else if !gate && bit`).
- The extents are chain-assigned `extentY = extentX = value`.
- The script offset is initialized before the facing direction is computed.

Open: stack slot order, several register rotations between `name`, `actor`,
distortion status and the script-selection code, the `this` load order of the
`CreateVmId` call, the afterimage position copy, and the second distortion
condition, where the target tests the status register again but VC9 threads the
jump in every form tried.
