# Session host update and retained child

`UpdateSessionHost` (`0041E020`) is the complete priority-25 host worker.
`InitializeSessionHost` installs `0041F8D0` at `0041D2D5`. Its five instructions
save EDI, move the ECX callback context to EDI, call the worker, restore EDI,
and return. The adapter occupies `0041F8D0..0041F8D9`; six `CC` bytes separate
it from the draw adapter. The apparent fallthrough after the preceding draw
owner is not an entry into the update adapter. An executable-section reference
scan finds the registration and the worker call, with no external interior
references to either extent. Original type names and authorship remain unknown.

## Worker order and storage

- If flag `0x200` is set, advance the host timer at `+0x6D1C`. Flag `0x10`
  increments the finish counter at `+0x6D4C` before testing it. At 180 allocate
  the `0x44` transition for kind 5, 200 frames and draw priority 70; from 380
  onward open the replay end menu or write mode 2/15 according to runtime bit
  `0x2000`. Clear both effect words `+0x6CB4/+0x6CB8` only for an active effect
  whose lookup misses.
- Tick the four embedded VM banks, in order: 8, 8, 2, 4. Auxiliary events 3 and
  2 use different entry/exit boundaries. The digit display notifies both VMs
  before sound and sprite binding. A callback can change the live displayed
  value; re-read it before deciding whether to bind and before publishing it.
- For a live selected actor, divide its counter by the saved count, round the
  fraction to float, and ease/clamp `+0x6CE8` toward that result. The event-3
  and event-2 paths traverse the live marker count and notify the extra ID
  independently. The stage switch has seven destinations and reads the
  setting at `4B0CB8` inside the selected case. Stage 5 falls back to script
  118 below 24; stage 7 uses 119 below 24. A separate ten-slot scan creates
  missing markers and sends event 1 before clearing surplus IDs. Without an
  eligible actor only the extra ID, presented ratio and four pair values
  are cleared; do not also clear their neighboring words.
- Call the retained interpreter (`0041FCC0`) with the child captured at host
  `+0x6D30`. Zero advances that captured child's first timer. Nonzero reloads
  `+0x6D30`, retires eight slots against the live first and second renderer
  lists, deletes the reloaded object and clears the host slot. Mark the
  found VM first and propagate the bit to related nodes only if `+0x18` is
  clear. Native explicitly expands all eight retirements.
- Reacquire the selected actor after child handling. The distortion flag
  selects the life-band thresholds; the transition event precedes the final
  VM's tick and the position/alpha writes. Native uses a float horizontal
  distance, a signed conversion and a byte subtraction for alpha. Advance
  the independent `+0x6CC0` displayed clock on both paths. Both local timer
  updates have an open-interval unit-scale fast path, then separately store
  the rounded float before converting it to an integer on the slow path.

The source is in `src/SessionHostUpdate.cpp`. The two recipes retain actual
callback registration through `InitializeSessionHost` and share one link
graph. The worker has 3,976 native bytes, 66 absolute and 27 direct-call
fields, including the seven local table destinations.

Source forms that close most of the earlier 312-byte gap:

- `const double auxiliaryLeft = -64.0;` holds the horizontal bound of the
  auxiliary-entry test. It stays on the x87 stack across both arms, matching
  the hoisted `fld`, and gives the worker native's eight-byte aligned frame.
  With `EBP` as frame pointer the host receiver lands in `EDI` and the
  register pressure matches the native recomputation of VM addresses.
- The scene factory is the typed `SceneAnimationFileView::CreateVmId` member,
  with an independent variable-argument caller in the link probe. This gives
  the native layer-in-`EAX`, position-in-`ECX` convention.
- The life bands read the live counter by reference and address the final VM
  through the host; the fourth band tests `phase == 3` explicitly.
- The actor visibility test is two inverted bit tests,
  `(~(flags >> 5) & 1) && (~flags & 1)`, not one combined mask.
