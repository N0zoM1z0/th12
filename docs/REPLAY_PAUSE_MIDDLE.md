# Replay menu modes12..19

UpdateReplayMenuModes12To19 now has complete ordinary source in
src/ReplayPauseMiddle.cpp over00433BB0..00434883,3284 bytes. Its complete native
review covers900 instructions/3219 code bytes,48 table bytes and17 alignment
bytes, with no external interior references. The guarded main table434854
has eight entries for modes12..19; mode15 selects default. The four-entry
selection table starts434874. The source boundary is a stack receiver/RET4.
The existing2E0 menu projection,38/110 selections and10 timer are reused.
The recording timestamp projection is explicitly packed to four bytes at0C;
variant68 and workspace lastName1E9C0 are asserted independently. Nominal
classes, original authorship and production TU remain unknown.

## Reviewed transitions

| Mode | Native behavior |
| --- | --- |
|12 | Frame>=10 plus confirm80001 sounds7, captures the menu ID, publishes13, signals event2, then resets the first timer |
|13 | Frame>=10 publishes session score. Resource flag10 selects the per-stage best-score/menu route; otherwise score/name initialization chooses18 on success or14 on failure |
|14 | No frame gate. Navigate four choices, signal selected+7 before sound10, confirm via related script6B+selection/event6, then publish19/reset/publish score and branch on fresh selection |
|15 | Default, no action |
|16 | Frame>=10 navigates25 replay slots; confirm enters17/name input; cancel pops selection, signals it, deletes/clears25 owners and returns14 |
|17 | Frame>=10 runs the13-column name grid and actual slot replacement/save/load sequence, returning16 after save or empty cancel |
|18 | Frame>=10 runs score-name input only when1F8 is zero; confirm with nonzero1F8 immediately rebuilds the four-choice menu |
|19 | Frame>=12 invokes the exact exit helper, then publishes27 and dispatches on fresh first selection |

The selected producer includes PublishSessionScore431B30,
[InitializeReplayMenuScore433A30](REPLAY_MENU_SCORE.md) and
[CloseReplayMenuAnimations4339C0](REPLAY_MENU_EXIT.md). Their independent
exact status is retained. Reuse actual file, lifetime, selection, event, lookup,
flag, timer and runtime-mode providers from the first handler's recipe.

## Dataflow and ordering that differ from the first handler

Mode13's resource-flag10 branch compares the signed current score with the
workspace cell at `(primary*2+secondary)*45F4+5A4+(difficulty*6+stage)*8`.
It raises only a smaller score. It then creates script6F, publishes the new
menu ID and14/count4/wrap1/select0, signals3, and re-reads selection/ID to signal
selected+7. The other branch calls the score initializer, resets the first
timer and reads1F8 freshly. Success publishes18 before clearing animation
flag1; failure creates/configures/signals the four-choice menu.

Mode14 confirmation sounds7, publishes19, resets the timer and publishes
score before its fresh selection dispatch. Choices1/3 repeat the19/reset/sound7
sequence; choice2 publishes16/reset, clears animation flag1, pushes selection,
configures25 slots and immediately publishes every load result. Choice0 and
out-of-range selections retain the initial19 route. Cancel102 is independent
and follows confirmation and the entire load loop: sound9, then select1 and
signal selected+7 unless current already equals1. Simultaneous confirm/cancel
can therefore select1 in the newly configured25-slot menu.

Mode16 confirm returns before cancel. Its header timestamp and variant handling
matches the first handler's captured payload-cell rule, including the completed/
resource branch and fresh stage after the clock call. The second selection is
selected using its old count before count91. Cancel publishes14/reset, sets
animation flag1, pops first selection, writes count4/wrap1 and signals that
restored choice before deletion. It performs ordinary inline delete followed
by slot clearing; it does not call the small DeleteReplayMenuSlot wrapper.
Only a complete loop repeats14/reset and sounds9. There is no forced select1.

Mode17's save90 sounds18, formats the fresh slot filename, calls slot deletion,
save with flag0, reloads and publishes the new slot, then publishes16/reset and
copies the name into the freshly loaded last-name workspace. Confirm89 returns
early whether empty or after deletion; save90 also returns before cancel.
Other confirmed characters can still be followed by independent cancel input.

