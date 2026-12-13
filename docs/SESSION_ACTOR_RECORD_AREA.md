# Session record area consumers before the actor dispatcher

This package follows the actual direct owners40CAA0/312 and40CF60/717, using
their existing9F8h record pool and actual lower providers. Circle cleanup first
requires the master-actor circle consumer414F40/369. These are separate from
the laser list/slot+1C services and the unconditional record sweep40D230.

| Native owner | Maintained source role | Actual native inputs/result |
| --- | --- | --- |
| 414F40/369 | DamageSecondaryActorsInCircle | center/radius/emitItems stack, RET12, void |
| 40CAA0/312 | CleanupSessionActorRecordsInCircle | private center EBX, radius/emitItems/filter stack, RET12, EAX0 |
| 40CF60/717 | MarkSessionActorRecordsInRectangle | emitItems stack, RET4, EAX0 |

Ghidra's unused extra ECX/EDX parameters are not source inputs. Native callers
bind all three services: the circle record pass calls the actor pass at its
tail; the dispatcher has four circle sites and two rectangle sites. Exterior
circle consumers408068/408547/409294 and436C6C/436C8B use the same EBX center.
Do not create fake register arguments to reproduce these incoming contexts.

## Master actor circle dependency

Capture master4B43DC->first+68, then each node's actor and next+4 before any item
call. Only actor state flags+26F8 mask800h participates. Use world position+1074,
not local/snapshot coordinates. Store planar differences and radius+16 as
floats, then store squared planar distance before comparison. Selection is
**ordered distanceSquared<=reachSquared**, rejecting unordered values.

Subtract99999 through the actual counter at+2648 before clipping items. Its
existing source preserves32-bit wrapping subtraction and the flags1 scaled
path: subtract from scaled+2654, subtract wrapped baseline*7, signed divide by7
with truncation toward zero, then add baseline+2658 back. Do not replace this
with direct health subtraction for both modes or floating-point division.

Only eligible item emission is clipped by the screen rectangle, using radius
**2**, not32. Equality is outside. Counter damage occurs even offscreen. Item
type9 uses angle-1.5707963705062866f and speed0.6000000238418579f. The source
does not free actors, write transition flags, run ending scripts or count hits.

## Record circle cleanup

Capture the actual4B43C8 host and first record+64. Distortion43CC with flags+7C
mask1 and value+78 in96..99 divides the local float radius by3.0; it does **not**
skip this service. Iterate exactly the first2000 records at9F8h stride, excluding
the allocated2001st record. Skip state+532 equal0 or3 and, for any nonzero filter,
nonzero word+4. Other nonzero states still pass geometric selection.

Use position+4BC x/y and width+4DC only; height does not affect this circle. The
float reach is width*0.5+radius. Store both differences and squared planar
distance as floats before comparison. Selection is
`!(distanceSquared > reachSquared)`, including equality and unordered values.
This differs from the ordered actor-circle selection.

Call actual40C8B0 `BeginSessionActorRecordCleanup` for every selected record and
ignore its result. Then call actual40D560 with the **live** position and2/2 screen
half extents; only a zero result and nonzero emitItems creates type9. A callback
inside cleanup can move the record before that second test. States outside1/2
make cleanup return0 but can still produce the circle item. Do not tie item
emission to that return value.

Always call the real master actor circle service after all2000 records, passing
the possibly divided radius and emitItems, without the record filter. It is not
an early-out when the record pool has no selected/active entries. Return0.

## Record rectangle marking and effects

Capture the host and record start before the distortion check. The same
flags/range condition returns0 immediately here. Otherwise snapshot the query
rectangle from host center+44/+48 and full dimensions+50/+54: stored float half
sizes, then stored left/top/right/bottom. Each record uses position+4BC and full
width/height+4DC/+4E0 with double0.5 products before float edge stores.

Skip only state0/3. Touching edges intersect; rejection uses ordered strict
outside comparisons, so unordered edges do not silently reject the record.
Do not normalize negative dimensions or reuse the circle filter. For each
selected record, OR flags+0 with8, emit an optional type9 item **without screen
clipping**, then create the actual script96/layer23 primary-back effect.

