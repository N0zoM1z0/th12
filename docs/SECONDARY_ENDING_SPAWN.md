# Secondary ending startup

`BeginSecondaryEndingController` at `0x0044A8A0` owns 703 bytes through the
RET at `0x0044AB5E`. Its sole direct caller is the live owner update at
`0x0044A4C8`, supplying the controller in ESI and the mode in EAX. The call
at `0x0044A916` is one of the ten direct calls of the shared actor creator
`0x00412990`. Boundaries are reviewed independently; original authorship and
nominal source types remain indeterminate.

The one-shot gate is owner +2Ch and is set before constructing the actor.
Modes 1–3 select Red, Blue and Green; -1 selects Rainbow. The four initial
counter values at `0x004B33F0` are indexed by the signed quotient of session
settings +8 and +94h, not their remainder. The adjacent table at `0x004B33E0`
contains the four script-name pointers. The zeroed 50h creation block uses
position `(0, 128, 0)` and the selected counter. The setup captures the
actor's ID and installs the actual ending callback before refreshing the
session's value display and creating the type-2 pulse at the original
creation position.

The first host animation is script 82 on layer 23. The returned ID is looked
up and the VM's callback is notified with 7–10 before storing the event.
The controller then resets the timer, queues sound 52 and pans sound 54 by
the **live actor's** X. Script 207 is bound and published to the primary back
list at the live relative XYZ offset, under the slot-9 lock when enabled.
This publication's ID belongs at owner +3Ch. Only after publishing it does
the owner clear its factor and counts and create the two host animations,
134 and 136, reloading the live host. Their IDs land at +40h/+44h. The
last write sets the 720-frame end marker.

## Selected comparisons

The first standalone primary contribution was 677/703 bytes. With the
actual outer update and its registered callback, the 677-byte result
recovered ESI/EAX and the native 60h frame and 50h creation-block home.
It carried all 13 direct calls and 23 of 24 absolute roles; LTCG folded one
host load into the refresh provider. The selected cold recipe now uses the
ordinary stdcall refresh compiled as normal COFF, recovering the missing
host operand and reaching 692/703 with all 37 field roles. Strict extent
rejects. The zero and mode registers, publication result storage and
generic factory call ABI still differ.

Adding the actual startup body to an affected retained-object dispatcher
relink retains 17,628/17,740 bytes, all 143 ordered classes and 835/836 fields.
The integrated creator keeps 582/582 bytes and still swaps the native
zero and one registers. These are diagnostics, not new exact ledger entries.

## Actual update and sprite bank

`UpdateSecondaryEndingController` at `0x0044A2D0` owns 537 bytes. It starts
when the value queue reaches phase 3 with a nonnegative reset field. While
its actor exists, the update flashes the three value sprites at signed
frame-modulo-16 residues 1 and 9, rescans the live master list after that
call, and sets the actor's counter flag if the session host retains an
animation. The frame-420 trigger for a newly started 720-frame countdown
uses the live threshold or an occupied master slot to select script word
999, and writes -999 only before the threshold when no slot is occupied.
The active path pans sound effect 54 using the actual `SetPan` COM slot,
follows the actor with the published marker, and rotates its script-206
child by the current factor times `2*pi`.

When the actor disappears, it clears the actor and the first five queue
words (not the reset or last-match fields), stops effect 54, refreshes the
host, releases the marker and sends event 1 to the two host animation IDs.
This early return advances the timer without decrementing the notification
countdown. The other paths decrement a positive notification duration and
then advance the timer.

The first cold update was 520/537, native EAX input and one missing host
load. The normal-COFF refresh relink restored all 32 field roles. Adding
the actual release and variable animation-event caller restores the signed BX
event input. A fresh selected cold build confirms 536/537 with all 32 fields
and 13 direct calls; the shared producer still gives a zero-difference
callback. Register saves and call scheduling differ in the update; neither
larger owner earns exact credit.

The registered callback at `0x0044A860` cold-matches all seven bytes:
ECX to EAX then a tail jump to the actual update. The one linked field
binds `0x0044A2D0`. Its only absolute entry is the initialization store at
`0x00449FE2`; seven leading and nine following INT3 bytes separate it from
its neighbors. The sprite bank at `0x00421690` also cold-matches all 174
bytes, with four absolute fields and three calls bound to the real
`BindSprite`. The existing controller update at `0x0044A2FD` is its sole
direct caller. There are no exterior interior entries or absolute references
to that extent. Both origins remain indeterminate.

The focused real-CRT fixture runs the actual list publisher, ID lookup,
controller timer, sound queue and Win32 lock, with test-only substitutions
at the external actor, effect, animation and audio-buffer boundaries. It
checks both lock modes, all four mode/counter selections, live host
replacement, callback/event order, XYZ placement, IDs and the reentry gate.
It also drives startup from the registered callback, checks the live marker,
pan, sprite wrap and frame threshold, and verifies lost-actor cleanup order.
It does not execute shipped scripts or prove game runtime equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit begin-secondary-ending-controller
scripts/repo-python scripts/compare-linked-function.py --unit begin-secondary-ending-controller
scripts/repo-python scripts/build-match-unit.py --unit update-secondary-ending-controller
scripts/repo-python scripts/compare-linked-function.py --unit update-secondary-ending-controller
scripts/repo-python scripts/compare-linked-function.py --unit session-owner-4534-update-callback
scripts/repo-python scripts/build-match-unit.py --unit refresh-session-value-animation-sprite-bank
scripts/repo-python scripts/compare-linked-function.py --unit refresh-session-value-animation-sprite-bank
scripts/repo-python scripts/test-secondary-ending-spawn.py
```

## Controller-relative away angle (0044AB60)

The complete 155-byte owner validates the controller's ID in the secondary
master's active actor list. A match uses the controller's own live actor
position, not the validating list entry. The supplied point minus that
position forms the two rounded deltas; coincident XY returns pi/2, and
zero or missing IDs return zero. The aligned local float pair and rounded
atan2 result reproduce the original private EDX/ESI inputs in the selected
VC9 LTCG graph. The complete cold receipt-bound replay passes all three
fields and 155 bytes with zero differences. The real-CRT controller math
fixture additionally checks the opposite item-angle direction, independent
validation actor, coincident point, cardinal directions and missing IDs.