Mode18 shares the grid but character/space edits and unrecognized choices take
a sound7 return, so cancellation is an alternate input path. Nonempty
delete89 erases then sounds7; empty delete returns silently. Confirm90 copies
the name into the selected high-score record at character block+
`1E+(difficulty*10+first.current)*1C`, then into lastName1E9C0. Both destinations
use the workspace captured for this pair. It creates script6F, publishes the
ID, sets animation flag1, then configures14/count4/wrap1/select0 and signals3
followed by fresh selected+7. Cancel with negative first selection also takes
this rebuild route; otherwise nonempty names sound9 and erase one character,
while an empty name does nothing.

Mode19 applies the fresh selection after exit callbacks:0 directly writes
runtime mode14 when recordingCompleted==0, otherwise10;1/2 call the actual
SetNextRuntimeMode(4);3 directly writes10; other values leave only mode27.
Do not replace direct writes with the guarded runtime-mode service.

## Selected verification

The new primary-source65-TU recipe combines the actual animation factory/event/
lookup/flag, score publication/insertion, menu-exit, timer, selection, replay
lifetime and file/codec providers. Five established provider boundaries remain
normal COFF: sound resume, primary selection, filesystem, script binding and
score insertion. Only the selected new unit receives a native comparison;
this does not cold-replay any historical cohort or refresh the support
functions' acceptance.

All165 native linked fields are independently derived from the canonical
instructions and both raw tables. This includes14 local table destinations/
bases and151 external fields, including all four indexed character-table
references. Candidate ownership and exhaustive decoded
fields are checked against its own PE/MAP/PDB extent. The comparison image
contains unresolved-symbol data anchors and never executes. Cold comparison
results are recorded below and in the source ledger; no exact credit follows
from source presence, matching size or passing semantic tests.

The final cold contribution is3248/native3284, with all165 candidate fields
decoded and bound. Strict comparison rejects its size. A complete-extent,
fully normalized diagnostic retains2649 differing/missing bytes, including36
missing bytes at the end. This is nonexact; matches.csv is unchanged. Original
TU/profile and private-ABI context remain open. No register-forcing arguments,
padding or target code bytes were introduced.

The bounded eight-TU source-semantic executable runs actual selection,
primary-selection, timer/easing and runtime-mode code with real CRT. Explicit
observation fixtures supply animation, score, clock, replay load/save and
destructor boundaries. This keeps callback mutations and exceptions under
control without pretending those fixtures close production behavior.

All104 cases pass. The tests compare the complete2E0 menu and both complete1E9D0 workspaces,
plus ordered dependency operations, payload timestamp/variant and runtime
mode effects. Cases include every supported/default mode, signed frame gates,
score raise/tie/preservation, fresh event/selection reads, combined confirm/
cancel,25-slot publication and load/deletion exception prefixes, null slots,
captured payload-cell reload, old negative selection count, both character
grids, deletion/save early returns, save flag0 and fresh result slot/workspace,
score-record naming, flag-gated editing, and exit dispatch after callbacks.
Dedicated event2/3/6 exceptions verify mode/score/selection publications before
timer resets or later sounds; callbacks that change the exit selection and
completed gate prove the caller reads them after the helper.
They do not prove original-game runtime equivalence or native product closure.

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-replay-menu-modes12-to19
scripts/repo-python scripts/compare-linked-function.py --unit update-replay-menu-modes12-to19
scripts/repo-python scripts/test-replay-pause-middle.py
```

Missing historical build caches are intentional; replay only selected affected
units. The [final band434900/3240](REPLAY_PAUSE_FINAL.md) now has complete source
and its own nonexact comparison. The [canonical dispatcher now binds all three
actual bands](REPLAY_MENU_ALL_BANDS.md) while preserving their independent evidence.

## Exact match: switch-wide register state (2026-12-23)

`00433BB0` is complete cold exact at 3,284 bytes. The last gap was the stage
best-score update in mode 13, where the native code loads all three indices,
forms the cell address with `lea` and only then loads the score and compares
`[eax]`. Four ordinary source forms were needed:

- Mode 12 passes `fields.menuId` straight to
  `SignalSecondaryAnimationEvent`. The former local `AnimationVmId id` emitted
  the same instructions in mode 12 but left the allocator one temporary
  behind for every later block, so mode 13 started in EAX instead of EDX.
- The record index is `secondary + primary * 2`. Operand order here chooses
  which selection is loaded first.
- Mode 14 keeps the current selection in a `choice` local before adding the
  script base, which gives `mov eax,[...]; lea edi,[eax+6Bh]`.
- Mode 18 does not cache the workspace pointer. Caching it loaded the pointer
  before the index arithmetic and added a byte-loop register shuffle.

The dependent exact owners `update-replay-menu` and
`session-replay-owner-update-callback` share this source.
