# First replay menu state handler

UpdateReplayMenuModes1To11 at4329A0 now has complete ordinary source over the
existing2E0h menu allocation. Its native stack receiver/RET4 boundary is the
first band called by the exact dispatcher. The name follows that dispatcher
band; the handler's own guarded switch accepts1..10, with11/default doing nothing.
Native extents and indeterminate origin retain the independent inventory review.

## Physical fields and state transitions

The independent projection reuses the existing38/110 menu-selection owners,
10/24 timers,1E8/1EC animation IDs,200 loading snapshot and204 array of25 owned
replay pointers. Newly used words are1F0 name length,1F4 recording-completed gate
and1FC end-menu gate. The name starts2CC;2D8/2DC retain saved scale/file.
Original nominal types and unused bytes remain unknown. The recording header's
time64 field starts at unaligned0C, followed by variant68; that partial header
view explicitly uses four-byte packing rather than changing the owner ABI.

| Mode | Observed action |
| --- | --- |
|1 | At frame>=10 enter3, configure four choices, optionally exclude2, select0, signal7+selection, publish end gate0 after the event |
|2 | At frame>=10 enter3, exclude2 then0, select1, signal7+selection, publish end gate1 after the event |
|3 | Navigate, confirm a main choice, process both shortcuts and the pause escape in native order |
|4 | At frame>=12 publish0, then restore pause, request runtime mode4, or directly publish runtime mode10/11 |
|5,7 | Frame20 pushes/configures two-choice confirmation; frame30 starts input and selection events |
|6 | At frame>=20 close or cancel confirmation, pop the original selection and reset the first timer |
|8 | At frame>=20 enter9, reset timer, clear animation flag1, push/configure25 slots and load every slot |
|9 | At frame>=10 navigate slots, enter name input, or unwind/delete the25 loaded replay owners |
|10 | At frame>=10 navigate the13-column character grid, edit the eight-character name, save, or cancel |

These transitions do not advance either timer. The dispatcher advances timers
only after this handler returns. Frame gates are signed; reaching a mode late
can skip its equality-only20/30 initialization/events, just as in the native.
Do not turn equality checks into catch-up transitions.

## Input and callback ordering

Navigation tests pressed then repeat independently for each direction. Confirm
uses pressed mask80001, cancel102, pause100; shortcut200000 requires end gate0,
while shortcut10000 does not. The mode3 shortcut and pause checks remain separate
from confirmation: several can execute in one update. Confirmation5/7 likewise
runs confirm, cancel, then pause checks independently. By contrast, mode9's
successful confirm returns before cancel. Character89 and save90 also return
before any later cancel input.

Selection-change events precede sound10. Main confirmation starts sound7 before
looking up related script5B/5C/5D; the returned ID receives event6. Selector74 is
read freshly after that callback. Main choice3 performs its transient mode5 write
before the selector chooses4/5. Two-choice confirmation uses scripts64/65 and
reads mode freshly after event6 to distinguish mode7's save route8 from6.
Frame is re-read after event14 before the30 gate. Each timer reset uses the
actual SetStageTimer provider, not pause entry's distinct SetFrame spelling.

Mode4 publishes0 before its action. Choice1 invokes actual SetNextRuntimeMode,
which respects flag2000 and may publish2. Choice3 directly writes10/11 from a
fresh session selector, even under flag2000. Choice0 calls the exact captured-
receiver pause restoration. See [restore/lookup contracts](REPLAY_MENU_DEPENDENCIES.md).

## Slot and name lifetime

Mode8 publishes each load result immediately, including null, before loading
the next `th12_%.2d.rpy` file. A load exception leaves the completed prefix and
mode9/timer/selection writes intact. Mode9 cancel transiently publishes14,
resets the timer, pops selection and signals its restored item before deleting
every slot and clearing its word. Only a completed loop publishes4/select1,
resets the timer again and sounds9. A deletion exception leaves mode14 and the
cleared prefix. Do not clear all slots up front or add rollback.

