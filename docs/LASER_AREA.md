# Laser area owners before dispatcher list services

The actual slot+1C bodies are line42A1F0/1537, infinite42B750/1594 and
curve42DF00/1240. All three are integer thiscall owners with center pointer,
float radius, unsigned flags and integer respect-protection inputs, EAX result
and RET16. The result is the initial selected sample/node count, including
selected entries that produce no item or effect. Ghidra's void result is wrong.
The slot+24 278-byte neighbors implement different operations.

`LaserArea.cpp` (line/infinite) and `LaserCurveArea.cpp` supply complete
nominal `ApplyArea` bodies. Shared emission operations are in
`LaserAreaEmission.hpp`. Source, exact
codegen, complete concrete construction, whole-product closure and runtime
equivalence remain separate. Native RTTI proves that all three families directly
derive from LaserDataInf. Their 21-entry tables differ from the base in exactly
the declared concrete slots; missing overrides remain declarations.

## Shared emission and construction contracts

Respecting nonzero protection+44C returns0 without changes. Every owner uses a
256-byte mark array with no native bound clamp; do not invent one. Radius squared
and each squared planar distance are stored as floats before selection. Native
line/curve selection is `!(radiusSquared < distanceSquared)`; infinite selection
is `!(distanceSquared > radiusSquared)`. Both include unordered results.

Area emissions create the actual type9 item first, then the actual ANM effect.
The item uses angle-1.5707963705062866f and speed0.6000000238418579f. Effect script
is twice the live signed short+4, with line/infinite/curve selectors at+47A/+4A6/
+46E. Each effect captures current44F4+488, conditionally enters runtime critical
section9, increments the file reference count, allocates a real VM, sets flags2
bit0/layer23 and offset(x+32+192,y+16,z), binds, publishes primary-back, and rereads
the runtime lock flag before leave/depth decrement. No source-only emission
helper is assigned an invented native address.

Line children use the actual `new LaserLineInf` constructor. The manager's
last/count/serial/file fields are+464/+468/+46C/+488; the list starts at+18.
If signed count<256, increment the wrapping serial, clamp its signed value to
at least10000h, allocate, then read that captured manager's live serial into
child+80. Assign previous to last, write last->next, increment count and update
last **before virtual Slot04**. Leave next to real construction. Native allocation
failure is not guarded before these writes. Capacity skips allocation and does
not restore the mother's discarded pieces. The initializer may change global
manager state, so later runs reload44F4 as observed. No fixture constructor,
manual vtable or inherited default supplies a missing concrete override.

The initializer data's+10/+18 words are now observed float inputs (`value010`,
`value018`); this does not change its1E8h layout. Base+7C is a byte written by the
area path, separate from whole-object transition state+C. Opaque base tween
storage is retained; the area physical view does not assert nominal tween types.

## Line sampling and splitting

Snapshot the initial position including z. Polar(angle,8) establishes the first
sample; force sample z0 and double the polar vector for16-unit steps. Start
distance8, accept length>=16 and continue while distance+8<=live length. Thus
length16 includes one sample and32 includes two, unlike whole-object transition.
Selection marks/counts every hit. Flags bit0 permits a radius32-screen item;
the effect is unconditional even offscreen. Upper flag bits alone do not emit
items. The native ordered rectangle rejects equality at the four boundaries;
unordered coordinates are not silently rejected.

No hits leaves the object unchanged. All samples selected writes byte+7C=1 and
leaves state+C unchanged. For a partial leading selected prefix k, add step*k to
the live mother position and subtract k*16 from its live length. If the rounded
new length is not ordered>24, mark+7C and return. Otherwise write new length to
extension+10 (object+464) and removed length to base+78.

Keep the first unselected run in the mother. If it reaches the sample end, leave
the rest of its length alone. Otherwise subtract `(liveLength-keptRunLength)`
from extension+10, set liveLength=keptRunLength, and mark+7C if ordered<24.
For each subsequent unselected run, copy the **full live1E8h extension**, set
both+10/+14 to run*16 and only create it if ordered>24. Its position is the initial
position snapshot+step*absoluteRunStart, not the sampled point offset by8. Other
fields, sound and offsetDistance remain copied. Capture the current manager
across the allocation/constructor/initializer; reload it after a spawned run.

## Infinite sampling and conversion to line children

The first point/step/z rules are the same, but length>16 and distance+8<liveLength
are strict. Every selected sample counts. Flags bit0 and screen radius32 permit
an item only after a second **ordered** squared-distance<=radiusSquared test;
the native recomputes dy while retaining dx squared. Unordered selections can
therefore produce effects but no items. The effect itself is clipped at radius32,
unlike this family's whole-object transition's radius16 clipping.

If a leading prefix is selected, set mother length0 without moving it or writing
+7C. Otherwise keep the first unselected prefix at prefixCount*16. Every later
unselected run is considered for a line child only when its start position is
inside radius32; there is no24-unit threshold. Zero the entire1E8h settings, then
write position, live angle, both+10/+14=run*16, +18=live object+474-start*16,
+1C=live base+70, speed+20=8 and descriptor/variant from+4A4/+4A6. OffsetDistance,
opaque fields and **sound remain0**. Do not invent muted sound-1. Use the same
real child publication/virtual initialization sequence.

## Curve selection and first-hole handling

Capture nodes+F9C at entry, walk fixed14h records and reread signed nodeCount+470
each iteration. Preserve node z. Mark/count every selection, but emit only for
indices divisible3. **Any nonzero flags word** permits the item after the actual
42E820 radius32 rectangle provider; the effect is unconditional even offscreen.

All scanned nodes selected marks+7C without changing nodeCount. A partial leading
selected prefix k shifts every complete14h record nodes[k..liveCount-1] to front
and subtracts k from live count; later selected islands remain. Reload the live
array/count through the shift; preserve opaque node bytes too.

