# Complete outer runtime-session startup review

The native owner421CD0..42227B spans1452 bytes/378 instructions. Its maintained
boundary is reviewed with no unexplained extent bytes or external interior
entry; origin remains indeterminate. This document records a complete native
branch/dependency review. Complete source is maintained in
`src/RuntimeSessionStart.cpp`; its selected unit is `start-runtime-session` and
remains nonexact. Its observed
result is0/-1 in EAX with plain RET and no explicit inputs. Original nominal
declaration, worker ownership and TU organization remain open.

The five-byte tail [worker entry422280 and actual launcher430500/134](RUNTIME_SESSION_WORKER.md)
now have complete exact source. Its two entry-address fields are430532/430540.
The omitted entry has an independent boundary/origin review; the original
nominal callback declaration remains unknown. Do not manufacture an unused
thread argument from the surrounding worker machinery.

## Initial wait and animation notification

The function captures the runtime-session singleton and sets mask4h in flags60.
While the signed first DWORD of the current renderer is nonnegative, it checks
main-runtime flags590 for180h and sleeps1ms. It reloads the renderer singleton
after sleeping. An180h abort goes directly to failure handling on the captured
session. A zero whole runtime564 word then causes Sleep60ms; this is independent
of the later resource flag and stage predicates.

The animation pointer at main-runtime1BC is captured for its optional callback
and event-word3C4 store, both with event2. The source uses a natural `__fastcall`
`NotifySessionAnimation` helper (VM in ECX, event in EDX); its cold inlined code
now follows the native order exactly: load the VM in ECX, read the callback into
EAX, preserve the original VM in ESI, then dispatch and publish the event. The
pointer is loaded **again** for actual ExecuteAnimationVm455630. A callback can
replace it; notification and execution need not target the same VM. Completion
publishes time scale1.0f and clears the two session transition values at
4B0CBC/4B0CC0.

## New-session settings path

A nonzero whole runtime564 word enters this path. Stage7 first publishes
difficulty4. Character index is primary*2+secondary, stride45F4 in the score
workspace; difficulty rows have stride118. Their score18 becomes high score,
and signed byte1D becomes high-score continue count. Resource flag8 controls
whether current continue count is retained. Score and value9C clear; bombs
become2. If host43E4 exists, actual UpdateSessionHostBombs receives2 and current
bomb fragments, then difficulty is re-read after the callback-capable call.

Two difficulty tables at4B30E8/4B30FC supply signed values multiplied by100 into
settingsB0/B4. The first is converted through division by double100.0, a real
float rounding store, multiplication by100.0 and actual4931E0 conversion into
settings38. Preserve that intermediate rounding rather than replacing the
sequence with an integer identity. Bomb fragments and the queue's first five
integers clear, with reset/last-match fields retained. Life fragments clear;
lives become2 unless resource10 is set, when settingAC selects9 for zero or N-1.

CreateSessionReferences436410 must return nonnull. Power defaults to0 for signed
stage<=1 or stage7; otherwise it starts at200, or400 under resource8. It is
published before the ordered upper90/lower94 clamp. Then the complete
[emitter refresh4385B0/1968](REFERENCE_EMITTER_REFRESH.md) runs on the reference
singleton. Resource bit4 clears afterward. If captured session74 is zero, the current character's590
counter increments only below signed99999. Fresh resource bit8 selects
adjustment=-512 versus0; extendIndex clears.

When runtime564 is zero, this entire reset/creation prelude is skipped. Only a
signed current-score/high-score comparison can raise high score. Do not merge
this whole-word gate with the independent resource2 creation/reuse selection.

## Common timer, chain and snapshot publication

The timer rooted at settings3C has previous=-1/current=0/fraction=0. Its scale
pointer at48 is set to g_AnimationTimeScale only when flags4C mask1h was absent;
that mask is then set. Existing scale pointers survive when initialized.

Two ordinary24h chain elements are constructed and configured with flags
(flags&~2)|1, cleared auxiliary callbacks and the captured session context.
They register update callback422BD0 at priority10, then draw callback422BE0 at57.
Each session pointer08/0C is published only after its registration returns.
Registration results are ignored. No local rollback repairs later failures.
The [draw callback and related services](SESSION_START_DEPENDENCIES.md) now have
independent source/acceptance records.

The3Ch block at main-runtime1C8 copies to captured session24. Session04 receives
the first DWORD of the current asset row. This raw word's nominal meaning and
the complete data owner remain open; do not infer a filename type from its
neighbors.

## Resource2 selects creation versus reuse

With resource2 clear, factories run in this order, each requiring nonnull:

1. CreateReplaySession43B600 with captured session74.
2. CreateStageSceneStorage402F40 with asset row04.
3. CreateSessionHost41DF40.
4. CreateSessionActorFiles4097F0.
5. CreateSessionRetainedPool425B10.
6. CreateSessionOwner44f4 at4281C0/106 (complete cold exact).
7. CreateSessionReplayOwner431FB0.
8. CreateActorInstructionPopups43DD50.
9. CreateSessionOwner4534 at44A230/90 (complete cold exact).

With resource2 set, ReuseReplaySessionStage43C730 restores its narrower stage
state, LoadSessionHostState41D3B0 runs on host43E4 with ignored result, then the
stage-storage factory runs. Its result joins the common failure check. Captured
session identity remains stable across all these calls/global replacements.

Resource flags9 select ResetSecondaryMasterSchedule421C60; when both bits are
clear, CreateSecondaryMaster4130E0 receives asset row0C and must succeed. Then
the now-exact43D4 factory40FB00/95, CreateSessionOwner43C4406B20 and
CreateSessionDistortionGate40DAA0 must each succeed. Preserve short-circuit order.

The [43D4 creation family](SESSION_OWNER_43D4_CREATION.md) now has complete cold
exact source, including its initializer and two actual callbacks. The
[44F4 initializer/factory](SESSION_OWNER_44F4_CREATION.md) now also have complete
cold exact source. The [4534 initializer/factory](SESSION_OWNER_4534_CREATION.md)
also now have complete cold exact source. The1968-byte emitter refresh now has
complete source and33 passing CRT cases, with a selected14-TU1764/native1968/
all60/native65/full1721 frontier. The44F4/4534 registered callbacks remain
separate inventory gaps.

## Failure and successful release

Failure ORs mask8h into flags60 on the captured session, calls loading cancellation
430840 on the main runtime, writes runtime800=0/7FC=1, and ORs mask2h into each
nonnull captured update/draw chain. It returns-1 without tearing down earlier
owners. Mask4h in flags60 remains set. Early wait abort and ordinary factory failure
join this same protocol; no singleton reload replaces the captured receiver.

Success skips music setup under resource20; otherwise it ignores statuses from
the dummy music command430240 and wave requests4300D0 for selections0/1 with
asset row10/14. Both timing doubles at pause-record owner2C/24 clear, and actual
SetStageTimer sets captured session time10 to0. It waits with Sleep16ms while
the first **sound command opcode** is nonzero:4D14D4 is sound queue+1FEC, not a
separate scene-loading flag.

A nonzero setting78 conditionally clears the second transition value, then
setting78 clears unconditionally. Loading Finish4306C0 runs before clearing
mask4h in captured session flags60 and resource bits0/1/3. Runtime800=0/7FC=1 are written;
primary RNG calls at4CE55C and words4B450C/4B4508 clear. The final actual
SuspendScriptViewerOwner40E810 call receives the captured session. Return0
follows. Text RNG state has separate restoration in replay startup/reuse.

## Remaining convergence and source obligations

The direct draw/loading/replay-reuse dependencies now have
[source and complete selected comparisons](SESSION_START_DEPENDENCIES.md).
The outer owner and worker-entry context now have source; the entry is exact.
Converge the complete outer owner and independently source the remaining
44F4/4534 callback/helper owners. Preserve both wait loops,
fresh callback/root reads, signed arithmetic, snapshot/timer boundaries,
short-circuit failure prefixes and chain publication order. A source test of
these dependencies does not close this owner or the native product.

## Current complete source checkpoint

The owner has complete ordinary source and a selected36-TU actual-provider
producer. Before the shared-result branch experiment, a cold candidate measured
1453 bytes against native1452; its separate full-extent diagnostic bound all140
fields and found1305 differing/extra positions. A fresh selected36-TU cold build produces a1436-byte
candidate against native1452. Its bounded disassembly diagnostic
reports1074 differing bytes including linked fields. The canonical comparator rejects the complete PDB extent before byte
replay; neither diagnostic grants exact credit.
The frame boundary is closed:

* Native `and esp,-8; sub esp,8` holds only the captured session pointer and the
  rounded float. Spelling the rounding as a register-only `double` division
  temporary reproduces that frame and restores all four callee-saved registers,
  with EBP carrying the zero constant and EBX the event constant2.
* An `align(8)` float reproduces the offsets but grows the frame to `0Ch` and
  drops the allocator to three saved registers; a plain float drops the aligned
  frame entirely.
