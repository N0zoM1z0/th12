# Actor instruction popup update

The complete updater43DE10..43DEB1 and callback43E230..43E236 were missing
from the provisional inventory. Canonical recursive decoding recovers all61
instructions/162 bytes and all2 instructions/7 bytes, with no alignment or
unknown byte inside either extent. Four/fourteen adjacent INT3 bytes delimit
the updater, eight/nine delimit the callback. Independent direct and absolute
reference scans find no exterior interior entry. This is a bounded inventory
addition; executable inventory closure remains open.

The read-only, target-attested analyzer still reports no function at those two
entries. It independently identifies initializer43DB40's registration of
43E230 at43DB93, with owner context in chain+20 and update priority15. Canonical
bytes show the callback moving ECX to EAX and tail-jumping to43DE10; no return
adaptation or additional argument is present. Maintained source declares an
ordinary updater plus a genuine fastcall callback. Native EAX ownership emerges
from the real caller/provider link graph, without a register declaration.
Original nominal class/member names, authorship and production TU stay unknown.

## Update contract

Traverse all13 physical40h slots beginning at owner4CC. The80Ch view is shared
with popup drawing; the existing publisher's10-slot ring remains a separate
prefix. Nonzero active bytes are eligible, including values other than1.
Inactive slots remain untouched, without dereferencing their timer scale pointer.

For each active slot, first store Y minus `g_AnimationTimeScale * 0.5`, evaluated
with the native double half constant. Preserve X/Z and the rest of the record.
Then copy timer.current to timer.previous and use the timer's own scale pointer;
this scale need not equal the global motion scale. Near-one clock behavior is
strictly `*scale > double(0.99f) && *scale < 1.01f`:

- In that open interval, increment the current integer with native32-bit wrap
  and add double1.0 to the float fraction. Do not derive current from fraction.
- Outside the interval, add the existing fraction to the pointed-to scale,
  narrow the sum to float, then truncate that stored float to the signed current
  integer. Preserve the native operand order.

Neither branch initializes the timer, validates the scale pointer nor changes
its flags. A scale pointer aliasing Y observes the Y store performed earlier.
After updating, clear active only if the signed current value is greater than60.
At60 the slot remains active; once cleared it no longer moves or ticks on later
updates. Return1 after traversing all slots. No geometry, sprite, digit or queue
operation occurs in this owner.

The timer is expanded locally in this native body. Its maintained private inline
helper repeats the observed near-one operations without changing the separate
464A80 owner or shared timer headers. That standalone source/TU frontier remains
independent; no historical timer cohort is selected for this new owner.

## Scoped verification

The updater and callback share their two-source caller/provider graph and an
independent-input root that exposes the actual callback address. Changes to
these actual inputs select exactly these two units. The older drawing source,
its callback and the ASCII units do not consume ActorPopupUpdate.hpp and are
not changed by this addition. Shared physical popup layout changes would select
its actual direct consumers separately.

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-actor-instruction-popups \
  --unit actor-popup-update-callback
scripts/repo-python scripts/compare-linked-function.py --unit update-actor-instruction-popups
scripts/repo-python scripts/compare-linked-function.py --unit actor-popup-update-callback
scripts/repo-python scripts/test-actor-popup-update.py
```

The real-CRT source driver executes the actual updater and callback without
renderer fixtures. Cases include active slots10/11/12 and all13 at once,
noncanonical active bytes, untouched inactive storage and owner/VM bytes,
separate motion/clock scales, both exact near-one thresholds and adjacent inner
floats, fraction/current desynchronization, zero/negative scales, truncation
rather than floor,60/61 expiry, integer wrap, scale aliasing Y and redzones.
It does not execute original-game frames, prove every nonfinite/out-of-range
input or establish portability.


## Complete comparison checkpoint

The complete162-byte updater has all5 fixed fields at the native offsets and
only two byte differences,104/106. Native slow update loads fraction then adds
the pointed-to scale; candidate loads the scale then adds fraction. All other
bytes, including FPU constant residency,13-slot traversal, Y/previous/current/
fraction/active stores, stack homes and EAX ownership match. Plain addition in
either source operand order and compound assignment generate identical full
code; do not repeat those three forms. No masked acceptance or equal-size credit
is assigned. Recover the original timer expression/member/TU context before
adding arithmetic variations; no volatile spill, fake ABI or padding is kept.
Native out-of-line464A80 itself loads scale before fraction at464ABB/464ABD,
so the binary contains both operand orders. The actual shared timer member/API
and inlining context, rather than a universal addition spelling, remain open.

The callback is complete exact in its own cold primary PE/MAP/PDB comparison:
all7 bytes and the sole EAX-updater tail binding to43DE10 replay with zero
differences. This does not grant the updater or the standalone464A80 timer
owner exact credit. The real-CRT examples pass; original-game runtime behavior
and nonfinite operand payload behavior remain separate from those examples.