With no leading selection, find the first selected island after the kept prefix.
If that island reaches the end, set count to the kept prefix length. If it ends
before a right tail, first emit all kept prefix nodes at indices0,3,6,... using
live storage/script and the same flag/item/effect rules, then shift the right
tail to front and subtract its starting index from live count. The original hit
count remains the result. This is not arbitrary compaction or a cloned curve.

Actual exterior callers40808B/408569 form flags2 or3 from distortion+7C bit0,
while4092B2 forms0 or1. These consumers make the curve's whole-word flag test
material: flags2 emits its eligible items but does not enable line/infinite
items. Dispatcher4190A0/4190D9/419112/41914B passes flags1/0/1/0 with protection1.
Controller436C9C/436CAD passes(0,1)/(0,0). All supply the center in ESI and radius,
flags and protection as three stack words to4286F0/RET12.

## List service4286F0/95

`SessionObjectAreaService.cpp` supplies `ApplyAreaToSessionObjects`. The actual
native input is center ESI and three stack words radius/flags/protection, EAX
integer sum and RET12. Capture manager44F4 and first+18, copy the full center
bits to manager+470/+474/+478, then traverse. Save each node's next+8 before
checking state+C and calling virtual+1C; skip only state1 and sum each called
owner's result. Do not replace it with the slot+14 transition service, which
has different arguments and return behavior.

The natural aggregate center copy preserves signaling-NaN payloads and signed
zero. An initial spelling with three float assignments generated FPU loads/
stores instead of native raw word moves: full95/95 with15 differences. That
spelling is discarded. Preserve each per-node next capture rather than taking
a snapshot of the entire list: appended children can become reachable when a
later node's successor is captured, while appending after capture does not
change the current saved successor. The service never writes state or reloads
the global manager after callbacks.

The separate VC9 real-CRT driver passes empty and state1-only lists, full center
bit preservation (signaling/quiet NaNs and negative zero), return0, unchanged
node links/state and manager guards. It provides no callback or native-family
constructor/vtable fixture. Nonempty concrete-family execution remains open.

The final cold95-byte primary PE/MAP/PDB owner replays every byte with zero
differences and its sole master DIR32 uniquely bound. The natural source caller
retains the actual ESI center/RET12 ABI; no dummy argument/register declaration
is introduced. Native entry/RET/adjacency, all nine native call sites and full
raw pointer/exterior E8/E9 interior-reference scans were reviewed; no interior
candidate was found. Origin remains indeterminate. This complete exact caller
does not grant exact credit to its three nonexact area providers or close
native-family execution.

```bash
scripts/repo-python scripts/build-match-unit.py --unit apply-area-to-session-objects
scripts/repo-python scripts/compare-linked-function.py --unit apply-area-to-session-objects
scripts/repo-python scripts/test-session-object-area-service.py
```

## Complete cold area comparisons

| Nominal owner | Candidate/native bytes | Candidate/native fields | Full differing/missing positions |
| --- | --- | --- | --- |
| LaserLineInf::ApplyArea | 1606/1537 | 40/42 | 1489, including69 extra bytes |
| LaserInfiniteInf::ApplyArea | 1632/1594 | 50/49 | 1445, including38 extra bytes |
| LaserCurveInf::ApplyArea | 1160/1240 | 43/43 | 1116, including80 missing bytes |

The selected pinned VC9 cold receipt binds all sources, tools and producer
artifacts. Each complete primary owner has matching PE/MAP/PDB identity and an
exhaustive decoded field inventory. Every candidate field resolves uniquely to
its actual source symbol/alias and canonical destination, including GS cookie/
check, real new/constructor, imports, globals and constants. The additional float16
constant is bound to4A3E68. All internal branches, extra bytes and missing bytes
remain in the comparison; nothing is masked. Strict acceptance rejects all
three complete sizes, and none enters `matches.csv`.

Entry/RET, adjacent extents, all branches and actual family-vtable references
were reviewed against the canonical target. Boundary/origin review remains
separate; original authorship and production TU/profile are unestablished.
The source helpers expand the observed lower calls, without manufactured ABI
arguments, byte padding or copied target instructions.

```bash
scripts/repo-python scripts/build-match-unit.py --unit area-laser-line --unit area-laser-infinite --unit area-laser-curve
scripts/repo-python scripts/compare-linked-function.py --unit area-laser-line
scripts/repo-python scripts/compare-linked-function.py --unit area-laser-infinite
scripts/repo-python scripts/compare-linked-function.py --unit area-laser-curve
scripts/repo-python scripts/test-animation-vm-execution.py
```

## Remaining execution gate

The actual-ANM/VC9 real-CRT driver executes the qualified curve body with
passive physical input storage and actual item/rectangle/allocation/binding/
interpreter/publication providers. Both lock branches pass protection/no-hit,
all-selected, leading-prefix shift, middle-hole prefix emission, trailing
truncation, retention of a later selected island, full14h record copies,
flags2 item enablement, offscreen effects, node z and unordered-radius cases.
It supplies no curve constructor or vtable fixture and makes no native-family
construction claim. The first combined-TU test link pulled in the line split
constructor chain; separating curve into its own TU permits this bounded actual
provider execution without replacing a missing concrete owner.

The line constructor and base providers are exact separately; initializer758
and the actual transition owners have source but retain full comparison frontiers.
Other concrete virtual bodies and canonical descriptor data still prevent live
line split construction and native-family runtime closure. Diagnostic PE address
anchors are never executed. Ordinary shared-header declarations do not warrant
replaying an unrelated historical exact cohort.

## Curve rectangle area: slot +18 (0042D9C0)

