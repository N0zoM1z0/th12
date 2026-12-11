# Session value animation events (004214B0)

The reviewed 473-byte owner is called by 004270B0, 0044A2D0 and
0044A8A0 (004271A7/0044A35F/0044A93D). It uses the existing session
host's four auxiliary animation slots at 54B8h and cursor at 6788h.
Starting with cursor+1, it sends the three queue values at settings
+0Ch/+10h/+14h plus10 (narrowed to signed16 bits) to successive slots,
wrapping subsequent indices at4 to1. The first index is not clamped
and the cursor is not advanced in this owner. Each notify calls the
existing optional VM callback before writing the event, then executes
the script. Selection0/1/2 sends an additional event17 to the
corresponding slot and executes it again. Negative selection exits
after the three regular updates. Nonnegative selection creates
script81 in layer23 using host+6D44h, null position and flags0,
looks up the returned ID, and sends selected+7 followed by the
selected queue value+10, executing after each. No extra missing-VM
check or selection clamp is invented. The three-value queue and
normal selection range are inherited from the known callers; the
original nominal declarations are not proved.

The natural source reuses SessionHostStorageView and SessionValueQueueView.
The bounded factory/lookup context includes the actual maintained
creation and lookup bodies; transitive services including the interpreter
remain address-anchor obligations in this diagnostic, not executable
implementations. The selected cold candidate owns471/native473 bytes
with all15 links bound in the shifted-field diagnostic and351 differing
or missing positions. The first two event/cursor calculation sequences
exchange EAX/ECX; the native extra stack word and creation argument
order remain open. Explicit queue-value locals generated identical
code; premature short narrowing and scalar ID conversion were worse
and are discarded. Strict extent rejects; no exact credit.

## Focused source execution

The same item-ending/value-events fixture uses actual optional VM
callbacks and the maintained FindAnimationVmById provider. It covers
negative selection, all three highlighted slots, cyclic cursor wrap,
untouched slot0/cursor, callback-before-store ordering, and queue
mutation before a later slot's event reload. The test-only interpreter
and factory observation functions check every event/VM pair and the
actual effect parameters, not the full interpreter or allocation.
All source examples pass with the pinned real CRT. These observation
boundaries are separate from the non-runnable comparison graph.
