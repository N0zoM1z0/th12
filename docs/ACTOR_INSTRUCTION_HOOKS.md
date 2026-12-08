# Actor instruction state callbacks

The eight observed callbacks now have complete first source bodies. Track
41BF50/193 is cold complete exact; the other seven retain codegen frontiers.
Source availability, complete native comparison, concrete family execution and original/reconstructed runtime parity remain separate.
The current source mappings and complete recipes are authoritative; generated
progress remains the count authority.

## Receiver and tables

Native tables4AF0FC/4AF118/4AF120 contain observed pointer runs of seven/two/two
words, including each zero entry. The six update entries are41AA70,41B5F0,
41B740,41BB40,41BD20,41BF50; damage is41ABA0 and contact is41B4D0. Each receives
the state in ECX and returns an integer in EAX with RET. The updater tests the
update result, consumes damage, and ignores contact's zero result. Dispatcher
opcodes529/530/531 install entries;534 invokes an unchecked update entry.

`SecondaryActorConstructionState::InstructionHook` is an actual member pointer,
not a fake free-function ABI. VC9 normal COFF verifies its four-byte size and
unchanged1774h state/27B8h actor layout. The actual table source has44 bytes of
data with offsets0/28/36 and relocations to the eight maintained members.
This establishes the reconstruction model, not the original nominal type,
complete original array bounds or canonical product data placement.

Source is divided by dependencies: query/score in
`SecondaryActorInstructionHooks.cpp`, contact/damage in
`SecondaryActorContactHooks.cpp`, and emission/laser families in
`SecondaryActorLaserHooks.cpp`. The first monolithic draft exposed unresolved
concrete laser providers even in an otherwise independent normal-COFF leaf
runtime link. Separate owners let real providers be tested without substitute
callbacks or a fixture virtual table. Original TU partition remains unknown.
The actual dispatcher and updater diagnostic contexts include all three groups
and the real table source.

## Contracts

- Pull41AA70 traverses exactly2000 records, excludes the sentinel, and accepts
  active-bit1/state1 only. Ordered distance<128 invokes the actual SDK Vec2
  normalization; strength is(128-distance)/4800. It adds XY velocity and stores
  float atan2, preserving Z velocity and scalar speed. Float math overloads
  retain the native repeated result rounding; equal size alone is insufficient.
- Track41BF50 stops at the first active/state1 record whose+50C matches state+244.
  No match returns signed frame>=20. A match resolves animation0, sets VM flags8,
  and writes distance at VM+58, preserving+40/+44. Both it and the other animation
  consumers clear a failed ID then still dereference the missing VM, as native.
- Score41B5F0 captures Ascii before updating a parent's state+248 counter. Mode1
  copies that counter to state+240, increments with32-bit wrap, reloads the parent,
  resets values>=15 and adds the selected raw score/10 with the real upper cap.
  The actual variadic queue receives projected world XY(+224,+16), raw Z and%d,
  colorD0FFFFFF, scales2, font5, mode/alignment0 and option+18F9C=1. Afterwards it
  reloads global Ascii, restores scales1/mode/alignment1/font0/option0/color-1.
  Full queues still format first. The fifteen live score values at4B2F48 are
  now supplied by `SecondaryActorHookData.cpp`: 100,100,100,50,150,100,100,50,
  50,100,150,100,100,50,300. The native format at49F484 is `%d`; the bounded
  leaf test now links these production data rather than synthetic substitutes.
- Ring41ABA0 resolves animation0, sets VM flags4 and angular span from the signed
  counter ratio, then invokes actual damage at31 successive polar samples with
  sizeXY16. It normalizes the angle after every sample, including the last.
  Wrapped accumulation is compressed above30, again above70, and capped at80.
- Contact41B4D0 first classifies the polar24 offset with circle radius40, then
  classifies the state origin as a rotated width/length rectangle. Each near2
  result independently checks live flags200 and signed frame%3==0, and invokes
  actual graze with the live reference position. There is no once-per-frame
  latch; both calls can graze. Real inner-contact state transitions are retained.
- Split41B740 directly clears request0 without invoking the request constructor:
  descriptor23, unknown1FE=1, pattern0, one column/row, sounds22/40 and flags83.
  It samples each laser every14 units, alternates left/right targets rotated
  ±3pi/16, sets the actual move/filter/control records, and emits through the
  maintained recursive consumer. Control9's first-sample flag is then cleared.
  It calls real virtual Transition(0,0), reloads the global owner, and follows
  its possibly changed cursor. It does not cache next before the callback.