The curve vtable at 004A06AC contains 0042D9C0 at +18, directly before the
circular +1C owner. The native ECX receiver, four stack words, EAX count and
RET16 are explicit. The second word is a pointer: its first two float lanes
are each multiplied by the double constant 0.5 at 004A3CF8 and rounded before
forming the four float bounds. The first word points to the center. Native
x87 comparisons reject only lower > point or upper < point in X then Y;
equality and unordered comparisons are admitted. Node Z is copied unchanged.

The complete natural `LaserCurveInf::Slot18` implementation in
`LaserCurveRectangleArea.cpp` walks the same 20-byte records and 256-byte
selection marks as the circular owner, without adding a count clamp. It
respects protection, counts each selected node, emits only every third index,
and emits an item only when the flag word is nonzero and the position is
inside the actual geometry provider. The native compares the flag word with
the remainder (zero in this branch). Effects retain the real allocation,
script, lock and publication sequence in `LaserAreaEmission.hpp`.

All-hit selection marks +7C without changing count. A leading selected run
shifts the live right tail, preserving the opaque eight bytes of each record.
An interior island reaching the end truncates to the kept prefix. Otherwise
emit the prefix with the same every-third policy and shift the surviving
right tail to the front. The returned count is the original number of hits.
The two native copy loops remain distinct in the source.

The new `area-laser-curve-rectangle` frontier recipe covers the full 1,336-byte
extent, including 44 native absolute/relative linkage fields and the actual
item, animation and geometry providers. The initial selected cold build
compiled the primary TU and fifteen support TUs but timed out before linking;
no exact credit or receipt is claimed. Public checkout validation passed.

### Recover a single return path and test the rectangle protocol

Completed the interrupted dependency compilation and linked the full extent
without creating a receipt. The first candidate was 1,368/1,336 bytes with
45 decoded fields, all 44 native roles present and one extra security-cookie
call from the early protection return. Express the original common result
continuation explicitly, using a single `hits` value initialized before
protection. The natural source now produces **1,336/1,336** bytes and **44/44**
uniquely bound field roles (none missing, extra or anonymous). The frame remains
0x13C versus native 0x144, and 41 field offsets differ. Full strict replay
rejects the exhaustive linked-field layout. The dependency-resumed and quick
relinked artifacts are diagnostic only; no cold receipt was created and no
exact ledger was changed.

`scripts/test-laser-curve-rectangle-area.py` cold-compiles the actual worker and
geometry provider in VC9 i386 and runs with the real CRT and Windows critical
sections. It exercises both lock modes, protection before argument reads,
zero-hit, inclusive full-size bounds, selected prefix shift, interior-hole
prefix emission and right-tail shift, suffix truncation, all-hit marking,
nonzero item flags, offscreen filtering, unordered X with independent Y rejection,
and negative width. It checks full 20-byte node retention and the observed
script, offset, flag and allocation/publication order through test-only
provider observations. The test passes. These observations do not claim actual
animation/item provider execution or native game equivalence.

### Protected rectangle list service (`0x004285F0`)

The 114-byte sibling of the circular list service captures the head at master
+18, then copies all three words of each original vector to master+470 and
+47C. It captures each successor before dispatch, excludes transition state 1
and a zero byte at node+7D, passes the original two pointers and item flags to
virtual slot+18 with protection fixed to 1, and sums the returned counts.
The nominal `__stdcall` C++ source and the real curve rectangle worker in the
small linked context recover the native private EDI/ESI pointer ABI and RET4.
The native direct-call references include 40760B, 407678, 4076F3, 407ACA,
408C98 and 46AC4A. The boundary is reviewed and the origin remains indeterminate.

The targeted cold build and strict linked comparison of
`apply-rectangle-to-session-objects` prove a full primary 114-byte PE/MAP/PDB
contribution, one uniquely replayed DIR32 at offset 1, and zero differences.
Only this list owner gains exact credit; the curve worker remains a frontier.
`test-session-object-rectangle-area-service.py` passes with the VC9 real CRT:
empty list, raw-bit copies including NaNs and signed zero, nonzero byte gate,
state exclusion, original argument pointers, forced protection, accumulated
returns and mutation of a visited node's next pointer. The virtual observer
exists only in the test; no concrete-family runtime equivalence is asserted.

## Straight-family rectangle owners (`00429BC0`, `0042B1D0`)

The native line and infinite RTTI tables have distinct slot+18 entries at
00429BC0 (1,583 bytes) and 0042B1D0 (1,395 bytes). Both use ECX receiver,
center and full-size pointers, item flags and protection on stack, EAX hit
count and RET16. Their complete natural C++ implementations now live in
`LaserStraightRectangleArea.cpp`. The rectangle path rounds half-width and
half-height before capturing all four bounds. X then Y are inclusive and
admit unordered comparisons; sampling begins 8 units along the live angle,
forces Z to zero and advances by the doubled step. The line uses inclusive
16-unit length thresholds, the infinite family strict ones. Both accept
any nonzero item flags through the real 42E820 geometry provider. Line
emits effects even offscreen; infinite checks the provider again before
publishing, without the circular owner's second squared-distance test.

The line retains its first unselected run and copies the full 1E8h extension
for every later run longer than 24. After trimming a leading prefix, it
updates position, length, extension+10 and base+78 unless disabled. Infinite
sets length to zero after a selected leading prefix or to its first retained
run's length. Later infinite runs use fully zero-initialized line settings
with live descriptor, variant, angle, width and remaining distance, even for
an offscreen child start (unlike the circular worker). Both publish children
through the real constructor/list/Slot04 sequence; the capacity limit is 256.

The selected bounded cold producer compiles both complete primary functions
and the real direct providers. Strict comparison rejects the extents:
line **1,552/1,583**, infinite **1,400/1,395**. The full decoded native roster
is 39 fields per owner. Line binds 37 native roles and infinite 38; both use
one float16 reference instead of a native double16, and line lacks one of
three native security-cookie calls. Candidate frames are 0x364 versus native
0x354/0x34C. All other field roles bind; no exact credit is claimed.

