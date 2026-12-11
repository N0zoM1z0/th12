# Item value pickup (004270B0)

The complete 262-byte owner receives the item in ECX and selector in
EAX at the three actual 00425C20 call sites (00426C43/54/65). It reads
the existing three-value queue count at settings+18h. When already
full, it increases settings+38h by100000 using a wrapped 32-bit add,
clamps to the signed upper limit at+B4h, publishes value1000 with
color FF80FF80 at the item's position, and returns0. Otherwise it clears
flag1 of both existing item VMs, creates script selector+201 in layer23
with no position and flags0 using the host file, and pushes selector+1
into the actual value queue. Phase4 adjusts the captured slot index down
by one. The returned VM is looked up and configured with the item's
primary VM position as initial endpoint, (52+21*index,440,0) as target,
duration15 and mode4. Finally the existing host receives the selected
value animation refresh. No missing-VM check is invented.

The actual queue, refresh, position tween, factory, lookup and popup
source bodies participate in the bounded comparison context. The
initial 253-byte candidate specialized the refresh host input to
the global, losing its independent load. An independent host call
restores both native stack arguments and all18 linked fields. The
item-first ordinary interface restores the native EAX selector/ECX item
input roles without asserting an original nominal declaration. Fresh
selected cold candidate259/native262 bytes,240 positional differences
in the shifted-field diagnostic; strict extent rejects. Remaining
issues include delayed EDI save, early return ordering, creation
private argument convention and floating target scheduling. No exact
credit or full runtime claim.

## Focused source execution

`scripts/test-item-value-pickup-and-cross.py` executes the new pickup
with the maintained queue Push, RotateSessionValueAnimations, value
animation refresh, VM lookup and position tween providers, using the
pinned real CRT. The full-queue examples check the ordinary addition,
upper cap, unchanged queue and flags, and exact popup arguments. The
first-value and phase4 rotation examples verify slot adjustment,
initial/target/control vectors, duration/mode and the complete sequence
of regular, highlight and effect events. Factory, interpreter and
popup are explicitly test-only observation boundaries; the comparison
recipe retains the actual maintained sources for creation and popup.
The examples pass, but do not establish original-game runtime parity.
