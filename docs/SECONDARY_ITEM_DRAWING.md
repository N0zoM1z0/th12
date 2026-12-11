# Secondary item pool drawing (00427230)

The complete335-byte owner is called by the retained-pool draw callback
through its tail at004273D8. It visits the first 0xA58 (2648) records,
not the full 2664-record allocation. It skips state-zero records and
records whose primary VM lacks flag1. For an eligible record, the
primary position receives item X+32+192, Y+16 and Z, and the secondary
position receives the same vector. If the resulting primary Y is less
than 8, the secondary Y is set to24. The native alpha computation uses
the rounded difference from8 and the actual 1/32 and255 double
factors, truncates to a signed integer and stores its low byte (the
source uses the pinned VC9 unsigned-char conversion). No added clamp
to zero or absolute value is justified. The >=32 comparison chooses
255, although ordinary ordered inputs on this branch give a negative
difference. The native unordered Y path draws the primary VM. The
selected VM is drawn via the real DrawSceneAnimationVm body; only
afterward is the record's +9B8h selector written to1 (secondary) or0
(primary). Skipped and last16 records are untouched. Result is1.

A first full implementation used the allocation bound and a pointer-end
loop (366 bytes); the loop count was corrected to the observed 0xA58
before retention. An ordinary remaining-count loop and local reference
to the primary position recover the native EDI record and ESI Y-field
cursor, complete335-byte extent and floating-point arithmetic. The
selected cold PE/MAP/PDB contribution has all13 fields role-bound
and69 differing positions in the shifted-field diagnostic. Strict
comparison rejects the differing linked-field layout. The maintained
DrawSceneAnimationVm body participates in the selected link; its
transitive unresolved dependencies use the existing non-runnable
address-anchor harness, not replacement implementations. Its candidate
renderer is passed in ECX rather than the native stack word. The
remaining differences include vector transfer scheduling, two draw
call ABIs and the loop tail. No exact or original runtime claim.

## Focused source execution

The real-CRT fixture `scripts/test-secondary-item-drawing-and-tween.py`
checks active/inactive/disabled items, the ordered Y=8 boundary, the
secondary VM position and low-byte alpha conversion, draw selection,
post-draw marker writes and the excluded final16 records. A test-only
renderer observation boundary records the actual VM pointer and old
marker, and returns a failure value to demonstrate that the marker
write still follows the draw. The non-runnable comparison context
continues to link the actual maintained renderer body. This fixture
does not execute that renderer or establish original-game runtime
equivalence. All examples pass.

## Item animation rebind dependencies (004061E0, 00427B00)

The separate 41-byte 004061E0 helper receives an existing VM, file and
script. The actual 004264CB call passes the primary VM of an item and
the file selected from the secondary host. It resets the VM, writes
0x10 to its bytes49Dh then49Ch, and binds the supplied script. The
72-byte 00427B00 owner selects the same host file, captures the item
type, sets state2 and binds the primary VM to type+A5h after the same
reset and byte stores. It returns0. The original incoming reference
for the latter remains open. Both source owners reuse the real
Reset and BindScript providers, not replacement routines.

The selected cold bounded provider graph produces30/native41 and
70/native72 bytes, respectively. In both cases all external destinations
are role-bound, but the compiler gives BindScript a private register
interface instead of the native file-thiscall with two stack arguments.
The first wrapper becomes a tail call. The revised explicit host
snapshot in the second matches the native early global read; remaining
register allocation and the native call sequence are unresolved. No
exact credit or original runtime proof is claimed.

## Complete rendering-provider context and native countdown loop

The maintained diagnostic now includes the established full rendering
provider set from the reference drawing unit, including the two
normal-COFF math providers. The selected full graph restores the native
EAX VM / stack renderer interface on both draw calls (337/native335
bytes and63 diagnostic differences). The initial cold build timed out
after21 support objects; compiling the remaining eight and linking
the retained objects completed the selected diagnostic. No cold
receipt is issued for that interrupted run.

Express the known nonempty 2648-record traversal as a do-while with
the state/flag guard inside, increment the item pointer before
decrementing the remaining count, and keep the position field view.
The selected primary-TU relink now produces335/native335 bytes with
all13 fields role-bound and31 diagnostic byte differences (was69
in the small provider graph). The two draw calls and countdown tail
match their native relative locations; remaining differences include
initial cursor/count instruction order and vector-load/compare/store
scheduling. Early comparison and local-copy trials did not improve
the result. This is an incremental diagnostic, not strict exactness.
The existing item/tween/value real-CRT source fixture passes again
with the new traversal, still using its test-only rendering observation
boundary. Full original-game rendering is not validated.

## Ending-controller item transition (004271C0)

The complete104-byte owner is called at00425CC9,00425F31,00425FF2
and0042624B from the large item update owner. The controller timer
current must be at least60. Mode -1/1/2/3 permits types1 and2, whereas
mode0 and out-of-range modes return0. On success it writes state7,
clears both velocity components and the float at9BCh, then returns1.
The latter word is confirmed as a float by 00425F3E/00425FCB; the
older factory projection retains its historical opaque integer name.
No controller-null check is added, and callers' independent +2Ch
enable check is not moved into this owner.

An early negative-time return and grouped switch emitted80 bytes
without the native table. The positive-time block and explicit mode0
return produce the full five-entry switch and native common failure
return. Fresh cold PE/MAP/PDB comparison verifies all104 bytes, the
controller global and six local linked fields (table address plus five
entries). No original nominal source declaration is asserted.

The focused `scripts/test-item-ending-and-value-events.py` real-CRT
fixture checks the item ending transition across56 combinations of
frame59/60, modes-2..4 and types0..3. It verifies the return value and
the entire item record, including unchanged ineligible records. All
examples pass. The subsequent item rebind normal-COFF BindScript
experiment restored the stack arguments but changed the Reset and
wrapper receiver registers; the prior maintained recipe was restored.
The three drawing snapshot/early-comparison variants were also worse
than the existing31-difference diagnostic and are not retained.