### Restore the shared sampling vector and first length test

Use the actual three-component step storage, initialize Z before the polar
call on its XY projection, and derive the first sample threshold from the
same distance and half-step used by the loop continuation. Both are observed
native operations, not artificial layout fields. The step projection preserves
its three-component arithmetic and reduces each aligned frame by eight bytes.
The derived threshold changes the compiler's initial float16 reference to the
native double16 field. The zero-hit exit returns the existing hit count.

Incremental complete PE/MAP/PDB diagnostics now give line **1,547/1,583**,
38/39 native roles (missing one security-cookie call); infinite **1,398/1,395**,
all 39/39 roles, no missing, extra or anonymous fields. Frames are now
0x35C/0x354 and 0x354/0x34C. These are incremental comparisons without a cold
receipt; neither owner is exact. The line extent is farther from native than
in the initial cold graph, but its field roster and stack layout improve.

The focused VC9 i386 real-CRT fixture `test-laser-straight-rectangle-area.py`
passes both lock modes. It uses the real line/infinite constructors, real
polar and geometry providers and observes item/animation and child initializer
protocols only in test code. Cases include protection, exact 16-unit length
thresholds, any-nonzero item flags, leading trim, middle split preserving
opaque extension bytes, offscreen infinite residual creation, one-sample
infinite children, capacity rejection, sample Z versus child origin Z,
line offscreen effects, and unordered rectangle bounds. It checks publication
of the real allocated child before the test-only initializer is called.
This does not establish full native-family runtime equivalence.

### Recover the child publication captures and cold-validate the selected revision

Both rectangle workers now use the captured count and serial members across
allocation/constructor, read the live serial after construction, and capture
the old list tail once for both link writes. This matches the native child
publication sequence, rather than rereading owner->last after writing the
child's previous pointer. The infinite worker also captures its manager after
computing the residual position and reading descriptor/variant, before the
remaining live parameter reads. Keep these data dependencies even though the
compiler's extent becomes shorter rather than closer for the line worker.

The final targeted cold build of both rectangle owners succeeds, with the
complete receipt-bound primary contributions at **1,541/1,583** (line; 38/39
native roles, only one missing security-cookie call) and **1,392/1,395**
(infinite; 39/39 roles). Strict extent checks reject both. The aligned frames
remain 0x35C/0x354 and 0x354/0x34C respectively. The real-CRT straight-family
fixture passes again with both lock modes and actual child constructors.
This supersedes the previous incremental size observations without claiming
exactness for either large owner.

## Session owner rectangle sweep chain (`0040CD00`, `004151F0`, `0046ABE0`)

The actual 43C4 owner at +508 supplies the X coordinate for a rectangle
centered at (X,224,0), full size (160,448,0). The 119-byte owner at
0046ABE0 calls the record sweep followed by the existing protected laser
list service. It reloads the distortion gate's flags at +7C before each
call and passes the inverted low bit as the item argument. The two
native callers at 00406E81 and 0046ABB2 pass the owner in EAX. The natural
`SweepSessionOwner43c4Rectangle` is exact in the bounded cold actual
record/laser caller graph: all seven fields and every byte replay, with
zero differences. No special source register declarations are used.

`CleanupSessionActorRecordsInRectangle` at 0040CD00 visits exactly 2000
9F8h records. It rejects state 0/3 and nonzero filter, tests center and
full size using unrounded half-extent expressions, and admits equality
and unordered comparisons. It calls actual cleanup before the 2x2
outside test and optional item creation, then the secondary actor
continuation with the original inputs. `DamageSecondaryActorsInRectangle`
at 004151F0 captures the successor and requires actor flag 800h. Its four
strict comparisons are the inverse of ordinary intersection: on each
axis position must be strictly less than center-minus-half and strictly
greater than center-plus-half. This surprising native branch behavior is
preserved, including the negative-size case. Counter decrement 99999
uses the existing real `SecondaryCounterView::Subtract` operation; optional
items follow the actual secondary actor bounds provider.

The initial cold graph yields 273/273 for the record sweep (all nine
roles, displaced linkage fields) and 229/331 for the secondary actor
continuation (all seven native roles plus the genuine counter call,
which native inlines). Neither worker is promoted. The focused real-CRT
`test-session-actor-rectangle-sweep.py` passes the actual wrapper, record
and actor workers, actual counter, both geometry providers and actual
protected laser list service. It checks the 2000-record limit, skipped
states/filter, inclusive and unordered record bounds, live post-cleanup
outside test, inverse strict actor bounds and scaled counter calculation,
and the wrapper's second live gate read. Cleanup/item and virtual laser
observations are test-only; full native runtime equivalence is open.

## Session 43C4 sweep mesh update (`0046A970`)

The actual 590-byte update consumes the owner in EDI. Resolve the first
animation id at +40, clear the id if absent, and always set contact grace
40 before choosing the live or expired path. On expiry delete the existing
mesh through its actual binding-block destruction protocol, clear +504,
restore reference movement scale +825C to one, signal event one on the
third animation id and return -1. On success set scale to one half, copy
the live reference XYZ into +508 and the VM offset, reset the 4-row grid
at X-60, Y=0, width128, height448. Write the two inner
vertex rows with color FF7070A0 and independent random horizontal displacement
from their retained positions minus/plus16. Preserve the float rounding
at signed-unit and displacement stages and consume two RandomNext32
calls per column. The actual reset publishes the initial strip before
these local changes; the update then calls the rectangle sweep owner.