- The distance alpha is stored to the VM colour byte in each branch.
- The marker slot loop has an unsigned bound.

The worker is exact at 3,976 bytes since 2026-12-24. The forms that closed
the last differences:

- No `volatile` anywhere. A `volatile` renderer or setting access keeps the
  first factory result out of the loop counter's stack slot (`10h` frame).
- The retirement lookup is an inline function receiving the registry pointer
  loaded at that slot. The shared `0x10000000` constant then takes `EDX` and the
  second list is reached through a fresh global load, as in the target.
- Stored IDs are passed as `const AnimationVmId &` views of the word, not
  through a constructed temporary.
- A stale effect is cleared by an inline lookup which zeroes the ID and returns
  the VM; the caller then clears the active word (`cmp eax,esi`).
- The digit sprite is bound by an inline helper taking the VM and the digit.
- The displayed seconds are read after the master pointer test, inside the
  block. The master is reloaded after that block, on both paths.
- Stage 1 is `if (style >= 24) break; goto update;` and stage 7 is
  `style < 24 ? 119 : 124`; the ratio clamp compares `displayed > target`.
- Both local clocks store `previous = current` first and then copy
  `previous`. With the value captured before the store, the register-based
  instance adds `*scale` and the fraction in the opposite order.

The separate VC9/i386 real-CRT fixture verifies finish/transition timing,
the order of all 22 bank VM ticks, notification and digit changes, marker creation and
retirement, two time scales, and retirement of a replacement child against
both lists. The retained interpreter and animation/replay effects are fixture
boundaries, not gameplay claims. Select only the affected family:

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-session-host
scripts/repo-python scripts/compare-linked-function.py --unit update-session-host
scripts/repo-python scripts/compare-linked-function.py --unit session-host-update-callback
scripts/repo-python scripts/test-session-host-update.py
```

## Retained animation interpreter

`0041FCC0..00420E33` is a distinct 4,468-byte worker, with a 28-opcode table,
a nested stage selector and a score selector. Its input is a stack pointer
with `RET 4`; `0041E736` and `0041FCA4` are both actual call instructions.
The latter belongs to `TickStandaloneRetainedAnimation` at
`0041FCA0..0041FCBF`: EAX child, nonzero normalized to 1, otherwise
`AdvanceStageTimer` on child `+4` and return zero. Fourteen instructions and
two returns end immediately before the interpreter. An executable direct
reference scan and full-image raw pointer scan find no incoming site. Its
presence does not establish runtime reachability.
The host inlines the same child `+4` timer advance after a zero result.
In the interpreter, `+0x64` is a live record cursor with unsigned 16-bit
frame, opcode byte, byte payload length and `4 + length` advance. The
interpreter advances its own clock at child `+0x18`; its wait timer is at
`+0x2C`.
`src/SessionRetainedAnimationExecution.cpp` supplies the full interpreter.
Its selected comparison uses the actual registered host, completion setup and
message decoder. Native has **4,468 bytes, 136 direct calls and 152 absolute
fields**, including 40 destinations across the three tables. The first cold
selected contribution is **4,304 bytes, 132 direct calls and 147 absolute
fields**. Ordering the cases as the native bodies and preserving the live
stage/clear-record reads changes the selected cold build to **4,336 bytes,
132 direct calls and all 152 absolute field roles**. All 28 body destinations
are now ordered as in the target, and both nested tables are present. Opcode 7
still folds one lookup, 11 merges two reset continuations, and 17 shares one
formatter and event call. The host callback and message decoder also compare
with zero differences in that graph. These are historical figures, as are the
graph experiments further down; the status below is the current one.

### Status and leads, 2026-12-24

The official build of `execute-session-retained-animation` is rejected on
size: **4,304/4,468 bytes**, 1,217/1,264 instructions, frame `50h` against
`48h`. In the same link the sprite text adapter, both renderers and the event
signal `00461970` are now exact, so these callee conventions match the
target. That needed the real workspace creator, font resources and formatters
in the link, plus `CameraMath.cpp`, `SecondaryScriptMath.cpp` and
`TextSurfacePixels.cpp` as plain COFF
([why](KNOWLEDGE_BASE.md#aligned-math-wrappers-compiled-with-gl-change-conventions-2026-12-24)).

Open, in the order to try them:

1. The frame is 8 bytes too large. `460760` in this link also has a frame 8
   bytes larger than native (`90h`/`88h`, 10 differing bytes) although it is
   exact in its own link, so a support source still perturbs the graph.
   `.analysis/helpers/bisect_unit.py format-positioned-sprite-text --find
   execute-session-retained-animation` was stopped after one step: the first
   half of the pool (67 sources beginning with `Camera.cpp`) holds a trigger.
   Removing `SessionHostDrawing.cpp` alone did not help.
2. The two `|x,spacing,text` overlays (slots 5 and 6) are tail-merged; the
   target keeps both, with different register assignments.
3. Register and load order around the text-lane calls.

Writing `DrawText` as one chained expression, without the `color` and `vm`
locals, gave fewer diff hunks (157 against 177) but a shorter body (4,176
bytes). It was not applied.

The sprite-selection tables are typed external native data boundaries, not
asset dumps. Opcode 13 indexes separate character child-script and sprite-base
tables; opcode 14 uses stage tables and skips negative sprite bases. Its
normal path reloads the stage after a dispatched search/bind, not on a skipped
base. Stage 5/7 entries with child index at least 2 use their own three-entry banks and
bind using the returned ID slot. For 15/16, lookup precedes decode; for 17,
the first line clears four text VMs once, and a `|x,spacing,text` overlay
uses font 2 without consuming a plain line. The second plain line resets both
counters. Both styled paths retain the two parses and comma searches.

Completion first calls the setup below, releases options and refreshes
selection. The stored clear bytes are adjacent but separate writes, with a
fresh bank/stage calculation for each and a fresh difficulty read for the
second. On
stage 6 the score uses the five difficulty branches and the host starts its
finish counter unless this is replay mode 1. Stage 7 uses the fixed multiplier,
opens the result menu and reloads the workspace for the capped clear count.
Earlier stages request runtime mode 12 before advancing stage selection.

The bounded source fixture uses the real text decoder, timers, sprite-ID
wrappers, score arithmetic and runtime-mode provider. It checks both text
lanes and their overlays, wait/sound/seek behavior, live-cursor replacement,
sprite-selection variants, score and clear records, and result routing.
It substitutes asset, VM and menu effects; no anchor image is executed.

```bash
scripts/repo-python scripts/build-match-unit.py --unit execute-session-retained-animation
scripts/repo-python scripts/compare-linked-function.py --unit execute-session-retained-animation
scripts/repo-python scripts/test-session-host-update.py --retained-interpreter
```

The ordinal table is at `00420D94`; opcode 20 selects one of seven cases at
`00420E04`, and opcode 21 uses the five difficulty entries at `00420E20`.
Useful implementation slices, verified against the decoded instructions:

| Opcode | Native action |
| --- | --- |
| 0 | Clear the settings value at `+0x78` and clear its `+0x80` progress only if the value was nonzero. Return -1 without advancing the cursor or the clock. |
| 4 / 5 / 6 | Send event 1 to slot 0, slots 1 and 7, or slots 2 through 6 respectively. Opcode 4 clears slot 0 after signaling; opcode 5 captures slot 7 before clearing slot 1, then signals it. Opcode 6 does not clear any slots. |
| 7 / 8 / 9 | Signal `(1,3),(0,2),(2,2)` / `(0,3),(1,2),(2,3)` / `(1,8),(0,8),(2,8)` as `(slot,event)`. Store layout 0/1/2, copy its position separately into slots 3 through 6, and zero each looked-up VM's `+0x440` (extra offset Y). Opcodes 7 and 9 share the renderer capture for the first two lookups; opcode 8 reloads it. Clear both text counters. Layout 2 sets flag 2; layouts 0/1 clear it. |
| 11 | Load the operand into the `+0x2C` wait timer only when its current value is less than 1, then call `AddStageTimerOffset(-1.0f)`. If `ReplayInputRepeatView::pressed & 0x80001` is clear and the timer is still positive, suspend without advancing the cursor or main clock unless flag 1 and `current & 0x200` permit fast-forward. A button or elapsed timer plays sound 0; fast-forward alone does not. Reset the wait timer and both counters when continuing. |
| 22 / 27 | Fade music with 8.0 on stage 6 and 2.0 otherwise (22), or with the payload float (27). Rejoin the live cursor advance. |
| 23 / 24 | Send event 7 to slot 0 or 1 without clearing it. |
| 25 | Write a signed integer payload converted to float into the same four `+0x440` components. This path does not copy the layout vectors. |

`ReplayInputRepeatView` is a projection of the input owner at `004D48B8`:
`current` is `+0x118` and `pressed` is `+0x124`. The interpreter's entry also
uses flag 1 plus the current `0x200` bit to seek its own timer to the
captured record's frame before dispatch. Retain the cursor reload after
callbacks rather than advancing a stale address.

### Keep the final layout renderer sample

Opcodes 7 and 8 sample the fourth lookup's renderer (`004203FE` and
`0042050A`) after the third lookup returns but before writing its VM's Y
offset. Opcode 9 does the opposite: it resets Y at `00420609` and samples
the renderer at `00420612`. Retain both orders, without changing the
initial shared capture for 7/9 or the first pair's separate reads in 8.

The cold registered-only graph now keeps the fourth lookup in opcode 7.
The complete contribution is **4,384/4,468 bytes**, with **133/136 calls and
all 152 absolute roles**, no extra roles, and unchanged body order. The
layout intervals are 265/259, 266/266, and 262/257 bytes. The wait reset
and overlay formatter/event calls still fold. The frame remains `0x50`
with ESI input, so strict extent comparison still rejects the worker.
The standalone 32-byte tick adapter cold-replays exactly. The real-CRT
fixture observes both offset-copy and Y-reset lookups: all four resets
are separate, layouts 7/9 retain the first capture across a renderer
replacement, and the fourth lookup sees the renderer installed by the
third with its Y reset already stored.

### Alternate caller (`0041FCA0`)

The selected `tick-standalone-retained-animation` recipe retains the real
registered host and the alternate caller. A normal-COFF interpreter retains
the stack input while the real timer providers recover ESI for the child's
`+4` timer. The cold 32-byte PE/MAP/PDB contribution and both call fields replay
with zero differences. The CRT fixture observes that a wait still advances
this separate clock, whereas a terminal result does not. This alternate graph
measures the interpreter at 4,340/4,468 with a `0x4C` frame; it is not a replacement
for the registered interpreter recipe. The timer contribution uses the right
receiver but retains 12 body differences outside the adapter.

The dual-parent LTCG control alone keeps the interpreter at 4,336 bytes with
ESI input. Adding the real timer pair (reset and offset) gives 4,352 bytes and
restores all five opcode-11 call sites, including both zero resets. That case
is 141/native140 and the real `SetStageTimer` contribution replays all 59 bytes
with one field and zero differences. The full interpreter still takes EDI
instead of stack, and the host callback shrinks to 7/native10 in this graph,
so neither change replaces the selected registered graph. Adding the actual
lookup and event providers to that control folds more sites (4,292 bytes,
277/288 fields) rather than restoring the remaining three calls. Split text
tails and a different wait-branch spelling alone also did not recover them.
Isolating the real formatter with the real lookup and timers recovers both
opcode-17 calls. Keeping the native live renderer reads in layouts 7–9 in
that provider graph gives 4,324/4,468 and 286/288 field roles. Only one
renderer operand and one lookup call then remain missing. The EDI/`0x50`
entry and the shortened host callback are unchanged, so this is a graph
control, not the selected interpreter or a new exact claim.

### Selected dual-parent interpreter graph

Build the alternate caller, not the interpreter, as normal COFF. This
keeps the interpreter's stack input and `RET 4` while allowing LTCG with
the registered host, real timers and positioned formatter. That graph
reached 4,412/4,468 bytes with all 288 roles but kept the child in EDI and
reserved `0x4C`.

Retaining the actual `RenderSpriteText` adapter recovers the formatter's
EDI font input and, in the interpreter, the native EBP child, `0x48` frame,
and early stack load before saving ESI/EDI. Put the clock on the left of
the due-frame comparison to restore native memory-versus-register `CMP`
and `JL`. The first `0x79` bytes agree after binding the input-state and
scale operands in a prefix diagnostic. The following branch target and
the full owner still differ. The cold adapter contribution is **4,380/4,468
bytes** with all **136 calls and 152 absolute roles**, all three tables,
and no extra roles. Opcode 11 keeps both zero resets at 141/140 bytes;
opcode 17 keeps both formatted event paths at 699/709. The 10-byte
registered callback and 41-byte decoder retain their previous extents.

The positioned formatter itself is 148/157, with its buffer frame and
adapter's text-pointer ABI still open. Including both lower raster
providers leaves these sizes and roles unchanged; adding the real lookup
to the earlier formatter/timer graph folded a renderer sample and lookup.
The strict extent gate still rejects the interpreter. The exact standalone
tick keeps its own recipe, in which the interpreter is normal COFF instead.

### Read each text height from the packed instruction

Opcode 25 rereads the signed value at live entry `+4` after each of its
four lookups. Use the packed integer record for the float conversion so
VC9 emits four `FILD [reg+4]` loads instead of moving the operand through
an integer stack temporary. The focused fixture puts the record at an
unaligned address and changes the signed payload at each lookup. It
checks the four independent stores, including rounding on both sides of
`2^24`.

The selected cold interval is **129/133** instead of 161/133. All four
lookup calls remain. The full **4,348/4,468** owner keeps all **288 field
roles**, the native frame and receiver, and the same zero-difference
121-byte prefix diagnostic. Its complete extent is still unequal. The
32-byte exact standalone tick and the retained real-CRT fixture pass.

Adding the real child-script lookup to this graph produces 4,464/4,468
bytes with all 288 roles. It restores a 122/125-byte opcode 13, but expands
14 to 361/298 and replaces the native `0x48` frame with `0x50`. Adding the
real registry lookup and sprite bind providers as well folds a renderer
sample and one lookup again. Do not choose either control on extent alone.

### Opcode 21 completion setup (`00421350`)

The only direct inbound call is `00420A16`, before option release and
selection refresh. Capture the host before creating attached-file script 85
on layer 23 and publish its ID at `+0x6CAC`. Read the stage afterwards, store
its raw million-point bonus at `+0x6D48`, and add one tenth to the stored score
with the native upper saturation. Set host flag `0x200` and reset `+0x6D1C`
with the member reset (`previous = -1`, not `SetStageTimer(..., -1)`). The
observed effect is consumed by the priority-25 update and the paired IDs
in `ResetSessionHostTimedAnimations`.

`start-session-retained-completion` cold-links the full source. The standalone
contribution is 201/native210 bytes with seven field roles; it uses a stacked
layer/position and reads the ID through the returned address instead of the
native EAX layer, ECX position and stack result. The reset tail has the same
instruction sequence. Keep the frontier until comparison in the full actual
interpreter/creation graph. The host fixture now also verifies both sides of
the score cap and the timer's first initialization and subsequent reset.
