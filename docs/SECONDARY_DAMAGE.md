# Secondary damage integration contract

The next owner is the complete 439ED0..43A46D (1438-byte) damage service, called
by 413840 state and 41ABA0. All required lower sources and the concrete nonnull
hit callback are now available; see [their reconstruction](ACTOR_CROSS_SYSTEM.md).
This review does not add damage source or exact acceptance. Existing boundary
and indeterminate-origin classifications remain intact.

A fresh target-attested read-only span review covers all 1438 bytes and finds no
external interior entry. Independent canonical decoding covers 468 linear
instructions, including the three-byte alignment instruction; the existing
recursive review's 467 reachable instructions/1435 code bytes plus 3 alignment
bytes remain consistent. All 54 fixed conditional/local edges stay in the owner.
There are two RET8 exits and thirteen call sites, including one indirect hit
callback and repeated lower services. No analyzer project or target is changed.

## Existing interfaces and physical storage

| Observation | Source/interface to reuse |
| --- | --- |
| Canonical reference root 4B4514, captured once at entry | `g_SecondaryActorReferences`; do not duplicate player storage |
| File+10, timer previous/current+A30/+A34 | Existing file and contact-timer physical projections |
| 256 shots at+A58, stride 78h | `SecondaryShotView`, `SecondaryShotOwnerView` |
| 128 areas at+8988, stride 74h, observed end C388 | `SecondaryDamageAreaView`, `SecondaryDamageAreasView` |
| Descriptor type+1D, hit script+20, hit callback+30 | `SecondaryShotDescriptor`, actual `EmitSecondaryShotHitBurst` |
| Timer multiple predicate 407700 | `SecondaryDamageTimerView::IsNewMultiple` |
| VM event 461970, clear-ID 461C50, release 461A70 | Actual event/lookup/binding sources |
| VM creation 4615A0 and position translation 422C10 | Actual ANM factory and damage-position helper |
| Special damage 406DE0 | Actual six-way dispatch and all three real subowners |
| Rotated-area sine 4938C0/cosine 4939F0 | Existing pinned CRT bindings `__CIsin` / `__CIcos` |
| Score 4B0C44 | Existing `g_SecondaryActorScore`; retain settings/score alias identity |

These are observed prefixes and role names, not original nominal class or full
allocation claims. A future checked damage view must agree with the existing
file/timer/shot/area offsets rather than replacing old accepted declarations.

## Required native ordering

1. Capture the reference owner. Equal owner timer current/previous returns zero
   before dereferencing position/size or touching shots, dispatch, areas or score.
   Otherwise compute four target bounds, each rounded to float from position ±
   size*double 0.5, once before processing 256 live records.
2. Skip shot states 0 and 2. Round all four shot bounds to float. Type 2 additionally
   subtracts height*double 0.5 from the already-rounded top and bottom, rounding
   both again; replacing this with a single position-minus-height loses a store.
   Reject only ordered separation or ordered target-bottom<0. Touching and
   unordered bounds survive the corresponding comparisons.
3. Call the captured descriptor's hit pointer when nonnull, with actual ECX
   captured owner/EDX shot/stack target-position inputs. Nonzero vetoes that shot.
   The built-in nonnull owner is the actual six-shot burst. Do not substitute a
   null hook or constant-result fixture. Its new records remain visible to later
   iterations of this same 256-slot scan; do not snapshot the active set.
4. After an accepted callback, reload the descriptor and set shot.hit(+58)=1.
   Type 2 signals event 2 once when signaled(+5C) is zero, then sets signaled=1.
   Type 2/4 contribute base damage only when the actual new-multiple predicate
   accepts period 4; other types contribute unconditionally. The signal precedes
   the predicate, and descriptor/type must be reloaded after intervening calls.
5. Current descriptor types 2/4 keep their primary VM/state. Other types resolve
   the existing ID, capture old VM rotation.Z, release through the actual helper,
   clear the record ID and create layer 23/hit-script+5 through the captured owner
   file. Type 3 alone reads session 43C4+3C: nonzero selects hit-script+6 and adds
   signed shot.damage/3 after creation. Zero uses the ordinary+5 branch.