`SessionOwner43c4SweepUpdate.cpp` uses the genuine binding destructor,
lookup, reset/publication, event, grace and RNG providers in the bounded
comparison context. The selected cold complete owner is **559/590**, with
25/28 native roles, no extra or anonymous roles. Two random state address
loads and the renderer load are absent from the candidate; exact remains
open. `test-session-owner-43c4-sweep-update.py` passes both lock modes with
actual RNG sequence, mesh publication, id lookup, timer and expiry event,
real binding-block release, and a test-only sweep observer. This is a
focused source protocol, not native runtime equivalence.

## Session 43C4 sweep mesh initialization (`0046A5F0`)

The native 891-byte initializer takes the owner in ECX. Write +514=32,
+518=10 before creating retained effect type 4 at the live reference
position. Save the first animation id, destroy any old +504 binding block,
clear the pointer and create the genuine 4x17 stage mesh. Reset at
reference X-95, Y=0, width190, height448; color the two inner vertex rows
FF000080 except the last column, which remains white. Preserve the two
actual distortion gate checks around grace timer 200, first master+14
increment, XYZ capture and second master+14 increment. Each gate checks
bit one (mask 1); at elapsed >=60 clear mask 22h and raw score, otherwise
set mask 20h only when the global 43C4 selection gate is nonzero. Then
queue positioned sound 33h and publish layer23 script1 from the host
attached file at owner XYZ translated by (224,16,0). Use the actual
file counter, allocation, flag and lock protocol. Store the third id
before constructing the 44h transition and calling its initializer with
(8,2,60,240,30,70). No synthetic animation or mesh owner is introduced.

The selected targeted cold PE/MAP/PDB contribution is **888/891**, with
38 of 39 ordinary native linked roles and an actual generated static EH
entry. The candidate merges one repeated global 43C4 pointer load; the
strict extent check rejects it and no EH or exact credit is asserted.
The ordinary role diagnostic does not bind the private EH label via MAP;
this is distinct from a missing ordinary dependency. The source fixture
`test-session-owner-43c4-sweep-initialize.py` passes both lock modes, using
real mesh construction, row setup, reset/publication, lookup, binding
cleanup and primary list publication. It observes actual retained-effect,
row animation creation, sound, overlay allocation/bind and transition
parameters through test-only boundaries. It covers gate disabled, early
with/without selection, late threshold, old row release, color endpoints,
master increments and timer/publication order. Native runtime equivalence
remains open.

## Time-expanding and full-playfield rectangle wrappers (`00407A30`, `00408C30`)

The first owner uses the real 43C4 first timer at +18/+1C. Before integer
frame 30 it returns without sweeping. Until frame 90 the top edge is
448-(fraction-30)*448/60, rounded to float; afterwards it is zero.
Pass width384, height448-top and center (0,(448+top)/2,0) to both real
sweep services. The second owner passes the full 384x448 playfield. Each
reads the inverted low distortion bit separately for record and laser
sweeps, and ignores both return values. The native wrappers leave the
size vector's Z lane uninitialized; the maintained source explicitly
sets it to zero, rather than reproduce undefined C++ reads. Both service
predicates use XY; the laser service also copies the complete vector.
The unused saved Z value therefore is not a claim of raw native state
identity.

Targeted cold primary owners: **170/167**, all nine external roles, and
**112/117**, five of seven native roles with equivalent constant-folded
center/height replacing native double448 and half. A second expression
using center.y as the intermediate top gave 171/167 and was discarded.
Both focused VC9 source fixtures pass threshold, fractional-time, full
height and live flag reload examples with test-only sweep observers.
No exact promotion; the source avoids artificial qualifiers and
uninitialized storage to force the missing instructions.

## Eight-record circle sweep (`00408510`)

The 111-byte private EAX owner scans precisely eight B4h records from
43C4+500. Their XYZ is at +4 and enable word at +84. For each nonzero
word, call the real record circle service with radius64, inverted low
distortion bit and filter1; reload that bit before the actual laser
area call, OR in bit2 and pass protection1. Both results are ignored.
The first cold graph produces 104/111 with all six roles but specializes
away fixed filter/protection arguments. Preserve independent variable
service inputs in the diagnostic probe; the final cold contribution is
**108/111**, all six native roles, no extra or anonymous fields. Record
center still travels on stack rather than native EBX; loop scheduling
also differs. The strict extent guard rejects the owner. The focused
real-CRT fixture verifies eight-record limit, zero/negative enable
values, live mutation of a later record and both flag reloads using
test-only service observers. No exact promotion.

### Recover the inline secondary actor rectangle counter

Expand the observed `SecondaryCounterView::Subtract` operation in the actual
rectangle continuation, retaining unsigned wrapping for subtraction and the
scaled baseline product, signed division by seven, and the separate unscaled
branch. This is the native inline arithmetic, not an alternate counter rule.
The complete selected cold worker grows from 229 to **328/331** bytes with
all seven native linked roles and no extra counter call. The 273-byte record
worker still fails strict field-position comparison; the accepted 119-byte
owner is independently cold-replayed in this same changed graph with zero
differences. The whole-sweep real-CRT fixture passes, including scaled and
ordinary counters. Neither worker gains exact credit.

## Mode 2 three-part rectangle sweep (`00407580`)

The 384-byte private EBX-owner routine captures the actual +508 XYZ before
each of three pairs of record/laser sweep calls. The full sizes are (32,480,0),
(128,448,0), (256,416,0). The Y centers are respectively the rounded Y+32
minus 240, Y minus 224, and the rounded Y-32 minus 208. Preserve the rounded
intermediate in the first/third case rather than collapse the arithmetic.
Each call separately reads and inverts the distortion gate's low flag bit.
The existing real record and laser providers retain the private register
inputs in the selected bounded cold graph. The complete primary owner is
**384/384**, all 23 linked fields at native offsets, zero differences.
The new real-CRT test observes all six calls, live owner/flag mutation across
pairs, sizes and centers, and the unchanged zero return. Observers are only
in test code; no claim about whole-game equivalence.

