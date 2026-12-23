# Replay menu modes20..26

UpdateReplayMenuModes20To26 has complete ordinary source in
src/ReplayPauseFinal.cpp over00434900..004355A7,3240 bytes. The independent
boundary review covers893 instructions/3205 code bytes,28 table bytes and7
alignment bytes, with no external interior references. The guarded seven-entry
table43558C selects exactly20..26. Its boundary is a stack receiver/RET4.
The existing2E0 menu projection is reused; timestamp0C uses four-byte packing,
variant68 and workspace lastName1E9C0 are asserted independently. Original
nominal types, authorship and production TU remain unknown.

## Transitions and differences from modes12..19

| Mode | Native behavior |
| --- | --- |
|20 | Frame>=10 plus pressed80001 sounds7, captures menu ID, publishes21, signals2, then resets first timer |
|21 | Frame>=10 publishes score, then selects the resource best-score/menu route or actual score/name initializer |
|22 | No frame gate; navigate three choices, confirm via script6B+selection/event6, then publish26/reset/publish score and dispatch on fresh selection |
|23 | Frame>=10 navigates25 loaded replay slots; confirm enters24/name input; cancel restores a three-choice menu and deletes/clears every slot |
|24 | Frame>=10 edits the13-column name grid, saves with flag0 and returns23, or cancels back to23 |
|25 | Frame>=10 edits a high-score name when1F8==0, then rebuilds the three-choice menu; nonzero1F8 confirmation skips editing |
|26 | Frame>=12 calls the exact exit helper, publishes27 and dispatches on fresh selection; choice2 can normalize stage/next stage/asset table |

These handlers do not advance timers. The dispatcher advances both timers only
after the selected handler returns. Frame gates are signed. Navigation reads
pressed and repeat independently per direction; confirm80001 and cancel102
retain the original combination/early-return behavior.

Mode21's resource flag10 branch raises only a smaller signed score at workspace+
`(primary*2+secondary)*45F4+5A4+(difficulty*6+stage)*8`. It then creates script74
for any nonzero recordingCompleted1F4, otherwise75, publishes the ID and22,
sets first count3/wrap1/select0, and signals3 then fresh selected+7. Without
resource flag10 it calls actual InitializeReplayMenuScore and resets the timer.
Fresh1F8==0 publishes25 and clears animation flag1. Failure creates script6F,
sets count3/wrap1/select0 and signals the two events, but **publishes mode14**.
Do not change that cross-band transition to22 or replace its script with74/75.

Mode22 confirmation sounds7, publishes26/reset and publishes score before
examining fresh selection. Choices0/2 repeat26/reset/sound7. Choice1 enters23,
clears animation flag1, pushes selection, configures25 slots and publishes each
load result immediately. Other selections retain26 without that extra sound.
Cancel runs independently after confirmation and the whole load loop: sound9,
then select0 and signal selected+7 unless current already equals0. Combined
confirm/cancel after slot loading therefore sounds9 while retaining slot0.

Mode23 confirmation selects second0 using its old count before count91/wrap1.
It captures the replay payload-pointer cell before time64 and reloads that same
cell for variant68. Completed with resource flag10 clear chooses8; otherwise
it reads stage freshly after the clock call. It reloads the last-name workspace,
trims length from eight characters and returns before cancel. Cancellation
publishes22/reset, sets animation flag1, pops first selection, writes count3/
wrap1 and signals the restored item before the inline delete/clear loop. Only
a completed loop repeats22/reset and sounds9. There is no forced select0 after
pop; retain the restored selection even if outside the new count.

Mode24 preserves the first handler's character/space edits and independent
cancel after ordinary confirmation. Delete89 and save90 return early. Save90
sounds18, formats the selected filename, calls slot deletion, actual save with
flag0, captures the fresh selected index before load, publishes into that
captured slot, sets23/reset and copies the name to the fresh last-name workspace.
It does not clear the old slot before save or inspect the save return value.

Mode25 uses alternate confirm/cancel paths. Character/space edits, nonempty
delete89 and unrecognized choices sound7 and return; empty delete returns
silently. Confirm90 copies the name into character block+
`1E+(difficulty*10+first.current)*1C` and lastName1E9C0 using the workspace
captured for both copies. Rebuilding always creates script74, including when
the completed gate is zero; it publishes the ID, sets animation flag1, then
publishes22/count3/wrap1/select0 and signals3 then fresh selected+7. Nonzero1F8
confirmation and cancel with negative first selection also rebuild. Otherwise
cancel erases a nonempty name after sound9 and leaves an empty name untouched.