6. Resolve the returned record ID again, set VM mask 4 and restore captured
   rotation.Z. Set shot position.Z to float 0.1, state 2 and speed*=double 0.125,
   then invoke the actual translation into that VM's offset. In the native loop
   EDI denotes shot+18: EDI+14 is record+2C **speed**, while EDI+4 is record+1C Z.
   The multiplier is not a velocity-component update. Preserve the native ID
   clear followed by dereference; do not invent a missing-VM safe return.
7. Add actual special-dispatch damage, then visit all 128 timed areas of the
   originally captured owner. Area eligibility is active mask 1 and
   `(current==previous || current%period!=0)`. This is the opposite multiple gate
   from type2/4 shots. Equal frames short-circuit division, even for period 0;
   do not normalize a new-frame zero divisor or replace it with another period.
8. Apply the selected geometry below. Add the area's old damage to the result
   and its accumulated value with i386 wrapping. Reaching/exceeding the signed
   limit sets area.damage=0 after the current contribution. It leaves flags,
   timer and other state intact.
9. Cap a signed result>=80 at 80. Zero returns without reading/updating score.
   Other signed results use `((result/10)+10)/10` with truncation toward zero;
   score addition wraps before the signed upper clamp to 999999999 at 1e9. Keep
   negative-result behavior and the zero-result early exit rather than adding
   a lower clamp, sanitization or score update on every call.

## Distinct floating-point footprints

The native x87 shot checks leave target bottom over zero on the FP stack. The
AH/parity test excludes ordered negative bottom and allows unordered bottom;
an ordinary `bottom>=0` conjunction would change the NaN branch.

Area mask 2 selects a circle before reading angle. Compute squared radius in
extended/double arithmetic, squared XY distance with the native subtraction/
addition tree, then round distance to float before comparing. Only ordered
distance>radiusSquared excludes it: equality and unordered comparisons pass.
Signed radius is squared; target dimensions are not part of this circle test.

For noncircle angle==0, area position ± width/height*double 0.5 is compared
directly against the stored target float bounds. There are **no area-bound float
stores** on this path. Reusing the rounded shot-rectangle helper is incorrect.
Exclude ordered separation only; preserve signed extents without normalization.

Nonzero/unordered angle selects the rotated path. First round target-minus-area
XY differences to float and store float(-angle). Call actual sine then cosine,
rounding each result to float. Compute rotated X=dx*cos-dy*sin and
Y=dy*cos+dx*sin, each rounded to float. The four outside tests use the original
target half-width/height and area half-width/height in extended/double arithmetic;
the target dimensions are not additionally rotated. Preserve each inequality's
operation tree, equality and unordered branches rather than replacing it with
an absolute-distance or summed-width shortcut.

## Bounded implementation checks

The complete source gate must join actual providers for frame suppression,
ordinary/type2/type3/type4 shots, timer polarity, ANM replacement/rotation/Z/speed,
special dispatch, all three area geometries/counters and result/score arithmetic.
Use actual hit burst to exercise same-pass slot mutation, shared descriptor and
RNG/ANM effects. Known callback behavior does not authorize a fabricated nonzero
veto provider; retain the native branch structurally and keep the wider loader/
callback domain explicit. Prepared owned-graph results do not close actor/player
bootstrap, the state/creator/controller cycle or original-game runtime.


## Complete damage source checkpoint

`SecondaryDamage.cpp` now supplies the complete 439ED0/1438 owner, with a
checked view of the existing file, frame, 256 shots and 128 areas. It joins the
actual hit burst, retained-shot factory, ANM creation/lookup/release/event,
new-multiple predicate, translation and special dispatch. No new owner allocation
or original nominal type is inferred. Descriptor reloads and the originally
captured owner remain distinct from the burst callback's per-iteration global
reloads. All native local paths and external reads/calls have source counterparts.