- Create-lines41BB40 clears the1E8h settings and1B0h controls independently,
  scans2000 active/state1/control9-marked records and reproduces the inlined
  line-only factory. It preserves count<256, serial wrapping/signed minimum,
  actual new/constructor, link/publication before Slot04 and serial reload after
  that virtual call. Lookup then writes originXY at+454/+458. Full/failure paths
  can still dereference null; no new guard or fake base method is supplied.
- Scatter41BD20 directly clears request7, sets descriptor7/pattern1/one column/
  row/sounds22/40/flags83, and filters by signed third-time>=parameter0. Every
  emitted sample uses two actual RandomNext32 calls: signed unit/pi/56 angular
  jitter and unsigned unit speed increment. It rereads live spacing and length
  after emission, then invokes Transition and follows the reloaded cursor.
  Zero/negative spacing is not clamped to make unsafe input terminate.

The polar primitive writes eight bytes. Native ring/contact/laser local frames
also read or advance a third component whose initializer is not established.
The source deliberately does not manufacture zero Z. Stack lifetime, nominal
vector types and any observable third-component dependency remain explicit
semantic obligations; bounded XY examples cannot establish original parity.

## Complete comparisons

All native extents decode completely and are reachable from their entries.
Pull/ring/contact/score/split/create/scatter/track have respectively
90/112/80/75/265/119/140/61 instructions. All entries have CC neighbors. Fresh
whole-text raw E8/E9 scans find no exterior interior branch. Whole-file pointer-window scans
have only instruction splices or unaligned numerical/data windows for split/
track:443E86/45E9CD cross instructions,499223/4A41CD cross data words, and
4A3E01/4B3365/4B3369 cross float24 constants. None is an established code
pointer. Existing mapped-reference boundary review and indeterminate origin
classifications are retained.

The following retained cold O2/Ob1/GL results correspond to the previous
committed source/recipe checkpoint. Output families and receipts are intentionally
removed at transfer; cold-build a selected unit before comparing again. Each
recorded comparison covers its complete primary PE/MAP/PDB contribution.
All uniquely identified fields are replayed through actual symbols; the single
anonymous folded pi address in scatter is left unchanged, never masked. Full
differences include the complete longer extent, missing and extra bytes.

| Owner | Candidate/native bytes | Bound/candidate fields (native) | Full differing/missing/extra positions |
| --- | --- | --- | --- |
|pull-nearby-session-records|291/291|7/7 (7)|264|
|compute-actor-ring-damage|362/348|12/12 (12)|294|
|check-actor-hook-contact|278/280|11/11 (11)|267|
|publish-actor-hook-score|289/325|12/12 (14)|281|
|split-actor-hook-lasers|977/1018|25/25 (26)|946|
|create-actor-hook-lines|525/476|12/12 (10)|474|
|scatter-actor-hook-lasers|498/550|13/14 (17)|479|
|track-actor-hook-record-scale|193/193|4/4 (4)|0|

The current `PullNearbyRecords` source uses a typed motion cursor anchored at
`position.y` and a separate `SessionActorFileRecordView *` record cursor. The
active bit is read through `EmissionFields(record).flags`; the record advances
by its declared stride while the motion cursor advances by the same observed
9F8h stride. World-position reads remain state-relative instead of being
materialized through a second origin alias. Compile-time layout checks pin
velocity at cursor+8, angle at+18, state at+72, and cursor extent at+74. The
selected current candidate is266 bytes against the291-byte native owner. Strict
complete-owner comparison therefore rejects it before issuing a receipt; the
older291/291 row above is a historical baseline, not the current build. The
bounded hook-leaf and nearest-actor source tests pass, but this source remains
nonexact.

Track193 passes strict complete ownership, all four fields and every byte.
Pull's equal-size field layout still rejects; the other six reject their full
owner sizes. Ring/rectangle spill and ABI scheduling, score inlining, laser
local frames and allocation/EH remain explicit frontiers. No
masked diagnostic or partial owner can enter the exact ledger. The first
monolithic score284/325 context is superseded by the retained independent
289/325 context; logical source partition does not establish original TUs.

