# Native review of replay menu modes12..19

The next source owner is00433BB0..00434883,3284 bytes. Its complete native
review covers900 instructions/3219 code bytes,48 table bytes and17 alignment
bytes, with no external interior references. The guarded main table434854
has eight entries for modes12..19; mode15 selects default. The four-entry
selection table starts434874. The source boundary is a stack receiver/RET4.
No implementation or exact credit is recorded for this owner yet.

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

The maintained providers already include PublishSessionScore431B30,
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

These are native analysis findings, not runtime proof. Compile the complete
new owner early, bind both internal tables and every decoded external field,
compare its whole contribution, and add focused state/callback cases before
changing its ledger classification. Missing historical build caches are
intentional; replay only selected affected units.