The first cold VC9 `/GL` context produces one complete **1279-byte** primary
PE/MAP/PDB contribution. Its receipt is current and all **21** decoded linked
fields have unique supported canonical bindings: reference/session/score roots,
half/0.1/one-eighth constants and every direct provider including CRT sine/cosine.
The recipe records every field. Complete ownership review succeeds at the actual
1279-byte size; the strict native 1438-byte comparator correctly rejects the size.
No prefix or masked comparison grants exact credit. The native aligned frame,
shot/area cursor registers, FP scheduling/cleanup, three ANM call sites versus one
shared source call and VM creation/translation/special private register contracts
remain codegen frontiers. The full original extent remains the acceptance target.

`scripts/test-secondary-damage.py` builds a real CRT-linked VC9 i386 executable
with the complete actual provider graph. It verifies canonical settings/score
aliasing at COFF offsets and runtime addresses. Both locking modes pass equal-frame
early return before nullable inputs, ordinary/type3 bonus/negative damage, one-shot
beam signaling, actual timer polarity, preserved velocity and VM rotation, script/
layer/Z/speed/offset conversion, live same-pass six-shot burst and full capacity,
all three area geometries, touching/next-float/unordered bounds, distinct rounded
shot versus unrounded area bounds, signed modulo, accumulation/score wrap, damage
cap, score upper clamp and actual special dispatch. No owned provider is replaced;
the known real callback covers mutation, while a fabricated veto callback is not
introduced. This proves bounded owned-graph behavior, not original-game runtime.

Reproduce only this selected family after cleanup:

```bash
scripts/repo-python scripts/build-match-unit.py --unit compute-secondary-damage
scripts/repo-python scripts/compare-linked-function.py --unit compute-secondary-damage
scripts/repo-python scripts/test-secondary-damage.py
```

The initial strict size rejection was retained. Neither the controller/creator
cycle nor original-game runtime was closed by that checkpoint.

## Separate replacement sites and bounded cursors

The damage owner now retains all three physical creation paths: ordinary
`hitScript+5`, type 3 with closed selection gate `hitScript+5`, and type 3 with
open gate `hitScript+6`. Only the third adds the signed damage/3 bonus, after
storing the returned ID. Each replacement has its own temporary ID before the
common second lookup. The native call sites are `0x0043A113`, `0x0043A148`, and
`0x0043A186`.

The loops use forward record cursors and independent 256/128 countdowns. The
shot loop now uses native EDI at shot+0x18 and advances the actual shot pointer
as well. The beam shift reloads height after the first rounded bounds, then
rounds each shifted Y bound. Circle handling is the alternate to the two
rectangle paths. Four original target-edge rounds and both native shot and
area time gates remain unchanged.

Selected cold **1,368/1,438 bytes** up from 1,279, with **all 23 native field
roles** instead of 21. The linkage manifest records native offsets, not the
old candidate offsets. Strict extent still rejects the complete contribution.
The frame, target/shot scratch homes, x87 schedules, and private creation and
translation ABI are not exact. In the actual-state relink the damage owner is
1,306/1,438 with the same 23 roles; the state updater, creator, and dispatcher
retain their prior extents. These linked images are not run. The real-CRT
fixture passes both locking modes, including the final shot and area entries,
their damage and retirement, and a repeat call without another replacement.
The affected 1,228-byte script viewer cold replay still has zero differences.

The related `TranslateSecondaryDamagePosition` owner is now cold exact at
35 bytes with all three fields. An input-first interface matches the native
ECX position / EAX output contract at `0x0043A1C8`. No extra ABI parameter
or change to the actual translation was needed. The latest damage cold
contribution is 1,367/1,438 with all 23 roles; the integrated translator also
agrees after binding its three constants. The timer and script viewer pass
fresh affected exact cold replays, and the state and dispatcher retained-object
comparisons keep their extents. This closes the leaf, not the enclosing damage
comparison.