Entering name input selects0 using the second selection's old count, then sets
count91/wrap1. It captures the current replay owner's payload-pointer cell
before `_time64`; a replaced payload is re-read through that same cell to write
variant68. A replaced global replay owner does not substitute a different cell.
Completed gate1F4 with resource flag10 clear chooses variant8; otherwise a fresh
g_StageVariant is used after the timestamp call. The last-name workspace is
read afterward, with eight spaces as the default. A nondefault name moves the
character selection backward once. Trailing spaces determine name length0..8.

Grid movement is13 vertically and wraps horizontally within13-column rows.
Characters0..87 use the recovered character table,88 inserts a space,89 deletes,
90 saves. Filling character8 selects90 through actual SelectMenuItem; already
full names overwrite their eighth character. Empty delete89 returns silently;
nonempty delete sounds9. Cancel always sounds9, then either erases the previous
character or returns to slots with a timer reset. Input combinations preserve
these early-return distinctions.

Save sounds18, formats the filename from the selected slot, deletes that slot's
old replay, then invokes the real filename/name/flag1 save boundary. Its return
value is ignored. The selected index is read freshly after save and captured
before loading, so a save callback can redirect which slot receives the result;
a load callback cannot redirect that captured store. The old slot word is not
cleared before save. After mode9/timer reset, the current workspace singleton
receives the captured receiver's name. A writer return-1 still reaches load and
publication. The [load198 factory now has exact source](REPLAY_MENU_SLOT_LOAD.md);
its [reader441 now has source](REPLAY_MENU_SLOT_READ.md), retaining6 register
differences. The [save1856 body now has source](REPLAY_MENU_SLOT_SAVE.md), with
its separate1855/native1856 nonexact comparison.

The reviewed load factory43B6F0 constructs a2E0h replay owner with eight cursor
members, sets word10 to2, then calls file reader43C350/441 with stack owner and
filename/RET8. A nonzero reader result destroys/deallocates the owner and returns
null; zero returns the owner. Both factory exits use RET4. Its new separate
five-TU producer is complete cold exact; the later reader source is linked above.

## Complete native comparison

The following22-TU result is the isolated file-boundary checkpoint. The later
[integrated53-TU recipe](REPLAY_MENU_FILES.md) supersedes its current producer
and retains3384/native3428/all171/all164/full2969, with six actual file/codec
round trips. The earlier source-protocol cases below remain a separate proof.

The final22-TU cold producer includes actual selection, animation lookup/events/
flag, menu sound/queue/music/resume, pause restore, timer, runtime-mode and replay
lifetime sources, plus independent probes. Sound resume and SelectMenuItem use
normal COFF; other sources use the explicit /GL profile. The address-anchor
image is diagnostic only.

Native3428 comprises3365 code bytes,56 destination-table bytes and7 alignment
bytes. All171 target fields were reviewed from native instruction operands and
both complete destination tables, independently of candidate offsets. Candidate
3384/all164 has full primary PE/MAP/PDB ownership and exhaustive decoded fields,
but strict comparison rejects its size. A complete normalized diagnostic across
both full extents retains2966 differences/missing bytes, including44 missing
bytes. Initial local branch/table destinations differ at33/42/52, with substantive
case2 scheduling differences from202. This is an open reconstruction, not exact
credit or a masked-match percentage. No raw target switch table is copied into
C++ and no padding/register-only ABI controls are added.

The first21-TU control omitted the already sourced menu-sound provider and used
its unresolved stack boundary. That3360/all165/full2960 result is excluded as
the canonical recipe. Adding actual SoundEffectEnqueue and a dynamic sound probe
removes the stack argument: this compiler context chooses ECX while native uses
EDX. The actual provider remains134/native135. Preserve this source context and
open register frontier rather than manufacturing an EDX-only declaration.