The native owner expands allocation/binding/publication: capture the live file
from the entry host+4DEBDC, conditionally lock runtime critical section/depth9,
increment file references, allocate a real VM, set flags2 bit0/layer23 and the
ordinary optional-position offset `(x+32+192,y+16,z)`, bind script60h and publish.
Reread runtime flags before unlock/depth decrement. Retain the entry host across
callbacks rather than switching to a new global host. The source-only expanded
helper is not assigned an invented native address.

Find the created VM by the returned ID using the actual renderer lookup, then
read the original record VM's live sprite pointer+3FC. A nonnull sprite selects
one of three color tables by its width: ordered<=16 small, ordered<=32 medium,
otherwise large, **including NaN**. Index with signed short record+9F6 and assign
created VM color+3BC. A null original sprite skips that assignment. There is no
native missing-ID fallback before dereferencing a nonnull-sprite result.

Finally clear record word+53C. The state+532 stays unchanged; flags8 does not
exclude a subsequent pass. Repeat processing can create further effects. The
last allocated record is still excluded, and the service returns0.

## Data ownership and boundaries

The small/medium/large color tables are at4B0BD0/4B0C10/4B0C30. Their canonical
capacities and data owner remain open; source declares unsized arrays and does
not dump the private executable's table bytes. Source examples use explicitly
synthetic colors to verify selection and publication, without granting data or
whole-product exact credit.

All three complete entries/RETs, adjacent extents, native callers and existing
boundary/origin classifications were reviewed. No exterior raw E8/E9 reference
enters an interior instruction. Two raw unaligned pointer candidates in369's
range are false positives: file9E31D overlaps the double4195835.0 at49F318 used
by actual CRT48AC9C `__ms_p5_test_fdiv`; fileB3DCD crosses a dialog resource tail,
padding and the following group-icon header. They are not interior code entries.
Origin remains indeterminate; subsystem behavior does not prove authorship.

## Complete comparison and retained frontier

Cold VC9 RTM primary PE/MAP/PDB contributions were compared across their full
native and candidate extents. Every decoded external field was assigned a real
canonical destination, including indexed color-table operands; fixed internal
branches were retained. Extra/missing bytes count as differences.

| Owner | Candidate/native bytes | Candidate/native fields | Differing positions |
| --- | --- | --- | --- |
| Actor circle414F40 | 369/369 | 11/11 | 25 |
| Record circle40CAA0 | 317/312 | 11/11 | 299, including5 extra |
| Rectangle40CF60 | 676/717 | 28/28 | 670, including41 missing |

None is exact, and none enters matches.csv. Strict comparison rejects the
actor's moved field offsets and the record owners' unequal extents. The complete
actor core preserves the native arithmetic/counter/item protocol, but its frame
is0Ch versus10h and saved registers move inside the nonempty-list branch. Stack
argument offsets, empty exit and final x87/register cleanup consequently differ.
Do not introduce an unused local, fake ABI or inert padding to force that frame.
The circle retains guard/float/loop/private-center scheduling differences; the
rectangle retains expanded factory and loop scheduling differences. Genuine
4154D0 callers and original TU/profile partition remain subsequent obligations.

The selected actor profile uses Ob2 to inline the real counter subtraction.
Its actual item provider is normal COFF, retaining the native four stack inputs
and RET16. A discarded all-LTCG item context specialized position into EDX and
constant type9: 368/native369 did not establish the required callee contract.
Using a state-reference local and separate scalar deltas gave369 bytes with78
differences; direct actor member accesses and a natural planar delta aggregate
reduce this to25. These are source/profile findings, not exact acceptance.

The two record owners use Ob1. The real GetAnimationVmOffset caller is included
so lookup retains renderer EDX plus stack ID/RET4, rather than specializing it to
the global renderer. In this current receipt-bound context, full lookup79,
GetOffset27 (one field), screen predicate93 (four fields) and counter Subtract61
all independently reproduce every native byte and required field. Other lower
providers retain their separately documented frontiers; no native body is
replaced with an aborting stub for these source examples.

## Bounded source execution and recovery