The actual damage graph also exercises a general `CreateSceneAnimationVmId`:
359/369 bytes, not the earlier joystick-specialized 193/369. A flat list
selection with branch-local results attains 369/369 without exactness. In a
separate diagnostic, the real normal-COFF surface capture retains the ordinary
binder call while allowing LTCG to choose the position binder's private ABI.
Putting the position parameter before layer restores the factory's native
EAX layer, ECX position and ESI allocated VM in that context. It remains
377/369, with hidden-result homes and publisher/binder scheduling still open;
neither diagnostic changes the maintained factory interface.

## Width-first rounded bounds

The target and shot now round the lower X bound before evaluating the
half-height for the lower Y bound. In each case the width and height halves
remain extended until the four float bounds are stored; the beam shift still
reads height again. The shot width is sampled before its descriptor, and the
accumulator is initialized before the equal-frame gate. The selected cold
1,367/1,438 comparison now evaluates the initial target bounds and both lower
shot bounds in the native order, keeping all 23 linked roles. Frame homes,
shot rejection/FP cleanup and private creation scheduling still differ. The
state and dispatcher retained-object relinks keep their extents and field roles.
The real-CRT damage/contact fixture passes both lock modes, and the affected
1,228-byte script viewer cold replay still has zero differences.

The subsequent shot-overlap replay spells the four outside tests from the
shot edges and keeps the native beam and ordinary bottom gates separate.
It reproduces all four comparison and predicate sequences at native offsets
`+0x10A..+0x154`, with different scratch slots and branch destinations. VC9
still combines the two bottom paths into one FP comparison. The complete cold
owner advances to **1,373/1,438**, with all 23 roles, and still fails exact
extent. The real-CRT fixture now checks negative, zero and unordered bottom
for both beam and nonbeam. The scoped state and dispatcher relinks preserve
their extents and field roles; the affected 1,228-byte script viewer cold
replay still has zero differences.

## Area rectangle axis order

Both rectangle paths now finish the X tests before evaluating the Y
half-extent. The unrotated tests preserve extended precision through each
loaded area bound; the rotated path reads each live target size once per
axis, keeping the rounded rotated coordinates and native outside-test
polarity. The unrotated and rotated comparison sequences follow the native
x87 order, with scratch homes and destinations still unmatched. Cold extent
is **1,375/1,438**, with all 23 field roles. The CRT fixture covers all four
unrotated touching and next-float outside points and both signs in the
rotated rectangle. The circle path is unchanged. Receipt-checked relinks
preserve the state updater and replay the accepted script viewer's complete
1,228-byte owner and linked fields with zero differences, without another
cold viewer build.

Using an integer clock cursor changes the area loop to 1,381/1,438, but
selects EBP for the clock and ESI for the flags instead of native EDI clock
and EBX record. A second explicit cursor coalesces back to the maintained
1,375-byte body. The address forms are not retained.

## Share the sustained-shot timer predicate

Native `0043A0A5` is the common timing path for type 2 and type 4.
Signal the beam first if needed, then test the captured type and invoke
`IsNewMultiple(4)` from one call site. Other types add damage without a
period check. The record's descriptor is still reloaded before deciding
whether to replace the animation.

With the current providers, the former source emits two timer calls in
both the standalone and actual actor-state graphs. The selected cold
primary is **1,349/1,438**, with all 23 native roles instead of 24; the
standalone former-source relink was 1,378 bytes. The actual state graph
relink reduces the damage provider from 1,371 to 1,356 bytes and removes
its extra timer call without changing the state owner's 4,654 bytes or
139 roles. These changes restore a native continuation, not the native
extent, embedded stack layout or private callee registers. The existing
real-CRT damage/contact fixture passes in both lock modes, including the
beam's once-only event, type 4 without signaling, and equal-frame and
period-multiple behavior. The affected accepted script viewer with its
actual factory also passes its complete cold replay.

The typed factory control keeps all three replacement calls and advances
standalone field positions, but still passes position in EDI rather than
ECX. In the actual state graph it worsens the damage provider's role-bound
byte comparison and is not selected. Reversing the second bottom operand
order also creates an unbound constant and is not selected.