* Two direct `CharacterRecord()` evaluations restore native's memory
  `cmp [index+590h],1869Fh; lea; jge; inc [mem]` count pattern; caching the
  reference forces a load/increment/store triple.

The earlier description "layout and schedule only" was incomplete. Current
differences include:

* Animation notification now matches the native ECX callback load, EAX indirect
  target and ESI preservation sequence through the fastcall helper. Event2 is
  carried in EDX/EBX across the callback; interpreter execution deliberately
  reloads the possibly replaced global VM pointer.
* Character selection keeps difficulty in ECX in both bodies, but candidate
  primary/secondary selection uses EDX/ESI where native uses EAX/EDX. The
  record-row scale/add sequence is otherwise equivalent. Score/rank loads now
  follow the native `test flags; load score; store score; movsx rank; store rank;
  branch; clear continue count` order, including the signed-byte rank read.
* The B4 table value is held in a local, then stored after the six queue clears,
  matching native's `fild`/`fdiv`/clear/store/`fxch` order. Lives and the 200/400
  start-power branches now use native fall-through order (200 falls through;
  400 is selected by the taken flag branch).
* The adjustment path reads the low byte through a volatile unsigned-char view
  and emits native `mov al`/`and al,8`; zero-extension and mask arithmetic still
  use EAX where native uses ECX.
* Snapshot copy now precedes both the resource2 byte read and asset-row load.
  The resource2 selector now emits the native direct-memory `test byte ptr`.
  Asset-table base/element loads still use different registers and reload the
  captured owner, unlike native ECX/EDX with EAX retained. Creation and reuse
  share one result check, matching native's join, though the candidate uses
  `cmp eax,ebp` rather than native `test eax,eax`. The shared failure block and
  EBX chain-flag propagation now match. The pause reset now uses direct global-owner
  assignments, producing the native `FLDZ; MOV EAX,[g_PauseRecordTiming]; FST
  [EAX+2Ch]; FSTP [EAX+24h]` sequence. The sound-wait alignment still differs.

The shared-result hypothesis has now been tested in maintained source. A
single `void *branchResult` receives either the final creation factory
`CreateSessionOwner4534` or the reuse branch's `CreateStageSceneStorage` result;
one common null check follows both paths. The cold candidate now joins these
branches at one result check, matching the native control-flow topology at
422136. The instruction still differs (`cmp eax,ebp` in the candidate versus
native `test eax,eax`), so this is not an exact match.

The fresh cold selected36-TU candidate contribution is1436 bytes against
native1452. The latest bounded disassembly helper reports1224 raw differing
bytes including linked fields; this is diagnostic only and grants no exact
credit. The canonical comparator rejects the PDB extent before byte replay.
The pause reset is now expressed as two direct global-owner assignments rather
than a cached pointer/local zero. Its emitted `FLDZ`, pointer load and two x87
stores match the native order exactly; the complete owner remains 16 bytes
short and nonexact. The actual-provider source-semantic fixture passes all49
focused cases after this change.
The low-byte
source view matches native's `mov al` load. The stage7 difficulty branch now
matches the native store/load control flow and reduces the diagnostic count from
1268 to1074. The snapshot/resource2/asset publication sequence is also ordered
like native, though candidate register allocation and direct-memory-test form
still differ. The B4 table value is computed before the queue clears and stored
after them, matching the native floating/clear/store sequence. The adjustment
zero-extension/mask sequence still uses EAX where native uses ECX. The canonical
linked comparator continues to reject the complete PDB extent before byte replay.
The fresh cold producer receipt binds this B4-store source revision and the
pinned target. The canonical comparator still rejects the complete PDB extent
before replay because the candidate contribution is16 bytes short; no exact
credit is granted. The source-semantic fixture passes all49 focused cases.

The source-semantic fixture also forces the emitter-refresh path into reuse,
fails its stage-storage factory after reuse and host-state loading, and checks
the failure prefix/order. All49 focused protocol cases pass. No game runtime or
whole-product claim follows.

Earlier source-order, `goto success` and `if/else` spellings retained the
failure/reuse ordering. Do not repeat them without new evidence or manufacture
blocks to force layout. Both wait-loop protocols, the fresh VM reload after
notification, captured session, factory order and no-rollback failure behavior
remain represented in source; that is not a claim of identical instructions.

The new cold build and bounded relink are diagnostics only. Recovery remains
scoped to the selected owner:

```bash
scripts/repo-python scripts/build-match-unit.py --unit start-runtime-session
# Expected strict extent rejection at the current checkpoint.
scripts/repo-python scripts/compare-linked-function.py --unit start-runtime-session
scripts/repo-python scripts/test-runtime-session-start.py
```
