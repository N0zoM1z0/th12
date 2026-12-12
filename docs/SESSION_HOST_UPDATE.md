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
callback registration through `InitializeSessionHost` and the actual sound
queue. The worker has 3,976 native bytes, 66 absolute and 27 direct-call fields,
including the seven local table destinations. The first registered candidate
had 3,664 bytes and 55 absolute fields: 15 renderer and six settings loads
folded, and the life bands gained two extra dispatch tables. Keep the two
live renderer loads per retired slot and the setting read inside each selected
stage. Express the life bands as ordered comparisons. The selected cold worker
now emits 3,780 bytes with all 93 native field roles; strict extent comparison
still rejects it. The aligned frame, timer receiver, and local layout remain
open. In that same graph, the wrapper gains the native EDI receiver instead of
a stack argument. Its full 10-byte contribution and sole call field replay
with zero differences. This exact result does not accept the linked worker.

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

## Next dependency: retained animation interpreter

`0041FCC0..00420E33` is a distinct 4,468-byte worker, with a 28-opcode table,
a nested stage selector and a score selector. Its input is a stack pointer
with `RET 4`; `0041E736` and `0041FCA4` are both actual call instructions.
The latter belongs to an untracked `0041FCA0..0041FCBF` adapter: EAX child,
nonzero normalized to 1, otherwise `AdvanceStageTimer` on child `+4` and
return zero. A raw executable scan finds no direct inbound branch or literal
address for this adapter. Do not assume it is live merely because it exists.
The host inlines the same child `+4` timer advance after a zero result.
In the interpreter, `+0x64` is a live record cursor with unsigned 16-bit
frame, opcode byte, byte payload length and `4 + length` advance. The
interpreter advances its own clock at child `+0x18`; its wait timer is at
`+0x2C`.
Recover event IDs and preserved positions together before implementing the
text and session-completion branches. The declaration in the host header is
an unresolved product boundary, not a maintained stub or an exact claim.