The affected state constructor4123C0/126 remains cold complete exact with its
sole memset REL32 after the thin member-pointer field refinement. No historical
cohort replay was performed. The selected updater context is now4727/4773,
all132 candidate fields uniquely bound versus141 native, full4469 differences
including46 missing bytes. It remains nonexact. The genuine dispatcher/table
context stays14120/native17740: full356-map/115-table ownership,597/602 candidate
fields bound versus836 native, five private pi fields left unchanged, and16964
full differences including3620 missing bytes. Strict ownership rejects. Its
three table symbols now bind to the actual maintained member-pointer records.

## Bounded source execution

`test-secondary-actor-hook-leaves.py` links the actual three leaf members,
lookup, score, queue and real CRT; its Vec2 SDK boundary forwards to Wine's
D3DX9_40 export. Examples pass active/state/distance/NaN/zero-vector gates,
final record/sentinel exclusion, untouched Z/speed, first-match/absent/signed-frame
tracking, actual animation lookup/VM+58 and untouched+40/+44. Score examples pass
both modes, parent14->0 wrapping, actual formatted text/position/options/score,
restoration and full-capacity ordering with synthetic table values.

`test-secondary-damage.py` now also links both actual ring/contact members,
polar, geometry, state transition and graze providers. Both lock modes pass31
real damage samples with zero/positive/negative amounts, both compression
thresholds and cap80. Contact cases pass signed frame0/3/-3 versus1/-1, two
actual script144 graze publications/sounds/counters per eligible call, and a
real inner transition with33 children/34 total VMs/35 interpreted scripts.
The prepared settings contribution is extended and COFF/runtime alias-checked
through+B4; fixture storage gives no canonical data-owner credit.

The three laser members require concrete class override and data closure before
live native-family construction can execute. Diagnostic
anchor images are never executed. Continue these actual dependencies before
claiming the full constructor/script/controller/dispatcher cycle.

## Exact first-match tracking and real lookup inputs

The initial371/193 search unrolled five records and tested the count again after
breaking. Putting the found action inside the natural loop and returning there
matches the native single-record search. The initial isolated callback contexts
also let LTCG specialize the actual lookup's renderer to its sole global input,
removing that input and a required caller field. An independent real renderer/ID
query in each probe now preserves the actual API. No production signature,
register annotation, padding, no-inline substitute or flag sweep was introduced.

The selected cold Track owner is exactly193 bytes, all four native fields and
all bytes zero-difference. In both callback contexts, the actual lookup support
owner is also a complete79-byte zero-field/zero-difference PDB contribution,
retaining native EDX renderer/stack-ID/RET4. Existing boundary/origin review,
actual table entry and raw-interior findings remain valid. Repeated actual-CRT/
SDK leaf examples pass first-match, NaN, absent/signed frame, final-record/
sentinel, VM flags8/+58 and unchanged+40/+44. Track alone enters the exact ledger.

Ring now retains362/native348 with all12 fields and294 full differing/extra
positions; contact278/native280 retains all11 fields and267 full differing/
missing positions. These supersede the348/348 and271/280 contexts that had
specialized the renderer input away. Equal size under that incomplete callee
context granted no exact credit. Actual ring/contact source bodies and their
passing combined runtime examples are unchanged. Continue native vector/local
lifetime and incoming-context work before the concrete laser-family gate.


## Rejected contact-local variant at transfer

After `f90dd28`, one bounded experiment gave the world position an explicit
reference and reloaded the VM angle into a float local immediately before the
rotated call. This recovered the native position-reference addressing and angle
materialization order, but the complete primary remained286/native280 with all11
fields bound and268 differing/extra positions. The candidate kept an8-byte-
aligned ESP and14h local frame; native has10h locals without that prologue.
Six extra bytes describe the extent difference, not the number of mismatched
bytes. The variant was not runtime-replayed or accepted and was reverted for
handoff. The current retained source is still278/native280 from the table above.

Do not repeat the same locals or sweep compiler flags without new evidence.
Incoming stack-alignment/TU knowledge is a possible investigation direction,
not an established explanation. No padding, forced alignment, invented vector Z
or fake ABI is warranted. Raw variant dumps and private scripts are discarded;
this finding and the validated source/recipes are retained in Git.