## Mode 2 and mode 3 startup/update (`00407010`, `004072D0`, `00407780`, `00407950`)

The new `SessionBombModes23.cpp` reconstructs both startup and update
pairs, using the existing nominal startup declarations. Both startups
capture the reference owner and its XYZ into +508, initialize +514/+518
with 32/10, and enqueue menu sound 51. Mode 2 expands the positioned
layer-23 primary-back VM creation for script 16; mode 3 uses the actual
general creator, script 24, layer 23, null position and flags zero. Both
re-evaluate the distortion gate after publishing the primary ID, increment
the master +14 counter, allocate/initialize a transition and publish the
positioned host overlay with script 1. Mode 2 additionally sets grace 120,
uses transition (8,3,60,240,30,70), and performs both overlay ID lookups
with the byte alpha and full +27C target writes of E0. The original startup
assumes successful lookup: it clears a missing ID before dereferencing the
returned VM. This precondition is preserved, not a new graceful failure
path. Mode 3 uses transition (8,2,60,120,30,70) and no initial grace/alpha
changes. The actual overlay protocol keeps the two lock tests and byte
critical-depth changes, file count, VM flags, position rounding and ID
publication order.

Mode 2 update clears missing primary ID, refreshes grace to 40, and on
missing VM signals event 1 on the overlay and returns -1 without changing
movement scale. At frame >300 it signals event 1 on both IDs, restores
reference +825C to 1, returns -1. Otherwise movement scale is 0.2, position
is refreshed and translated through the actual ID-position service before
the exact three-part sweep. Mode 3 updates grace even on missing VM; at
frame >=160 it signals both events, clears only the primary ID and returns
0. Otherwise it calls the actual expanding rectangle service and captures
the live primary VM's scaleY into +514. Event 1 is not a release operation.

Initial complete cold primary extents were **624/703**, **171/194**,
**412/457**, **99/106** respectively. After correcting the actual main
runtime base/addends (rather than the flags-member address as base), the
initial linked diagnostics bind all 43, 11, 26 and 6 native roles with
no anonymous or extra fields. The corrected-manifest cold rebuild reached
linking after compiling all support sources but timed out; no exact credit
or current receipt is claimed for the four workers. Their actual caller
register assignment, optional position continuation and instruction layout
remain open. The focused `test-session-bomb-modes23.py` passes both lock
modes and both mode startup/update paths in sixteen combinations of gate
conditions. It retains actual ID creation, publication, lookup, event
notification, positioning, grace timer and rectangle wrappers; allocation,
binder, transition, item sweep and sound observers are test-only. Unrelated
interpreter/workspace references are isolated in the test driver.

### Preserve the variable event caller in the mode 3 update graph

Use the existing 00421820 offset-event adapter with an independent variable
event input, rather than allowing the comparison graph's constant event-1
callers to specialize the notification provider. This restores the native
ESI owner and EBX event setup in 00407950. The selected cold 106/106-byte
owner replays all six fields at their native offsets; only four byte
differences remain at +51/+54/+66/+68 (EAX instead of ECX/EDX when loading
and pushing the two live IDs). Explicit local ID captures retained the same
encoding and were reverted. No artificial register constraints are used.
The corrected startup/other update graph also completes its cold rebuild:
624/703, 412/457, 171/194 with respectively 43, 26, 11 bound fields and no
anonymous or extra roles. These cold results supersede the earlier
link-timeout observation. No further exact credit is claimed.

## Mode 5 expanding circle (`00409220`)

The private EAX owner uses its integer first timer for phase selection and
its fractional timer for the two radius ramps: 16+48*t/180 before 180,
64+416*(t-180)/20 through 199, and 480 from 200. The float radius is
captured once and passed to both the record and laser area providers with
live center +508 and independent inverted gate bit reads. Both calls use
protection/filter 1; unlike the mode 1 circle helper, no additional flag 2
is ORed into the laser call. Initial cold candidate 150/157 specialized the
record filter; variable service inputs restore its actual stack argument.
Selected cold 154/157 retains all twelve linked field roles. The missing
private EBX record-center ABI leaves a stacked center, and the extent guard
rejects the candidate. Focused VC9/CRT fixture covers both ramps, phase
boundaries, fractional timer, live gate mutation and ignored service results.
No exact promotion.

## Mode 4/5 update (`00408B90`, `00408F00`)

Mode 4 captures the primary VM, clears a missing ID, refreshes grace 40
and returns -1 on lookup failure. Before frame 240 it calls the full
rectangle wrapper and copies the live scaleY into +514. From frame 240
it signals event 1 on both IDs, clears the primary ID and enqueues menu
sound 46, returning zero. The missing path does not signal the overlay.
Mode 5 instead signals the overlay on missing primary and returns -1.
At frame 180 it enqueues sound 6 and initializes the newly allocated
transition (8,4,1,60,10,70). The independent damage-area branch allocates
at frame 0 (radius16, scalar float 0.355555564, timer180, damage13) and
frame180 (radius80, scalar20, timer100, damage80). It reads the live timer
after the first phase-specific calls.

At 30..249 a single effect uses a rounded unsigned random unit, live
primary scaleX, the actual random-angle and polar providers, rounded
node-relative XY and a subsequent stage translation. Preserve the owner Z
plus the native zero constant. From 250 onward it takes two random draws
for screen-wide X/Y and Z zero, then the same stage translation. Both
paths create effect type5 and set the VM mode bits (clear C0, set20).
The native assumes the effect lookup succeeds. The >=400 exit occurs
*after* this effect, signals both IDs and clears primary ID, with no
area sweep or scale capture. Before expiry it uses the mode5 expanding
circle owner and captures primary scaleY. These routines do not free VMs
or signal events in lieu of actual providers.

