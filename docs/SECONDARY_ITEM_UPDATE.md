# Retained item pool update

The registration routine at `0x00425940` installs the update callback
`0x00427380` at priority 22. The callback takes the pool in ECX and returns
with plain `RET`. When the dialogue session exists, it reads the word at
`+0x60` (not the session's first flags word). Any set bit in `0x405` skips the
update and returns 1. Otherwise it passes the same pool on the stack to
`0x00425C20` and returns that worker's result. No pool check or additional
pause mode is introduced.

## Callback ownership and comparison

The 50-byte extent `0x00427380..0x004273B1` includes both return paths. It
follows the independently reviewed draw owner and a single `INT3`, and ends
before another `INT3` gap. A target-attested read-only span review decodes all
50 bytes, finds no external interior references, and identifies the registered
pointer in the instruction at `0x00425984`. An unaligned whole-file absolute
scan identifies its sole literal at `0x00425987`; a raw executable `E8`/`E9`
scan finds no other entry or interior transfer candidate. Origin remains
indeterminate; registration does not prove the original declaration or TU.

`src/SecondaryItemUpdateCallback.cpp` supplies the complete callback. The
selected VC9 registration graph emits 44 bytes, preserves the checks and both
returns, but keeps the pool in ECX until pushing it. The native body saves
ESI and uses ECX as scratch instead of EDX. The two linked operands bind the
live dialogue singleton and the actual update-worker entry. Strict comparison
rejects the unequal extent; this is not an exact owner. The independently
accepted registration recipe is not replaced. No anchor executable is run.

```bash
scripts/repo-python scripts/build-match-unit.py --unit session-retained-pool-update-callback
scripts/repo-python scripts/compare-linked-function.py --unit session-retained-pool-update-callback
scripts/repo-python scripts/test-session-retained-pool.py
```

## Complete worker source and codegen frontier

`0x00425C20..0x00426FEF` is the 5,072-byte update worker. The native callback
uses its stack-pool `RET 4` interface. The worker clears pool counters
`+0x666FDC` and `+0x666FD4`, then walks **2,664** records starting at `+0x14`,
with stride `0x9D8`. Unlike the [draw pass](ACTOR_DROPS.md), this includes the
final sixteen records. State zero skips a record. State 5 decrements the dword
at item `+0x9C0` and, once it becomes negative, resets/rebinds the primary VM
using `type + 0xA5`, sets state 2, and skips the rest of the update for that
record. The terminal path returns 1.

For the falling state-1 and state-2 paths, multiply all three velocity
components by the live time scale and round each product to float before
adding it to position. The falling acceleration is the double promotion of
`0.03f`, not an exact double decimal. The state-1 homing test reads reference
mode `+0xA28` and Y `+0x980`, or the host word `+0x6D30`; on entry into homing
it copies the float at `reference.data + 8` into item `+0x9BC`. That item field
is a speed in these paths, not an integer counter. The ending-homing path
uses a separate angle provider and compares the float-rounded squared distance
against 324 before triggering collection (sound 38 then the ending service).

`src/SecondaryItemUpdate.cpp` supplies the complete worker. The three native
jump tables select pickup type (18 slots at `0x00426F7C`), value-effect type
(six at `0x00426FC4`), and ending bonus mode (five at `0x00426FDC`). Movement
state is an ordered condition chain, not a fourth table. Reference state 2
bypasses both contact rectangles; the outer rectangle otherwise uses live
replay-input bit 8 and can put a falling item into state 4. State 6 has its
own bounce, timeout and release path. For types 13–15, the 90-frame event
and 150-frame type rotation use the secondary timer; a near item can
subtract from both timers before that test. Equal queue partners publish
script 211 with events 7, 8 or 9 for value classes 1, 2 or 3; the other
complementary pair uses event 10. Ordinary
collection deactivates the record, queues sound 38 and signals event 1.
The surviving path runs each enabled embedded VM and writes the separate
effect's offset before advancing time and incrementing the pool count.

The native code has 87 direct calls to 33 targets, including two calls to the
animation VM and six each to creation and release. In the earlier callback
comparison graph, the complete worker was **5,064/5,072 bytes**, with 160/162
absolute fields and 87/87 direct calls. The input paths share the native
state/speed write after each tests its own rectangle: the earlier duplicated
conversion emitted 5,096 bytes and one extra `3.0` operand. The role audit
still finds two folded release sites and two extra event calls. Expanding
pair selection into separate match and mismatch branches did not change the
selected metrics. Explicitly sharing event 10 in the earlier worker folded
two creation sites as well and is not selected. The aligned local extent is
`0x84/0x8C` and the item cursor is ESI instead of EDI. Strict comparison
rejects the extent. The address anchors are not runtime providers.

A receipt-checked relink with the real ending angle and transition emits
5,048 bytes and 157 absolute fields. It recovers the worker's EDI cursor
and native ESI angle argument; the transition contribution replays all 104
bytes and seven fields. In that graph the angle itself is 149/158 bytes:
VC9 removes its aligned stack setup and uses EBP-relative float homes. This
does not replace the exact independent angle recipe. Adding the actual
primary binder, reset and script binder to the earlier worker was also a
control: it gave EBX, not EDI, for the item cursor and 38/41 bytes for the
binder. Compiling the ordinary script binder in a normal COFF TU restores
its stack VM/script inputs and gives the item binder 39/41 bytes in the joint
worker graph, but Reset still takes ECX instead of ESI. The worker is still
5,048 bytes. Linking the actual release and lookup providers into the ending
graph likewise leaves both missing release sites folded, even though the
66-byte release contribution independently replays with zero differences
there. The folded paths are not explained by the unresolved release anchor.
Keep private ABI comparisons bound to their caller graphs.

The call at `0x004268AB` passes item position in ESI to `0x0044AC00` and
uses its x87 result as the angle for `SetSecondaryItemVelocity`. That helper
validates the ending controller's secondary actor ID against the master list,
but computes the angle toward the controller's separately stored `actor`
pointer, not the matching list entry. Both ending services have source in
`src/SecondaryEndingItemPickup.cpp`. Existing actual providers include [power
pickup](SECONDARY_ITEM_POWER_PICKUP.md), [value pickup](SECONDARY_ITEM_VALUE_PICKUP.md),
and the ending transition.

The focused VC9/CRT worker fixture uses actual timer, velocity and ending
transition sources, with observed external effect boundaries. It covers the
last slot, countdown rebind without same-tick motion, reference-state and
input gates, VM offset writes, type rotation, expiry, normal and ending
collection, and mixed ending-bonus scoring. The separate lifetime fixture
still observes callback forwarding in isolation. Neither establishes native
game runtime equivalence.

The equal-partner paths at `00426617`, `004266EA` and `004267B9` pass
signed events 7, 8 and 9. Do not reuse event 7 for classes 2 and 3. The
focused CRT fixture now checks all six item types, retention of an
existing effect without republishing, and release when the queue fills.
At the event-only checkpoint, the cold worker remained 5,064/5,072 with
unchanged field and call layout. The complete extent failed strict
comparison.

### Bind the six effects to the actual creator and event body

The worker now stores the first queue value once per arm and calls the file
member directly. The selected graph retains the ordinary registered callback,
the file-member creator with dynamic inputs, and real lookup, publication,
allocation, binding and event sources. The dynamic factory path in the probe
keeps script 211 and layer 23 from specializing the shared creator.

All six creation calls survive in the cold worker. They pass layer 23 in
EAX, null position in ECX, and flags, script, result address and file on the
stack. Event signaling uses BX and the stacked ID; the three complementary
paths now share one event-10 continuation. The worker remains
**5,064/5,072**, with 84/87 call roles and 159/162 decoded absolute fields.
No extra call role remains, but three releases collapse. The item cursor
remains ESI rather than EDI. Lookup specialization also drops a renderer
read; adding another dynamic lookup caller restores the read in controls but
increases the complete extent. No exact credit is assigned to the worker.

### Link the actual reference homing math in the worker

Use the normal-COFF geometry and drop-math objects in the selected worker
recipe. The three reference-angle sites and the four velocity-setter sites
now call their real bodies. The current cold PE/MAP/PDB contributes the
complete **106-byte** angle and **30-byte** setter, each with zero
normalized differences and all reviewed fields. The worker still measures
**5,064/5,072** with 84 calls and 159 absolute fields; its exact ledger
status does not change. The VC9/CRT worker fixture uses both actual
providers and passes vertical homing in both directions for states 3, 4
and 8 at half time scale, checking which speed field advances.

In warm controls, linking the actual ending transition preserves all four
transition calls and recovers its 104-byte body, but changes unrelated
cached reference reads and shrinks the worker to 5,012 bytes. Adding the
ending angle collapses fewer releases but adds two event calls and moves
the worker to 5,060 bytes even with both actual math objects. Neither
ending-provider graph replaces the selected recipe. Splitting state 3's
speed check to mirror the native shared tail also leaves the worker's
layout unchanged.

### Capture the effect ID after both embedded VMs

At `00426EEF`, the worker samples the live ID after both embedded VM
calls. Only a nonzero ID reads the renderer and invokes the lookup. Keep
the tested ID as a typed value through that call. With the earlier implicit
conversion at the call, LTCG specialized away the renderer parameter and
moved its read into the lookup body. The selected source restores the
caller's renderer field, EDX renderer and stacked ID, with no added
caller or recipe change.

The cold worker reproduces **5,064/5,072**, with 84/87 call roles and
**160/162** absolute fields. Complete provider replay in this PE/MAP/PDB
confirms the **79/79** lookup, **106/106** reference angle and **30/30**
velocity setter with zero differences. The lookup was formerly 86 bytes
in this graph. This does not
make the worker exact: its full role-bound diagnostic is 4,645 differences
(previously 4,628); the shifted tail, ESI cursor and three merged releases
remain. The VC9/CRT fixture checks that the second VM can publish or clear
an ID and replace the renderer before lookup; the cleared path leaves the
effect untouched and still advances the item timer.

An added dynamic lookup caller also restores the field, at 5,068 bytes;
linking the actual release alone keeps all three release merges. Separating
queue mismatch arms with named IDs recovers one or two calls depending on
which ID uses change, but worsens the whole layout. Separate live falling
height reads and homing speed reloads also increase extent or disturb
constant and reference bindings. None replaces the selected source. The
worker fixture also checks 36 invalid-pair cases across all six value item
types. Even an empty old ID is passed to release; the effect is cleared,
no new effect is created, and the item continues to tick.

Linking the actual timer-offset owner alone recovers the EDI item cursor
but grows the worker to 5,092 bytes. Linking the setter, advance, offset
and easing providers retains EDI at 5,116 bytes. In that retained-object
graph the complete 59-byte setter and 96-byte offset bodies compare
with zero differences, while the 83-byte advance retains twelve differing
bytes in its fast path. Those timer-only graphs were not selected.

### Recover the live item cursor and separate queue rejection

States 3 and 4 capture the position address for the angle call and reuse it
for the subsequent movement. The movement helper rounds each scaled
velocity component to binary32 before adding it to position. In the revised
caller graph the separate homing speed comparisons and steps retain both
native `12.0f`/promoted `0.2f` operand pairs instead of sharing one pair.

The worker now calls the actual `AdvanceStageTimer` for both the effect
and item timers. This restores the native ESI timer input and leaves the
record cursor in EDI. The ordinary binder sees the actual normal-COFF
`CaptureRuntimeSurfaces` caller: it takes ECX file with the VM and script
on the stack. This does not make its entire worker-context body exact.
The dynamic factory route still preserves all six creation sites and event
10 is still shared.

Capture the ID in the invalid-pair arm, call release, then clear the item
slot even if the callback has published a replacement. The selected layout
retains the mismatch `PUSH`/release/immediate-zero sequence separately from
the full-queue release. The three mismatch arms still share that sequence;
native has one for each pair. Timer-only, ending-singleton reload, standalone
binder and per-pair release controls either enlarge the worker or lose
linked roles; they do not replace the combined graph.

The cold graph reproduces the retained **5,076/5,072**-byte worker, with
**85/87** direct calls and **159/162** decoded absolute fields. Two releases
and two reference loads still fold; one ending-singleton load is also
missing. The first height test uses an unbound double `128.0` rather than
the native float operand. Role-bound differences fall from 4,645 to 4,545,
while the frame remains `84h/8Ch`. The strict extent check still rejects.
Complete in-graph lookups and homing providers remain **79/79**, **106/106**,
and **30/30** with no differences. The positioned binder is **228/228**
with all five fields exact; regular binding is **212/223**, and timer
advance is **83/83** with twelve differing bytes. These comparisons do not
change standalone acceptance. The VC9/CRT fixture checks states 3 and 4 at
the speed limit with both signs of a half-way Z product, and verifies that
rejection discards the ID published by a release callback.

```bash
scripts/repo-python scripts/build-match-unit.py --unit update-secondary-item-pool
scripts/repo-python scripts/compare-linked-function.py --unit update-secondary-item-pool
scripts/repo-python scripts/test-secondary-item-update.py
```

### Bind the four ending transitions and reload the collection target

The worker now links the real `TrySecondaryItemEndingTransition`. The
non-inline boundary retains all four native calls in states 1, 3, 4 and 6,
with the item passed in EAX rather than pushed for an anchor. The complete
104-byte transition and seven fields compare with zero differences both
in this worker graph and in the accepted standalone cold recipe.

State 7 captures the live position for the angle, rounded velocity step,
range test and pickup sound. The conditional speed update reads ending time
from the post-angle controller. The range test rereads the controller
separately instead of reusing the acceleration read. The VC9/CRT fixture
replaces the controller during the angle call and verifies the replacement
clock and both in-range/out-of-range targets, with both signs of the halfway
Z product. The angle and collection are fixture boundaries in this test.

The selected cold worker is **5,060/5,072**, 85/87 direct calls and **161/162**
decoded absolute fields. In addition to the EAX transition boundary, it
restores one ending-owner and one reference-owner read. Whole-owner
role-bound differences fall from 4,545 to 4,385; among equal-multiplicity
field groups, total absolute offset deviation falls from 18,163 to 7,861
(191 and 198 paired fields respectively, so not the same sample). The
frame remains `84h/8Ch`; two releases and one reference read are still
missing, and the first height operand remains an unbound double. Strict
extent rejects. The lookup, reference angle, velocity and positioned binder
keep their exact in-graph bodies. The ordinary binder and advance timer are
unchanged and nonexact in this graph.

A retained-object expression control without the named target-controller
local gave 5,076 bytes and 4,319 differences; do not attribute those numbers
to the selected cold graph. Linking the ending angle itself recovers its
native singleton load but duplicates two animation event calls. State 1
height predicate controls did not restore both float operands. Neither
control replaces the current recipe. No acceptance ledger changed.

### Restore the vector step, float predicates and box locals

The stack frame is now the native `8Ch`, with the same group of vector and
scalar homes. Source changes, each confirmed against the native listing:

- Vertical speed uses `>= 0.0f` in states 1 and 2. The native parity tests
  (`test ah,41h`) include equality; the earlier source used `>`.
- One three-component step (`operator*` returning a temporary, then `+=`)
  serves every moving state, including states 3, 4 and 7. It reproduces the
  native `fld scale; fld st0` multiply shape and the three stack temporaries.
- The height predicates load a single-precision `128.0f` and compare against
  memory. VC9 emits that only in its fast model, so the file selects
  `#pragma float_control(precise, off)` and keeps the vector step precise.
  This is a codegen reconstruction, not proof of the original switch.
- The collection box is two `CameraVector` values, not four scalars.
- The score popup has no colour local: each path passes its own literal.
- The second bonus formula keeps its scaled term in a named value.
- Effect release passes the stored word as an ID without a temporary.

The cold worker is **4,976/5,072** bytes, so strict extent comparison still
rejects it and no ledger entry changes. A diagnostic instruction alignment
matches 938 of 1,268 native instructions, up from 802. Linking the reference
angle helper with LTCG gives the native `sub esp,8` argument reservation but
moves its pointer argument from `ECX` to `EAX`, so the helper stays a normal
support object. Still open: the shared cancel tail lands after state 7
instead of state 4, native keeps zero in `EBX`, and several commutative adds
load their operands in the other order.

The worker graph now also links the real score popup, sound enqueue, score,
graze, setting, stock, power-pickup, value-pickup, stage-timer and animation
event owners. LTCG then assigns most native register arguments: the aligned
count rises from 938 to **1,003** of 1,268 and the size to **4,996/5,072**.
The popup owner stays a normal object, and the reference-emitter refresh stays
external; linking either with LTCG propagates its single argument away.

The link context now also calls the stage-timer offset, score popup and
emitter refresh with variable arguments, as other owners do in the shipping
program. Without them LTCG treats this worker as the only caller and folds the
arguments into the callees. The cold worker becomes **5,012/5,072** with 1,261
of 1,268 instructions present and 152 differing hunks, down from 161.

Further source forms confirmed against the native listing: state 2 sets the
state before reading the reference speed, the life-fragment amount is a local
assigned by a branch, the small score bonus calls the score service directly,
and both retention boxes are negated exclusion tests on an integer focus flag
(`(focused && !outside) || (!focused && !outside)`). The cold worker is
**5,044/5,072**, 1,267 of 1,268 instructions, 1,020 aligned. What remains is
mostly register assignment (zero in `EBX`, position pointer caching, the
argument reservation around the angle call), release tail merging, and the
position of the shared cancel block.

Writing the state before the reference speed on the state-2 drop path keeps
the worker at 5,044 bytes; the reverse order merges one tail too many and
drops it to 5,012. Building the popup owner as `/GL` now that it has a
variable-argument caller gives the native amount-in-`EAX` convention, with
1,264 of 1,268 instructions present.

### Ending angle and collection services

The cold `secondary-ending-item-angle` owner replays all 158 bytes and four
linked fields with zero differences. Accessing X and Y through the captured
actor pointer retains the native displacements; the position reference form
rebased the pointer between the loads and emitted 160 bytes. Keep the ESI
position input, aligned rounded deltas, and the distinction between no
validated actor (0) and coincident positions (float pi/2). The actual
`0x004268AB` call and the two INT3 gaps were rechecked against the target;
there are no other incoming or interior candidates in the raw pointer/branch
scan or read-only span review. No nominal source type or authorship is proved.

`CollectSecondaryEndingItem` at `0x0044ACA0` updates the appropriate counter
before testing saturation for types 1 and 2 (the counters swap in mode -1).
Enabled modes add `0.032f - signed(stageVariant) * 0.002f`, using double
arithmetic over the promoted float constants. Types 10–12 add promoted
`0.1f` without a counter change. At saturation, write factor 1, queue sound
48, signal event 2, then reread the mode to choose the actual item creation.
An unrecognized type still tests the existing factor. NaN does not trigger
saturation effects. The native owner includes its selector map and four
destination tables. Two apparent exterior pointer hits at `0x0046CA7A` and
`0x0047ED6E` are overlapping opcode/displacement bytes of other calls.

The selected collection owner is 512/600 bytes with 29/47 decoded fields:
three native mode tables fold. Explicit counter stores in place of the selected
counter reference grow the diagnostic owner to 520, but do not restore those
tables. The angle still replays zero differences in that control. Strict
comparison rejects the selected collection extent.
The focused VC9/CRT ending-math examples pass the angle ID gate, coincident
positions, counter selection, finite saturation and NaN, and sound/event/item
ordering. Collection's three effect providers are fixture boundaries in that
driver, not substitutes in maintained source.

```bash
scripts/repo-python scripts/build-match-unit.py --unit secondary-ending-item-angle --unit collect-secondary-ending-item
scripts/repo-python scripts/compare-linked-function.py --unit secondary-ending-item-angle
scripts/repo-python scripts/compare-linked-function.py --unit collect-secondary-ending-item
scripts/repo-python scripts/test-secondary-ending-controller-math.py
```

### Angle call convention and source forms, 2026-12-23

Three changes keep behavior and move the fast graph to 5,028/5,072 bytes with
1,262 of 1,268 instructions, 1,063 aligned: the reference speed is read
straight from the configuration record (the value-returning inline helper
forced an extra x87 spill and reload), the adjustment sum is signed (native
`sub eax,4`), and the minimum score test is `score <= 0` (native
`test/jg`). Writing each state's cancel tail out in the arm, or each score
tail, moves the merged pickup block and is worse.

The `sub esp,8` before `SecondaryActorReferenceAngle` is unresolved. A small
LTCG program reproduces both halves separately but never together: a `/GL`
callee with no unaligned caller gives callers the native reservation and drops
its own `and esp,-8`; any unaligned caller (virtual, address taken or a
normal object) restores the native prologue and `ECX` argument, and the
reservation disappears. Native has both, and its four angle functions keep
the prologue even where the only caller is aligned. No compiler or linker
switch tried, inline or COMDAT form, double local in the outer callee or in
the caller changes this.