Mode26 invokes actual CloseReplayMenuAnimations before publishing27. Fresh
selection0/1 calls guarded SetNextRuntimeMode(4), including its flag2000 route.
Selection2 uses a **signed stage>=7** test; on success it selects asset-table
row7, writes stage7, then nextStage7. It directly writes runtime mode10 even
when the runtime guard flag is set. Lower and negative stage words keep the
old asset/next-stage values. Other selections change only the menu mode27.
The captured receiver remains independent of any global menu-pointer changes.

## Selected verification

The selected primary-source recipe uses the same65-TU actual-provider family
as the middle band, replacing only its independent menu probe and primary TU.
Sound resume, primary selection, filesystem, script binding and score insertion
retain their established normal-COFF boundaries. No historical cohort is
cold-replayed and no support-function exact ledger is refreshed.

All162 native fields are derived from canonical instructions and the raw
table:8 local bases/destinations and154 external fields, including four indexed
character-table displacements, both stage globals and the fixed asset-table
row7. Comparison uses the complete PE/MAP/PDB-owned candidate contribution.
The diagnostic image has unresolved-symbol data anchors and never executes.
Source presence and runtime examples grant no exact credit; the cold comparison
result is3192/native3240 with all162 candidate fields decoded and bound. Strict
comparison rejects the size. The complete normalized diagnostic retains2900
differing/missing bytes, including48 missing bytes at the end. This remains
nonexact and does not enter matches.csv. Original TU/profile and private-ABI
context remain open; no padding, fake parameters or target code bytes were used.

The bounded eight-TU source-semantic executable runs actual selection, primary
selection, timer/easing and runtime-mode code with real CRT. Explicit animation,
score, clock, load/save and destructor observation fixtures control mutation
and exceptions. It compares the complete2E0 menu and both complete1E9D0
workspaces, operation order, payload timestamp/variant and runtime-mode/stage/
asset publications. These examples do not close original-game runtime or
native product ownership.

All111 cases pass, including zero/nonzero/negative completed gates for script
selection, the mode14 failure transition, three-choice navigation and combined
inputs, slot-load/deletion prefix exceptions and null slots, old negative-count
selection, timestamp payload-cell replacement, both character grids, save flag0
and fresh load slot/workspace, score-name rebuilds, event2/3/6 exception ordering,
exit callback changes, and signed stage INT_MIN/-1/0/6/7/8/INT_MAX boundaries.
Runtime flag2000 distinguishes the guarded0/1 route from direct choice2.

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-replay-menu-modes20-to26
scripts/repo-python scripts/compare-linked-function.py --unit update-replay-menu-modes20-to26
scripts/repo-python scripts/test-replay-pause-final.py
```

See the [middle band](REPLAY_PAUSE_MIDDLE.md), [score/name initializer](REPLAY_MENU_SCORE.md)
and [exit helper](REPLAY_MENU_EXIT.md) for their separate acceptance and runtime
scope. Missing historical comparison caches are intentional; rebuild only a
selected affected unit when new evidence or changed source requires comparison.

The [canonical dispatcher integration](REPLAY_MENU_ALL_BANDS.md) now binds all
three actual bands and preserves dispatcher171/callback10 complete cold exact.
This final handler's independent3192/native3240/full2900 result is unchanged;
its support contribution in another image grants no exact credit.

## Exact match: temporary count and loop address order (2026-12-23)

`00434900` is complete cold exact at 3,240 bytes. The last two bytes were the
base/index order in the name write-back loops: native `mov [eax+edx], cl`,
candidate `[edx+eax]`. The order flips with the number of temporaries VC9 has
created earlier in the function, so no rewrite of the copy itself changed it.

Dead assignments in an early case were used as a temporary ruler (they are not
in the source): the flip needed 36 of them with hand-expanded code. Small inline
accessors, which emit no code of their own, supply the missing temporaries:
list and name-grid navigation, the selected-row and timer predicates, menu
show/hide and signal helpers, the two workspace views and `NameHasRoom`. The
specific helper names and grouping are a reconstruction; the bytes only fix
roughly how many temporaries the original had before those loops.