Initial cold mode5 was 613/765, 32/47 matched field roles and three
anonymous double conversion constants; mode4 104/112, six/seven. Preserve
the normal float-rounded unsigned conversion and independent variable
provider inputs in the probe, including lookup, random, damage creation,
effect creation, area and event/sound. This restores both effect bodies,
all three random-state loads and the original unsigned conversion constants.
Selected cold mode5 **764/765**, all 47 linked roles; mode4 **110/112**,
all seven. The mode5 private EDI owner is still passed on the stack in
this graph, with a 0C rather than 14h local frame and displaced linkage
positions; mode4 lacks a two-byte constant grace push. Strict extent
checks reject both; no exact claim. The VC9/CRT focused fixture exercises
11 frame boundaries in both lock modes and the missing primary path, using
actual random, angle/polar, damage allocation, lookup/publication, event
notification, timer and both sweep wrappers. Test-only observers capture
retained effects, sound, transition and lower area service inputs. Mode4
expiry and missing cases also pass. No full-game runtime equivalence claim.

## Mode 4/5 startup (`004089C0`, `00408CB0`)

Both startup bodies capture the reference position and set +514/+518 to
32/10. Mode4 queues menu sound51 and invokes the real general creator
with script19/layer23/null position/flags0. Mode5 queues sound31 and
expands the positioned primary-back creator with script21. Following
primary ID publication, both process the live distortion gate, including
the >=60 score clear/bit mask and the early selection-dependent bit20,
then increment the master +14 counter. Only mode4 allocates and initializes
a transition (8,2,180,60,1,70). Both publish the host overlay script1 from
the live owner position, with actual file count, independent lock tests,
layer23, flags2 bit1, stage coordinate translation and primary-back ID.
Neither startup resets grace or changes overlay alpha as mode2 does.

Selected cold complete primary contributions: **429/460** and **524/584**,
all 26 and 36 decoded linked field roles, with no extra/unbound fields.
The optional null-position continuation of the expanded creators is
optimized differently; private factory ABI, local frame and layout remain
open. Strict extent rejects both; no exact promotion. The focused
`test-session-bomb-modes45-start.py` uses the actual general factory and
publication bodies, with test-only allocation, binder, sound and transition
observers. Sixteen combinations of mode, lock state, gate conditions and
live owner position mutation pass, including transition ordering, both
file counters, nonzero IDs and critical-depth balance.

### Preserve the variable grace input in mode 4 update

Retain an independent variable call to the actual grace timer provider in
the mode4 probe, as well as the variable renderer/event/sound inputs. The
constant-only grace specialization no longer drops the two-byte frame
argument. The selected complete cold mode4 contribution is **112/112**;
all seven linked fields replay at their exact native offsets. The strict
comparison reports four differing register-encoding bytes at +51/+54/
+66/+68, from loading and pushing the two live animation IDs via EAX
instead of the original ECX/EDX. This is the same remaining distinction as
the mode3 update. No source register constraints or padding, and no
exact promotion. The already tested production source is unchanged.

## Mode 1 eight-record motion (`00407B80`)

The B4h record contains the VM ID, the actual 34h motion, enabled word
at +84, timer +88, last displacement +9C, tracked actor +A8, ordinal
+AC and damage-area pointer +B0. The 798-byte record update starts
with a new-timer-frame check. Below frame 90 it captures the reference
position as the orbit anchor, increases radius by one, and turns by the
float-rounded pi/30. Until (ordinal+9)*10 it still captures the anchor
and turns without increasing radius. At launch clear both orbit flags,
use the previous displacement's atan2 and length for direction/speed.
Later, if the master exists, acquire the nearest eligible actor within
512; preserve the previous target if master is absent. Reject excluded
actors; otherwise steer by a rounded tenth of the angle difference,
accelerate by 0.2 below pi/12 (cap 8) or decelerate by 0.7 at/above pi/4
(floor 1). An unordered angle does not take the deceleration path. With
no target, decay speed by 0.9 only outside the centered 320x384 rectangle.
On every call (even the same integer frame), capture old position, advance
and compose the actual motion, look up the VM and translate XYZ to stage
coordinates, publish the movement delta, then advance the actual timer.

Initial cold primary 780/798 had 37/38 fields; a variable renderer input
in the lookup context prevents constant-only specialization and restores
the global renderer load. Selected cold **786/798**, all 38 linked roles,
no extra or anonymous fields; strict extent rejects. The real-CRT motion
fixture uses the actual motion, polar, normalization, nearest-target,
geometry, timer and lookup sources. It passes orbit growth, orbit hold,
launch, speed limits, exclusion, outside decay, same-frame integration,
missing VM and position/delta synchronization. No exact promotion.

### Record lifetime (`00407EA0`, `00408030`)

Initialization copies the incoming reference position to the velocity/orbit
anchor, not the current position. Create the layer-23 VM at the current
position with script 24, using the reference file, file count, lock/depth
protocol and primary-back publication. Mark enabled, initialize/reset the
actual timer to frame zero and store the ordinal before creating the
56-radius, scalar-zero, 9999-frame, damage-10 area. Preserve the live
reference owner read after publication. Cleanup with nonzero ID plays
positioned sound 28, performs radius-128 record/laser sweeps (reload gate
flags between calls, OR 2 for the laser flags, protection 1), then allocates
radius-64 scalar-8 frame-11 damage-60 area. Signal event 1 even on zero ID;
clear ID and enabled before clearing only bit 0 of the original area's
flags and nulling its pointer. The newly allocated area remains active.