The expanded actual-provider real-CRT animation driver passes both runtime lock
branches. Actor checks cover scaled/unscaled subtraction, radius equality,
mask800h, ordered NaN rejection and offscreen damage with clipped items. Record
circle checks cover gate96..99 division versus95/100, filtering, equality,
unordered selection, state4 item emission despite cleanup returning0, final-slot
exclusion, reduced-radius actor tail and a real cleanup callback moving position
before the subsequent item screen test.

Rectangle checks cover distortion early return, touching edges, states0/3/4,
width16/32/33/NaN color selection, null sprite, unordered position, repeated
effects without a state change, flags8/value53C updates, last-slot exclusion,
and offscreen item/effect publication. Real script96 binding/lookup providers
run; synthetic colors and passive actor/record inputs do not supply canonical
color data, native construction or original/reconstructed runtime equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit damage-secondary-actors-circle
scripts/repo-python scripts/compare-linked-function.py --unit damage-secondary-actors-circle
scripts/repo-python scripts/build-match-unit.py --unit cleanup-session-actor-records-circle --unit mark-session-actor-records-rectangle
scripts/repo-python scripts/compare-linked-function.py --unit cleanup-session-actor-records-circle
scripts/repo-python scripts/compare-linked-function.py --unit mark-session-actor-records-rectangle
scripts/repo-python scripts/test-animation-vm-execution.py
```

All three strict comparisons intentionally fail. Diagnostic linked images are
never run as games. The full source driver passed, then the refined actor owner
was recompiled and relinked into that same actual-provider driver and passed
again. Completed comparison/test/experiment families and private raw review
outputs are removed after retaining these findings. Rebuild only the selected
unit before its next cold comparison.

## Explicit-owner circle pair (0040CE20 / 00415340)

The separate 318-byte record sweep receives a record-pool owner in EAX,
rather than reading the global pool, and a center in EBX. It retains the
same distortion-radius division, first 2000 records, nonzero/non-three
state and optional filter, rounded distance test with unordered inclusion,
cleanup before live screen clipping, and optional type-nine item. The
continuation is the distinct 00415340 actor-circle owner, not 00414F40.
Both actor versions have the same geometric and counter semantics; the
native differences are the empty-list branch/save schedule and distinct
address ownership. Capture each actor's successor before the item call.

The selected explicit-owner graph compiles the real cleanup, position
bounds and item factory. The actor's early empty-list exit, XY vector
storage, expanded integer counter arithmetic and ordered outside
rejections reproduce all 369 native bytes and 11 linked fields with
zero differences on cold replay. This is a new exact owner. The earlier
positive inside comparisons had six x87 comparison-encoding differences.
The record sweep has a complete 320/318-byte contribution and ten linked
roles, but retains a stack center, a 0Ch instead of 10h local frame and
a decrement/test loop. It is not exact.

The real-CRT source fixture uses a separate explicit and global pool,
2000th/2001st boundary, filtered and invalid states, NaN and equality
cases, distortion phases 95..100, live post-cleanup positions, scaled
and unscaled actor damage, clipping and captured successor. Cleanup and
item creation are observation boundaries in this fixture; their real
maintained implementations participate in the linked comparison graph.

### Restore the global-circle vector result homes

The distinct 00414F40 circle continuation shares its numerical body
with the already exact 00415340 owner, but not its native save/empty-list
schedule. Rebuild the selected actual-provider graph rather than using
the sibling's comparison. The original two-float delta source gives
369/369, eleven bound roles with ten fixed offsets, 25 normalized byte
differences and a 0Ch local frame in this graph. Use a CameraVector
delta with only its two consumed coordinates assigned, matching the
native vector projection without inventing a Z calculation. The
selected cold result is 369/369 with the native 10h frame and twenty
normalized differing bytes, all confined to the entry and final save
schedule. All eleven field roles bind; ten have their native offsets.
The strict field check still rejects the constant at the shifted
entry offset. The separate inlined-counter, guarded do-loop and early
successor controls did not improve the result.

The shared real-CRT circle fixture now executes both independent
continuations, with the maintained counter provider for the global
one. It checks ordered reach equality, NaN exclusion, screen bounds,
scaled and unscaled counter paths, and the captured successor after
an item callback changes the current link. Both pass. The existing
exact sibling source and recipe remain unchanged. No new exact credit.