Same-image script lookup73/native75, PushMenuSelection63/native61 and the prior
MoveMenuSelection121 frontier remain open. Actual restore59 and event102 retain
their native sizes here; historical recipes/acceptance are not overwritten by
same-image observations. DeleteReplayMenuSlot has a separate selected producer
with itself as primary, described below. The later mode bands remain unsourced.

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-replay-menu-modes1-to11
scripts/repo-python scripts/compare-linked-function.py --unit update-replay-menu-modes1-to11
scripts/repo-python scripts/test-replay-pause-states.py
```

The strict comparison intentionally rejects the recorded size frontier. All68
eight-TU source examples pass using actual handler, selection, timer/easing/angle and
runtime-mode sources with real VC9 i386 CRT. Animation, sound, file services,
pause restore and timestamp calls are explicit observation fixtures. Complete
menu-owner byte shadows constrain unintended writes. Cases cover gates, actual
band/default behavior, events/sounds, simultaneous input, exclusions, selection
stack, partial load/delete failures, callback reloads, grid edges, full/empty
names and save return/receiver/index/workspace behavior. These examples do not
establish original-game runtime equivalence, malformed-input safety or portability.

## Exact slot deletion boundary

DeleteReplayMenuSlot43B7C0/18 is complete cold exact, including both relative
calls. Its independent22-TU producer has the deletion source as primary and the
actual new handler as a support caller, with actual replay destructor/input
lifetime providers. Ordinary `delete replay` recovers the private-ESI input,
null no-op, destructor call43B450 and operator delete46CA4F. It does not clear a
caller slot; the caller's later stores and exception behavior remain distinct.
Exactness of this wrapper does not grant exact credit to the destructor provider.

The independently retained18-byte boundary has8 instructions,10 preceding and
14 following INT3 bytes, a null branch and plain RET. Actual direct callers
include4331B2/433432 in this first handler,434446/435188 in the later bands and
448E3C in another owner. Whole-file exterior/interior absolute and raw relative
scans find no candidate. Original ownership, names and production TU remain
indeterminate despite the ordinary C++ lifetime contract.

```bash
scripts/repo-python scripts/build-match-unit.py --unit delete-replay-menu-slot
scripts/repo-python scripts/compare-linked-function.py --unit delete-replay-menu-slot
```

When the shared state header changes, select only the new handler and this
wrapper's two affected contexts. Unused declarations/comments do not request
replay of the historical menu/lifetime cohorts. Generated families and receipts
may be removed together after terminal verification; the recipes and ledger
checkpoints survive cache deletion.

December 11: DeleteReplayMenuSlot remains a strict 18-byte exact
owner in the reduced fresh title replay-save caller graph with the
actual replay destructor and input-channel lifetime providers.
Both relocation fields and all bytes match, and the result/replay
page real-CRT fixture exercises overwrite and final cleanup. Earlier
pause menu graphs were not cold replayed.

## Source order, selection references and the selection signature

The native jump table for `004329A0` gives the case order 1, 2, 3, 5/7, 9,
10, 6, 8, 4. Each selection block works on a `MenuSelectionView &`, which
keeps `previous` and `current` on one object pointer. Name grid columns are
read into a local before `% 13` and branch to the two moves, and the slot loop
counts replay numbers from one.

`SelectMenuItem` takes `(selection, value)`. Every native caller loads the
value into ECX before the selection into EDX, which a `__fastcall(value,
selection)` declaration does not produce. Its unit is now a `/GL` linked
owner.

The units also need independent `SetStageTimer` and `SetNextRuntimeMode`
callers and the input global's address; without them the constants are
propagated away and the pressed word stays cached in a register.

In modes 12-26 the name confirmation falls through into the choice rebuild,
and the other two paths jump into that block. The cancel arm tests
`current >= 0` around the name deletion and ends with the jump, which gives the
native `jl`. Runtime modes 0 and 1 are separate cases in the last dispatch.

All three bands are complete cold exact (2026-12-23): modes 1-11 3,428
bytes, [modes 12-19](REPLAY_PAUSE_MIDDLE.md#exact-match-switch-wide-register-state-2026-12-23)
3,284 and [modes 20-26](REPLAY_PAUSE_FINAL.md#exact-match-temporary-count-and-loop-address-order-2026-12-23)
3,240. This band needed the same small inline menu, timer, input and name
accessors as the last one to order its name write-back loop. The selected-row
accessor `Current`, which the last band uses, changes bytes here and is not
used.