Initial cold 400/392 and 173/190 both lost a reference-owner read through
constant-only specialization. Adding an independent real area input to the
comparison graph restores those reads: **405/392** and **178/190**, all
19 and 12 native linked roles, no extra/anonymous fields; nonexact. The
real-CRT fixture covers both lock modes and both initialized/uninitialized
timers, actual publication and lookup, the area allocator, event delivery,
position distinction, gate mutation between sweeps, and zero-ID cleanup.
Only the unrelated allocation/bind/sound/area sweep boundaries are observed
by test providers.

### Mode 1 owner startup, update and exit (`00408120`, `004082E0`, `00408580`)

The owner startup captures the reference position and initializes the two
float settings, queues menu sound 51, updates the distortion gate and
increments the master +14 count. Free existing +500 data, then allocate
and clear eight B4h records (5A0h bytes). Publish host overlay script 1
using the actual layer-23 positioned lock/file/VM/publication protocol.
The update always refreshes grace to 40. At a new frame zero initialize
each of the eight records from the live reference (not a cached vector),
set orbit flag, zero radius, double-normalize its angle, set radial speed
to the float-rounded pi/64, and set the area's limit to 300. Advance the
angle by the float-rounded pi/4 between records. Enabled records execute
the actual motion worker; accumulated damage below 300 updates the area
position, otherwise finish the record, play the additional positioned
sound 28 and create transition (1,8,6,6,0,70). After the walk call the
existing eight-record circle sweep. At frame >=200 finish all eight,
signal overlay event 1, free the live data and create the same transition,
returning -1. Explicit exit uses the same terminal protocol but clears the
selection gate and returns zero. It does not refresh grace. Correct the
previous void declaration at the selection caller to the observed int
return; the unrelated script-viewer fixture's unreachable stub agrees.

Selected cold **452/433**, **502/518**, **137/138** with all 25, 22 and 6
native roles respectively, no extra/anonymous fields; strict extent checks
reject all three. The owner fixture uses actual CRT allocation, publication,
lookup, notification and angle math, with test-only record worker,
transition, sound and grace/sweep observations. Twelve cases cover both
lock states, gate boundaries, live reference changes, all eight record
positions, frame-zero entry, damage threshold, frame 199/200, and explicit
exit. Motion and record lifetime have their independent real-CRT fixtures.

### Bind the actual selection exit callback (`00406ED0`)

The now-reconstructed mode 1 exit is the selection follow-up's actual
callee. Complete the missing manifest with three global reads and the
exit call. The first cold LTCG graph specialized the exit input to EBX
and produced 39/45. The selected cold graph compiles the actual exit
provider normally, restoring the native stack owner argument, ECX owner
load, EDX primary selection load and EAX selector. It is **38/45** with
all four native roles and no anonymous fields; VC9 removes the empty
case-zero test and scratch-frame push/pop. Do not manufacture either.
All three previously exact normal-COFF functions sharing the declaration
TU (resume sound, reset pool and spend bomb) were cold replayed with zero
differences after the return-type correction. No exact promotion for the
selection callback.

### Connect the selection exit to its actual mode-1 owner

The existing 00406ED0 selection service is now linked against the actual
mode-1 exit and record-lifetime providers, rather than an empty manifest.
All four native external roles (owner, two selection globals, exit call)
are recovered in the cold 38/45-byte contribution. The compiler folds
the zero/one switch comparisons and omits the original scratch frame.
The new real-CRT 30-case fixture covers idle, active and other gate states,
valid/invalid selections and the live exit's gate clear. No exact credit.

### Registered bomb action update (00406CE0)

The registration at 004068C2 binds the 7-byte update callback 00406BB0;
0040690F binds the 6-byte draw callback 00406BC0. The latter returns one
without touching the owner. The former dispatches to 00406CE0 with the
receiver in EAX. The complete worker includes the six-entry jump table
through 00406DC7. Gate zero returns immediately. Gate one selects
secondary + 2 * primary; each nonzero worker result clears the gate and
returns one without advancing the timer. Other gates, an out-of-range
selection and a zero worker result advance the timer at owner+14h once.
The natural source and actual worker graph are recorded in
SessionBombDispatch.cpp and the three session-bomb-* recipes. The first
selected cold build compiled all eight source inputs but timed out before
linking. The new protocol fixture tests both callbacks, all six modes,
positive/negative completion, inactive gate, other gates and invalid
selection. Native private register placement and complete comparison
remain open; no exact credit is claimed.

The resumed link of the eight already compiled inputs gives dispatch
224/232, with the native private EAX receiver and complete selector
table. Its sweep and mode-2 providers use EAX instead of native EDI and
stack respectively; mode 5 inherits ESI instead of native EDI. The
zero register and epilogue layout also differ. Both registered callback
contributions (7 and 6 bytes) compare with zero differences using the
complete diagnostic PE/MAP/PDB and real dispatcher binding. The
real-CRT source fixture passes all 18 mode/result combinations and the
inactive/invalid gate cases. These are incremental diagnostics, not
cold receipt-backed exact ledger entries.

The ignored-context draw callback has a conventional fastcall ABI and
no outgoing linked fields. Its independent normal-COFF selected recipe
therefore checks the complete function without requiring the bomb worker
graph. Cold VC9 compilation and exhaustive relocation replay compare all
six bytes with zero differences; this callback is now exact in the
repository ledger. The update callback's private EAX tail transfer still
requires its linked context and remains a diagnostic-only zero-difference
result until a complete selected cold replay succeeds.

### Cold closure of the registered bomb update adapter

The actual six-mode dispatch graph has been cold rebuilt with the pinned
VC9 toolchain. The registered 00406BB0 callback is a complete seven-byte
primary PDB owner: the ECX context is transferred to EAX and the only
relative field tail-jumps to the maintained 00406CE0 dispatcher. Strict
receipt-bound comparison reports zero differences. The dispatcher itself
remains a separate nonexact owner; the earlier bounded source fixture
checks its six-mode gate and time protocol.
