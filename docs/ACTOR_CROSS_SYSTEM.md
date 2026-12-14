# R04/R06 contact, graze and damage dependencies

The completed item/distribution sources and the maintained ending body expose
the next required group before full actor state/creation. This register follows
actual native calls; role names are reconstruction interpretations, not original
symbols or proof of authorship. Graze, contact transition/classification and the
timer/position leaves, special-damage dispatch and retained-shot factory/support
now have complete owner source. Damage now has complete owner source. Ending controller dependencies remain open; configured callback domains are separate obligations.

| Entry | Bytes | Reviewed behavior / immediate prerequisites |
| --- | ---: | --- |
| 004391C0 | 304 | RegisterSecondaryGraze; complete source, all 22 fields replay at native positions; ten stack-byte differences remain |
| 00438370 | 561 | EnterSecondaryContactState; complete source and passing 47-provider graph; full 508/561 frontier with 18/17 fields |
| 00437980 | 244 | ClassifySecondaryContact; complete source, cold238/244 with all5 fields; actual transition gate passes |
| 00407700 | 29 | SecondaryDamageTimerView::IsNewMultiple; complete cold normal-COFF exact, zero relocations |
| 00422C10 | 35 | TranslateSecondaryDamagePosition; complete 35/all 3-field replay, six register-operand bytes remain |
| 00406DE0 | 116 | ComputeSecondarySpecialDamage; actual six-way dispatch source, complete112/native116 with all 13 fields and passing real-CRT gate |
| 004073B0 | 464 | SecondarySpecialDamageView::RectangleDamage; full476/native464 with all8 constants, accumulated30/20/20 boxes |
| 004079D0 | 94 | SecondarySpecialDamageView::SweepDamage; full86/native94 with all3 constants, independent frame/fraction |
| 00408C10 | 20 | SecondaryNonnegativeYDamage; complete cold linked-PE exact, zero fields |
| 004390F0 | 194 | CreateSecondaryCircularDamage; complete cold linked-PE exact with all3 fields |
| 00439630 | 928 | CreateSecondaryShot; cold917/native928, all30 native fields uniquely bound, no extra lookup call; strict extent rejects |
| 0043A470 | 11 | InitializeSecondaryShotTracking; complete cold normal-COFF exact with zero relocations |
| 0043ACC0 | 30 | SecondaryShotOffset::Set; exact inline-asm FSINCOS primitive |
| 0043A950 | 243 | EmitSecondaryShotHitBurst; complete241/native243 with all15 fields decoded, real six/partial/full capacity and update-to-area graph |
| 0043AA50 | 100 | UpdateSecondaryBurstShot; complete cold linked-PE exact with all 6 fields and actual event/area source gate |
| 00439ED0 | 1438 | ComputeSecondaryDamage; complete1279/native1438 primary with all21 fields bound and passing actual joined graph |
| 0040FBE0 | 324 | Retained-effect descriptor creator; reviewed output/type/callback-input RET12 contract; real initializer/installed-hook sources pending |
| 004109F0 | 50 | AppendSecondaryEffectNode; complete38/native50 primary with zero fields and passing retained-link/traversal checks |
| 0044AF00 | 1700 | Concrete ending controller reaches 412990,40FBE0, actual item/ANM/sound and CRT conversion; required by callback 44A890 |

## Reuse storage and existing owners

The 244/1438-byte services root their physical views at 4B4514, already declared as
`g_SecondaryActorReferences`. Do not add a second player/reference global. The
contact service reads XY at+97C/+980, a radius/config pointer at+A2C, state+A28,
timer+C400 and flags+C414. Preserve the existing partial reference view while
reviewing new typed projections; its nominal class and complete allocation stay
open. The contact distance threshold is a sum of squared radii, not an invented
square of summed radii. Ordered/unordered comparisons need raw x87 review.

The 304-byte service uses existing game-setting storage at 4B0CDC,4B0C78 and 4B0CF4.
It increments the first counter only below 99999999 and adds 100 before applying
the upper bound. It captures the actual actor ANM file, preserves the original
critical-section 9 protocol and queues sound 44 after publication. Its null-position
ANM branch is followed by an unconditional position-X read for sound: do not
invent an overall null-safe API from the inlined factory branch.

## Graze source checkpoint

`SecondaryGrazeSettingsView` projects the actual fields at canonical settings
base 4B0C40 +38/+9C/+B4. The existing 88h prefix declaration, its source and accepted
producers stay unchanged. The real-CRT driver backs that same canonical symbol
with one completeB8h input projection through the existing data-alias pattern;
there is no second settings global or replacement owned provider.

The source retains signed count saturation, wrapping +100 before the signed
upper clamp, captured actor-file input, the actual critical-section 9 protocol,
layer 23/script 144 allocation/binding/publication and positioned sound 44. The
null ANM branch uses a real three-float zero vector copy, as observed natively;
the final sound still reads the input X unconditionally. Ordinary binding may
clear the pre-bind flags, and a missing/busy script still reaches publication
and sound. No range guard, null-return policy or dropped branch is added.

```bash
scripts/repo-python scripts/test-secondary-graze.py
scripts/repo-python scripts/build-match-unit.py --unit register-secondary-graze
scripts/repo-python scripts/compare-linked-function.py --unit register-secondary-graze
```

The initial all-/GL context emits a complete 303-byte primary MAP/PDB owner with
22 decoded fields, all bound to the native destination multiplicities. Its
BindScript call uses private EAX/EBX/EDI inputs instead of native thiscall ECX
with two stack arguments. Compiling only the actual script-binding support TU
as ordinary COFF restores that native entry contract. The retained primary
is 304/native 304; exhaustive decoding and all 22 canonical fields now replay at
their native offsets. Complete comparison still finds ten byte differences:
+2,+18,+138,+142,+146,+150,+154,+158,+242,+300. They are the 0Ch versus native 10h
local allocation and the corresponding input/zero-vector/result-slot/epilogue
displacements. No padding, inert local, fake ABI or stack masking closes them,
so no exact row is added. This context does not establish the original TU split;
use the genuine state/contact callers before further convergence experiments.

The 46-provider real-CRT graph passes both lock modes with actual interpreter,
VM reset/binding/allocation/publication and sound enqueue. It checks count/value
saturation, signed/wrapping cases, unchanged settings bytes, translated XYZ,
sound metadata/pan, repeated effects even when both counters stay capped, and
publication/sound after rejected scripts. Prepared renderer/file/settings inputs
are explicit; this is the bounded graze source gate, not bootstrap, native exact,
original-game runtime or whole-product closure. Native 74-instruction/304-byte
boundary and indeterminate origin decisions remain intact.

The 561-byte transition's native lookup loops operate on integer animation IDs;
decompiler float temporaries/extraout registers are not new inputs. Reuse actual
creation, lookup, VM binding and timers. Its embedded VM pointer and flag/session
reloads require complete review before source. Distortion storage is the existing
4B43CC global and session owners already have canonical declarations.

## Contact transition source checkpoint

`EnterSecondaryContactState` now reconstructs all 151 native instructions and
the complete 561-byte owner. Its checked physical projection shares the existing
4B4514 reference-owner declaration. It names only the observed file/VM, position,
config, state, timers and flags; it does not establish the original nominal
player class or complete allocation. Distortion/dialogue views likewise reuse
existing globals rather than adding storage. Existing source/accepted producers
and their declarations are unchanged.

The transition writes state 4, captures translated XYZ once, creates script 79 at
layer 0/null position, then uses actual VM-ID lookup to apply that position. It
repeats creation/lookup for 32 script 80 VMs, reloading the actor file each time.
The first timer resets current/fraction to 0 and previous to-1; the second later
receives current/fraction 6 and previous 5. Their initialization flags and retained
scale pointers follow the native protocols. Dialogue+0x60 mask 0x200 controls optional
sound 2. Actual embedded VM script 0 binding follows, then fresh distortion/session
reads. Active distortion at elapsed 60 or later clears mask 0x22 and word+0x80;
before 60, a nonzero session selection sets mask 0x20. A zero selection preserves
an existing 0x20 flag rather than clearing it.

```bash
scripts/repo-python scripts/test-secondary-contact.py
scripts/repo-python scripts/build-match-unit.py --unit enter-secondary-contact-state
scripts/repo-python scripts/compare-linked-function.py --unit enter-secondary-contact-state
```

Cold primary 508/native 561 has complete MAP/PDB ownership and exhaustive 18-field
decoding. Every candidate field binds uniquely to a native destination; none is
missing, but an additional FindAnimationVmById call replaces the native hot-loop
inline lookup, giving 18 versus 17 fields. Native loop lookup, ID-result/file
argument layout, zero/position register allocation, sound input register and
restore scheduling remain different. Ordinary script-binding support retains
the actual native embedded-BindScript entry contract. Complete-size rejection
grants no exact credit; no copied lookup bytes, fake sound parameter or padding
is used. The actual 244-byte incoming classifier is the next useful context.

The 47-provider real-CRT graph passes both lock modes with actual generic ANM
creation, reset/binding/publication, lookup, interpreter and sound code. It
checks all 33 created VMs and 34 script executions, duplicate-ID first-match lookup,
embedded VM offset/layer retention, new/initialized timers and retained scale,
dialogue absence/suppression/sound, distortion thresholds and unrelated owner
bytes. A duplicate-ID input confirms the native behavior of positioning the
earlier matching VM instead of bypassing lookup to edit the new allocation.
Prepared owner/renderer/files/session/gate inputs do not claim bootstrap or
original-game runtime; the bounded transition source gate passes, while full
state/creator and the ending/controller cycle remain open.

## Contact classifier source checkpoint

The 244-byte incoming classifier uses the existing owner at 4B4514. It stores the
squared XY distance to float, then compares with inputRadius²+configRadius².
Its outside/near path is selected by the ordered distance>=sum test; unordered
comparisons instead enter the contact path. Near margin is float(inputRadius/2.5),
raised to 40 only by an ordered lower comparison. The outer squared threshold is
inputRadius²+(configRadius+margin)², with the same ordered far test. Preserve the
strict boundary and unordered behavior rather than substituting ordinary `<`
hit predicates or a square of summed inner radii.

Session-owner 43E4+6D30 is the existing `SessionHostStorageView::animations`
pointer, so source uses that actual reviewed field. Its presence, states 2/4/3
and owner+C414 mask 2 gate only the inner contact
path; applying them before the near classification changes native behavior.
An eligible inner contact returns 1, calling the actual 561 transition only when
the existing grace timer's current at+C404 is nonpositive. A positive grace timer
still returns 1 without the transition. The captured reference owner is passed
to the actual transition. No early session/state check suppresses near results.

```bash
scripts/repo-python scripts/test-secondary-contact-classification.py
scripts/repo-python scripts/build-match-unit.py --unit classify-secondary-contact
scripts/repo-python scripts/compare-linked-function.py --unit classify-secondary-contact
```

The retained natural source has a complete 238-byte primary PE/MAP/PDB owner
versus native 244, with exhaustive decoding and all five canonical destination
bindings. The floating-point operation tree and distance/margin float stores
follow the target; config-pointer caching uses ECX across FNSTSW instead of
native EAX plus a reload, and the zero-result block moves to the tail. The
six-byte size gap and shifted field/return layout remain a strict rejection.
No volatile qualifier, fake receiver or unused local forces the native register
or reload. Original declarations/TU/flags and FP exception parity remain open.
The supported transition stays 508 in this genuine caller context; no historical
cohort was replayed to repopulate removed caches.

The 48-provider real-CRT graph passes both lock modes with the actual transition,
ANM/lookup/interpreter and sound owners. Read-only cases check inner/outer
equality, signed and large radii, the 2.5/40 margin split, NaN/infinity branches,
ignored Z, masks, blocked/allowed states, null/retained-animation host inputs and
unchanged input/owner memory. A nextafter-one bit-pattern case proves that squared
distance is rounded to float before comparison. Zero/negative grace values
execute actual 33 publications/34 scripts, timer reset, embedded binding,
distortion and sound; a second contact is blocked by the resulting state 4.
The bounded classifier source gate passes. Prepared data do not establish
bootstrap, original-game runtime, full state/creator or the controller cycle.

An initial test compile used the Windows `near`/`far` macros as variable names.
Renaming those test variables resolves the compile error; only that test TU was
rebuilt before relinking the unchanged owned providers. No source behavior or
assertion was weakened. The complete native 84-instruction boundary and reviewed
indeterminate origin remain intact; no exact row is added.

## Damage timer and position leaves

Both complete native leaves now have natural source in `SecondaryDamageHelpers`.
The timer uses current/previous from the already reviewed twenty-byte timer
prefix and returns 1 only when they differ and current modulo period is zero.
Equal frames short-circuit division, including a zero period; no replacement
period or clamp is added. The vector helper writes X+32+192 and Y+16 using the
native double constants, then copies Z. Its actual damage caller uses the
output buffer and does not require an invented pointer-result contract.

```bash
scripts/repo-python scripts/test-secondary-damage-helpers.py
scripts/repo-python scripts/build-match-unit.py --unit secondary-damage-timer-multiple --unit translate-secondary-damage-position
scripts/repo-python scripts/compare-coff-function.py --unit secondary-damage-timer-multiple
scripts/repo-python scripts/compare-linked-function.py --unit translate-secondary-damage-position
```

Native 11/10-instruction CFGs, returns, neighbors and incoming references are
reviewed. Timer's callers 439ED0 and 4411D0 test its integer result; the vector's
439ED0 caller uses the written VM offset. Neither has external interior entries.
The cold complete normal-COFF timer owner is a single 29-byte COMDAT with zero
relocations and a valid current producer receipt. All bytes match, so this unit
enters the canonical exact ledger after the retained boundary/origin review.

The input-first vector interface restores ECX input and EAX output without
changing either operand or adding an ABI argument. The earlier output-first
source swapped their encodings in six bytes. The new selected cold
PE/MAP/PDB owner has all 35 bytes and all three native constant fields with
zero differences. The sole native caller is `0x0043A1C8`; the native range has
no absolute or interior references. The real-CRT helper examples pass signed
period/new-frame behavior, unchanged timer fields, nonuniform translation,
in-place aliasing and negative-zero Z. The damage fixture also passes in both
lock modes. The vector and timer leaves are exact, not the enclosing damage
owner or product.

Next recover the 116-byte dispatch's real subowners 4073B0/464,4079D0/94 and
408C10/20 before 1438 damage. The raw six-entry table maps indexes 0/1/5 to zero,
2 to 4073B0,3 to 4079D0 and 4 to 408C10. Retain the actual session+3C gate and the
two canonical setting words rather than replacing these paths with constants.

## Actual special-damage subowners

The three real 406DE0 dispatch destinations now have natural source in
`SecondarySpecialDamage`, with a checked read-only projection of the existing
43C4 session. Its timer at+14 is the existing first timer and X/Y at+508/+50C
lie inside the existing opaque tail. This is neither a second global nor a new
allocation-size claim. Reviewed 150/31/9-instruction native boundaries and
indeterminate origins remain intact.

Rectangle damage 4073B0 only evaluates geometry on a new frame divisible by four
(including negative multiples). It rounds all target/area bounds to float.
Relative to session X/Y, the three boxes are X±16,Y-480..Y+32 (30 damage),
X±64,Y-448..Y (20), and X±128,Y-416..Y-32 (20). Contributions accumulate to 70;
there is no first-hit exit or size normalization. The retained 32 constant on
the native x87 stack, not the earlier16 width constant, supplies the third
bottom bound. Touching counts, and only ordered separation excludes an overlap;
NaN bounds therefore survive the corresponding axis tests.

Sweep 4079D0 returns zero before integer frame 30. For frames 30..89 the threshold
is float(448-(fraction-30)*448/60); from 90 onward it is zero. Integer current
and fraction are independent native fields. Ordered Y>=threshold gives 16,
unordered gives zero. Nonnegative-Y 408C10 gives 14 for ordered Y>=0, including
negative zero, otherwise zero. These constants are actual native damage results.

```bash
scripts/repo-python scripts/test-secondary-special-damage.py
scripts/repo-python scripts/build-match-unit.py --unit secondary-rectangle-damage --unit secondary-sweep-damage --unit secondary-nonnegative-y-damage
scripts/repo-python scripts/compare-linked-function.py --unit secondary-rectangle-damage
scripts/repo-python scripts/compare-linked-function.py --unit secondary-sweep-damage
scripts/repo-python scripts/compare-linked-function.py --unit secondary-nonnegative-y-damage
```

The cold primary owners are 476/native 464 and 86/native 94. Complete primary
PE/MAP/PDB ownership and exhaustive decoding identify all 8/3 constant fields,
with the same canonical destination multiplicities as native. Rectangle retains
an aligned prologue, different early-return placement and x87 scheduling;
sweep has a smaller frame and reversed FP operands/branch form. Strict complete
size rejection remains; no prefix, padding or fake parameter earns credit.
The real incoming dispatch is the next context evidence, not an unrelated
syntax/profile search.

The third owner is a complete cold 20/native 20 contribution with zero linked
fields and zero byte differences. It enters the canonical exact ledger after
boundary/origin review. Its natural integer accumulator matches the native
zero/result branch; no copied bytes or fake receiver is used. The real-CRT
checks pass unchanged-memory, all three box contributions, edge contacts,
negative extents/frames, NaN/infinity/signed-zero, independent phase/fraction
and float-rounded target/threshold examples. They do not establish original
runtime, full damage callbacks or product closure. Completed comparison/test
families and raw leaf reviews are discarded under the retention policy.

Next reconstruct actual 116 dispatch with these three bodies, preserving the
session+3C gate, canonical settings+50/+54 and wrapping unsigned table guard.
Then close 1438 damage with its concrete shot callbacks before state/creator.

## Actual special-damage dispatch

`ComputeSecondarySpecialDamage` now supplies the complete 406DE0/116 protocol,
calling all three actual subowners. It reads the existing session+3C gate before
settings or geometry. The checked 58h selector projection lies inside the
unchanged 88h canonical settings prefix, with words+50/+54 (4B0C90/4B0C94).
The index is wrapping unsigned secondary+2*primary and the native guard is
unsigned >5. Entries 0/1/5 return zero, 2 calls rectangle, 3 sweep and 4 nonnegative-Y.
No missing behavior is replaced by a test callback or constant result.

```bash
scripts/repo-python scripts/test-secondary-special-damage-dispatch.py
scripts/repo-python scripts/build-match-unit.py --unit compute-secondary-special-damage
scripts/repo-python scripts/compare-linked-function.py --unit compute-secondary-special-damage
```

The cold complete primary is 112/native 116, with exhaustive decoding of all 13
linked fields: three global references, three actual callee bindings and seven
local table fields (table base plus six entries). All six external symbols/
addends resolve uniquely. Both raw six-entry tables and branch identities are
reviewed. Canonical local destinations remain fixed in the recipe; changed
candidate offsets do not earn masked or exact credit. Entry EAX versus native
EDI position, frame/save/early-return layout and sweep tail-JMP versus native
CALL remain open. The strict complete-size comparator rejects it.

Actual supported subowners remain 476/86/20 in this incoming context. Their
historical primary comparison family is not rebuilt merely to fill deleted
caches. The new three-source real-CRT driver passes actual six-way results,
zero/negative gate, out-of-range and wrapping selector cases, early-path null
input nonaccess and bytewise read-only owner/settings checks. Prepared storage
is explicit; no reconstructed session constructor, full damage execution or
original runtime is claimed. The bounded dispatch dependency gate passes.
Next inspect the concrete shot callback producers before 1438 damage, then the
state/creator and ending/controller cycle. Completed dispatch artifacts and
raw review output are removed under the retention policy.

## Concrete shot callback dependency review

The next damage source must preserve the real indirect call at 43A065. It passes
captured reference owner in ECX, shot record in EDX and target position on the
stack; the integer result vetoes collision when nonzero. A logical fastcall
callback declaration therefore has three real inputs even if one particular
body ignores owner/target. Unused inputs here are an observed callback contract,
not register-forcing dummy parameters.

The actual configuration loader 437680/162 publishes the loaded block at owner
+A2C, fixes each group offset at+268 (stride8), then visits 34h descriptors until
the signed first byte is negative. It resolves descriptor callback indexes
+24/+28/+2C/+30 through four native tables. The damage callback table base is
4AEE10: index0 is null, index1 is43A950, and the next word is null. A complete
logical table length and shipped configuration domain are not established merely
by neighboring words. No valid-data claim permits arbitrary indexes to be
silently clamped or converted into a null callback.

Actual43A950/243 has a complete reviewed boundary, no fixed external interior
entry and an integer-zero result after its effects. It consumes one real RNG32
value, converts it to unsigned double before the 2^-31 correction/offset, rounds
the signed unit and pi product separately to float, and calls actual angle
normalization. Six iterations write angle to mutable static descriptor 4B3358+14,
compute XY radius 12 through actual 43ACC0/30 (Z initialized zero), add the source
shot position, and call actual 439630/928. Each iteration, including the sixth,
normalizes float(angle+double(float-rounded pi/3)). Pool exhaustion does not
short-circuit this loop or the final angle step.

The typed static descriptor observations are: first byte 30, signed damage word
at+2 equals 2, XY offsets 0, dimensions 24/24, mutable angle 0 initially, speed 3,
emitter 0/type4, initial/hit scripts 8/9, sound 40, null create/other/hit callbacks,
and update callback 43AA50/100. These are semantic field observations, not bytes
to embed as an opaque target blob. The hit descriptor is mutable global state;
a local temporary would lose its actual publication and alias behavior.

439630/928 searches 256 retained 78h shot records starting at owner+A58, writes
state/descriptor/timer/damage/dimensions/motion, handles emitter/beam rules and
normalizes genuine angle modes, creates/looks up real ANM IDs, calls the actual
create callback when present, queues configured sound and publishes translated
VM position. Its null/missing-VM paths must not acquire invented safe returns.
Full-pool and already-active beam paths return zero without replacing a shot.
The static hit-burst descriptor has a null create callback; that does not close
all other descriptor callback paths for the generic factory.

The other callback dependency is 43AA50/100: state 2 returns immediately; ordered
positive speed decreases by double(float0.1). Once speed is nonpositive or
unordered, it sets state 2, signals actual animation event 2 and invokes actual
4390F0/194 circular-area creation with radius 12, scalar 1.4, frame 15, damage 4.
The latter searches 128 retained 74h areas at owner+8988, clears the chosen record
and its 34h motion, writes flags 3/position/radius/scalar, initializes current/fraction
frame and previous(frame-1), damage/accumulator/limit 999999 and period 4. Full
capacity returns the one-past pointer unchanged. These areas are exactly the
second loop consumed by 1438 damage, so their producer belongs to this package.

The concrete order is now: 4390F0/194 area producer and 43ACC0/30 geometry, then
439630/928 retained-shot factory, then43A950/243 hit burst using its actual mutable
descriptor and 43AA50/100 update contract; finally439ED0/1438 joins these providers.
Also review the reached11-byte create callback at43A470..43A47A: it clears shot
actor pointer+54 and serial+64, returns 0 with RET4, and is separated by INT3.
That table-reached inventory gap now has its own reviewed boundary and
indeterminate origin rows after target-attested read-only span, neighbor and
fixed-control/full-PE absolute-pointer checks. All four instructions/eleven
bytes are covered, with two preceding and five following INT3 bytes and no
external interior reference. Source/exact acceptance remains open. Its stores
must not be mistaken for a default no-op callback. Other loader/create/update
callbacks remain explicit later product obligations until reconstructed.

Damage's actual direct callers are413840 state and41ABA0. The bounded dispatch
gate is already supplied. No source mapping, exact count or full damage gate is
changed by this callback/producer review alone.

## Circular damage-area producer closes exact

`CreateSecondaryCircularDamage` now supplies actual 4390F0/194 using the existing
reference-owner prefix, the maintained 34h `SecondaryMotionView` and actual
`SetStageTimer` source. The checked 74h area layout matches damage's second loop:
position at 18, timer4C, damage60, accumulation64, limit68, period6C and flags70.
The 128-record table begins 8988 immediately after the existing reference view;
its observed end C388 does not establish the complete original allocation.

The producer selects the first record whose active bit0 is clear. Full capacity
returns the one-past pointer without reading position or changing memory. A
selected record is cleared, flags become 3, its embedded motion is reset in
place, and only then is input XYZ copied. Radius/scalar retain incoming values,
including negative and unordered values; no clamp is added. Timer stores current
frame, previous(frame-1) with i386 wrapping, fraction(float(frame)), scale rooted
at canonical animation time and init flag 1. Damage is copied, accumulated damage
is 0, limit 999999 and period 4. Position may alias the chosen area, so the native
clear-before-read order is observable and preserved.

```bash
scripts/repo-python scripts/test-secondary-damage-areas.py
scripts/repo-python scripts/build-match-unit.py --unit create-secondary-circular-damage
scripts/repo-python scripts/compare-linked-function.py --unit create-secondary-circular-damage
```

The complete cold primary PE/MAP/PDB owner is 194/native 194 and every byte matches
after exhaustive three-field replay: both actual memset 477420 calls and the
canonical 4B2ED0 timer scale. Current producer receipt, complete native CFG/return/
neighbor and incoming-caller review are retained; no external interior entry is
present. It enters the canonical exact ledger, with origin still indeterminate.
No fake receiver, inert object or padding is used. An initial value-initialized
motion temporary emitted a complete 217-byte diagnostic; the observed in-place
reset removes that extra object and produces the native 194-byte owner.

Real-CRT checks use actual area, timer and easing sources. They pass exhaustion,
lowest/last free selection, other-bit inactive reuse, clearing of old data,
unchanged prefix/neighbors/canary/input, signed frame endpoints, exact float
representations at INT_MIN/INT_MAX, negative radius, signed-zero/NaN copies and
clear-before-read aliasing. The initial test link exposed the timer TU's actual
easing dependency; that real source is included. The float assertion compares
stored representations rather than an expression susceptible to x87 excess
precision; fixed endpoint bit patterns are also checked. The producer's bounded
source gate passes, without original runtime or full damage execution claims.
Completed producer comparison/test families and raw review are discarded.
Next 43ACC0 geometry and the reviewed 43A470 tracking initializer, then actual
439630 shot creation before the real hit burst/update and 1438 damage.

## Shot tracking and burst geometry prerequisites

`SecondaryShots.hpp` checks the actual 78h shot stride and timer/motion/state/ID/
tracking/damage/dimension/descriptor offsets. The actor pointer at shot+54 and
owner+A58 matches the existing reference-record view at owner+AAC; no second
reference root is introduced. The file/shot prefix ends 8258, while emitter and
beam storage beyond it remain separate observations rather than an invented
complete class or allocation claim.

The real tracking initializer 43A470/11 now clears tracked actor+54 and serial+64
and returns 0. Its fastcall inputs are the actual create-call protocol (ECX owner,
EDX shot, stack creation argument), not unused register-forcing parameters.
The complete cold normal-COFF single-function COMDAT has zero relocations and
all eleven bytes match with the current target/source/tool receipt. The prior
individual table/neighbor/interior-entry review supports canonical exact entry;
origin remains indeterminate. A real-CRT call through that callback type checks
both writes, zero result, repeat use and every retained record byte.

Burst-offset 43ACC0/30 is exact. Like every physical polar-pair owner it is the
inline `__asm` FSINCOS primitive already exact at 0040D640 (ECX spill, one
reduction, extended products, two float stores); C `cos`/`sin` forms compiled to
separate FCOS/FSIN and an EAX receiver. Its sole direct caller is the actual
43A950 burst. Huge-angle/FP exception parity and original runtime remain open.
See [the knowledge base](KNOWLEDGE_BASE.md#duplicate-body-owners-trace-hooks-and-standard-abi-leaves).

```bash
scripts/repo-python scripts/test-secondary-shot-support.py
scripts/repo-python scripts/build-match-unit.py --unit initialize-secondary-shot-tracking --unit secondary-shot-offset
scripts/repo-python scripts/compare-coff-function.py --unit initialize-secondary-shot-tracking
scripts/repo-python scripts/compare-linked-function.py --unit secondary-shot-offset
```

The bounded support gate passes. Completed normal/linked comparison families,
real-CRT outputs and raw geometry review are discarded; selected recipes stay
replayable from source. Next reconstruct complete 439630/928 retained-shot factory,
using actual ANM/lookup/timer/RNG/angle/motion/sound owners and this real tracking
callback. Preserve other descriptor callbacks as real indirect dependencies;
passing prepared null-callback examples cannot close their product behavior.
Then actual 43A950 hit burst/update 43AA50 and 1438 damage join the group.

## Complete retained-shot factory source

`CreateSecondaryShot` now supplies the entire 439630/928 owner, preserving the
existing reference root and 78h retained records. Checked 34h descriptors retain
signed damage/emitter/script/sound, the actual callback fields and native offsets.
Emitter coordinates/angle use indexed E4h observations at owner+81D8/+8224, while
beam-active words use owner+C430. These helpers are projections into prepared
owner storage, not new globals or invented nominal array/allocation bounds.

A type 2 already-active beam returns zero before looking for an unused record.
The first state 0 record among 256 is selected; full capacity returns zero without
geometry/RNG/ANM/callback/sound effects. The record is reused, not cleared.
State/descriptor/damage/dimensions are written; timer resets to current 0/fraction 0/
previous -1 while preserving initialized scale and other flags. Hit/signaled,
tracking and unrelated motion words remain retained unless the real create
callback changes them. Emitter 0 copies input XYZ; other emitters scale integer
coordinates by double 1/128 and set Z 0. Type 2 marks that emitter's beam slot.

Angles 995..999 use the emitter angle when emitter is nonzero. From 1000 onward,
nonzero emitters consume two actual RNG32 values: unsigned-double conversion,
float-rounded signed units, float-rounded angle offset by float-pi/12 and speed
jitter. Emitter 0 always takes the ordinary angle path, including sentinel values.
Each chosen angle is normalized twice. Retained radial flag 1 controls the actual
motion branch: ordinary velocity comes from real 465390; radial motion preserves
velocity, updates radius and normalizes angle+speed twice. Offsets subtract the
resulting velocity before adding the captured input/emitter position.

The captured file creates a layer 23/script+5 VM using actual allocation/binding/
interpreter/publication. Actual lookup preserves first-match duplicate-ID behavior.
A VM with mask 20000000 receives the descriptor angle and mask 4. Type 2 creates a
second script 8 VM through the current file. Then the configured create callback
runs with actual owner/shot/argument, optional signed sound queues with current
shot X, and the captured looked-up primary VM receives translated XYZ. Missing
VM paths retain the native clear-ID followed by dereference; no safe return is
invented. Other descriptor callbacks stay stored as actual dependencies.

```bash
scripts/repo-python scripts/test-secondary-shot-factory.py
scripts/repo-python scripts/build-match-unit.py --unit create-secondary-shot
scripts/repo-python scripts/compare-linked-function.py --unit create-secondary-shot
```

The retained cold complete primary is 877/native 928. PE/MAP/PDB ownership and
exhaustive decoding cover all 31 linked fields. Twenty-eight resolve uniquely
through real source symbols to canonical native destinations. Two double 2^32
corrections differ from native float operands, and one float-rounded pi constant
has no unique public MAP symbol; these three fields remain explicitly unbound.
The frontier recipe records the proven subset and cannot authorize exactness.
Independent decoding also checks all 30 native external fields against these
bindings, the one extra lookup call and the three open constants. Candidate
+339/+447 use double 2^32 versus native float 4A3E10; +383 has the same float-rounded
pi value as native 4A3CD8 but lacks a unique public symbol. No wrong-width target
binding is invented to normalize these fields. The strict complete-size comparator rejects it. No partial/prefix/masked credit
or new exact row follows. Lookup remains an extra call versus native inline
loops; register/save/frame/scheduling and ANM position/layer register choices
also remain open codegen questions.

The isolated context initially specialized fixed RNG/renderer/ANM arguments.
Independent actual lower-service receivers/arguments now retain their general
contracts. Only actual script binding and polar support TUs use ordinary COFF,
restoring observed thiscall entries (including polar ECX) without fake signatures.
The genuine hit burst is the next caller evidence, rather than arbitrary profile
or source-form searches. Historical primary families remain deleted.

The real-CRT graph passes both critical-section modes using actual interpreter,
ANM, lookup, RNG, angle/polar, tracking initializer and sound owners. Cases cover
first/final slots, full pool and active-beam early return/nonaccess, retained
motion/timer fields and unrelated owner bytes, ordinary/emitter/sentinel/radial
paths, both uint high-bit corrections, primary/auxiliary VMs, actual opcode82
rotation flags, duplicate IDs, rejected script binding and optional sound.
A new high-bit case rebuilds only the changed test TU before relinking the
unchanged owned graph. No owned provider is replaced with a test return.

The factory's bounded dependency gate passes for these prepared inputs and the
known hit-burst descriptor's null-create path plus actual tracking initializer.
Other configured create/update/hit callback bodies, loader/configuration domain,
bootstrap, original runtime and full damage execution remain explicit product
obligations. Next implement actual 43AA50 update using exact 194 producer, then
43A950 hit burst with this real factory and mutable descriptor, then 1438 damage.
Completed factory families and raw reviews are removed after retaining findings.

### Restore inline animation lookup and native random constants

The native 928-byte owner performs both registry walks inline, and reads the
renderer only for a nonzero ID. Restore that structure, the single bounded
256-record scan, the aggregate coordinate capture, and the native RNG scaling
expression. Under the pinned VC9 x87 producer the unsigned random conversion
uses the native single-precision 2^32 correction constants and double scaling;
there is no added intermediate rounding in the generated path. The actual
AngleMath support TU in normal COFF gives the float-rounded pi constant an
unambiguous symbol.

The first inline-lookup build was 965/928 with 29/30 native roles bound. The
selected cold graph now emits **917/928** with **30/30** native linked roles,
no unbound or extra fields, and summed absolute field-offset deviation 138.
The earlier 877-byte context had an extra lookup call and three unbound
constants. The recipe's old field offsets are replaced by independently
decoded native offsets; no candidate offset is used as a target binding.
The strict comparison rejects the 11-byte extent mismatch: no exact credit.
The real VC9 CRT factory fixture passes both lock modes, full capacity and
beam gates, duplicate-ID selection, retained timer/motion state and all
original cases, plus eight cases immediately around the 995/1000 angle
boundaries (four added cases in each lock mode).


### Recover the shot scan and returned animation-ID homes

The selected next cold graph is **926/928** with all **30/30** native
field roles, no extra or unbound fields, and summed absolute field
offset deviation **46** (prior 138). A do-while over the actual bounded
256-record scan restores the native compare/increment/advance/back-edge
instruction sequence at offsets 30h--3Eh. Explicit direct branches for
the emitter angle choice and named by-value AnimationVmId results retain
the native conditional and result-capture structure. The selected
source uses no new ABI declarations, artificial alignment, or assembly.

The diagnostic do-while alone was 924/928, deviation 61; direct angle
branches kept that extent and reduced deviation to 56. The named return
values reduce it to 46 at 926 bytes. A different loop with a return inside
gave the prior 917/138; expanding the registry for-loops into separate
do-while blocks left 926/46 unchanged, so it is not selected. The full
affected cold build and receipt reproduce 926/46; strict extent comparison
still rejects. The remaining frame, argument registers, and early exits
require further work; no exact credit. Recompiled factory and relinked
the preceding real CRT fixture with its retained support objects. All
existing cases, including the angle-boundary and capacity checks, pass.

## Actual burst-shot update closes exact

`UpdateSecondaryBurstShot` supplies 43AA50/100 with the real two-input fastcall
callback contract. State 2 returns immediately. Ordered positive speed decreases
by double(float 0.1), with final float storage; it is not clamped, and crossing
zero does not activate the effect until the next callback. Nonpositive/unordered
speed sets state 2, signals animation event 2, then reloads canonical 4B4514 and
creates actual circular damage (radius 12/scalar 1.4/frame 15/damage 4) at the current
shot position. The callback's incoming owner is a real but unused input; it does
not replace the canonical owner read after the event. All paths return zero.

```bash
scripts/repo-python scripts/test-secondary-shot-burst-update.py
scripts/repo-python scripts/build-match-unit.py --unit update-secondary-burst-shot
scripts/repo-python scripts/compare-linked-function.py --unit update-secondary-burst-shot
```

Complete cold primary PE/MAP/PDB ownership, current producer receipt, exhaustive
six linked fields and every byte replay with zero differences across the entire
100-byte native boundary. Native returns, callback-table reference, neighboring
separation and absence of external interior entries are reviewed. It enters the
canonical exact ledger; origin remains indeterminate. Actual area/event/lookup/
timer sources and independent lower inputs preserve their contracts. A genuine
descriptor callback installation keeps the observed fastcall entry, without a
fake receiver or parameter. Historical accepted contexts are not replayed.

The real-CRT graph passes state 2 nonaccess, positive/overshooting/infinite speed,
next-call activation, negative/signed-zero/NaN speed, first/last/full area slots,
zero/missing animation IDs, first-list duplicate precedence, child propagation/
marker suppression, unchanged record/prefix/neighbor data, actual timer/area
values and repeated-call suppression. Full capacity still receives the event
and state transition. Event's shared TU also references ExecuteAnimationVm, so
the real interpreter graph is linked after the initial missing-dependency error;
no owned body is replaced. These checks exercise the nonexecuting event path,
not a reconstructed player bootstrap or original-game runtime. Completed producer/
test families and raw review are removed after findings are retained.

Next actual 43A950 hit burst through the real 928 factory and writable 4B3358
static descriptor, then 1438 damage. The update and exact 194 area producer are
now available for the descriptor's actual nonnull update callback.

## Actual six-shot hit burst and writable descriptor

`EmitSecondaryShotHitBurst` now supplies the entire 43A950/243 callback with the
observed three-input fastcall contract. Incoming owner and target position are
unused; current canonical 4B4514 is reloaded in each iteration, and shot XYZ is
read after actual offset calculation on every pass. One actual RNG32 result is
converted as unsigned double to a float-rounded signed unit, multiplied by double
float-pi with another float store, then normalized. Six iterations publish the
angle, construct a radius 12 offset, add current XYZ, invoke real 439630 and
normalize float(angle+double(float pi/3)). The sixth post-call normalization is
retained even though its result is not published. Full capacity does not shorten
the loop, RNG protocol or shared angle publications. The callback returns zero.

The actual writable descriptor 4B3358 is now a typed source definition with the
reviewed field values: interval 30/damage 2, zero XY offsets, 24x24 dimensions,
angle 0/speed 3, emitter 0/type 4, scripts 8/9, sound 40, null create/other/hit pointers
and the actual UpdateSecondaryBurstShot pointer. Only angle is written by the
burst. Every created record points to this same object. The 12-byte temporary's
XY offset and XYZ position share their checked common prefix; Z is initialized
zero and then added, preserving native negative-zero+positive-zero behavior.
Typed initialization is source ownership, not full product/data exact acceptance.

```bash
scripts/repo-python scripts/test-secondary-shot-burst.py
scripts/repo-python scripts/build-match-unit.py --unit emit-secondary-shot-hit-burst
scripts/repo-python scripts/compare-linked-function.py --unit emit-secondary-shot-hit-burst
```

Complete cold primary PE/MAP/PDB ownership and exhaustive decoding cover 241/native 243
and all 15 linked fields. Thirteen bind uniquely, including descriptor base and
angle+14 references. The double 2^32 correction at candidate+38 differs from the
native float operand; pi at+65 matches the native float-rounded value but lacks
a unique public symbol. Both stay explicitly unbound. All fifteen native external
destination multiplicities are checked against the thirteen bindings and these
two open fields. The strict complete-size comparator rejects the owner. Aligned
prologue/epilogue, stack slots, loop branch/alignment and commuted Z-add operands
also differ. No forced register, copied bytes, padding or masked credit is used.
The supported factory/update remain 877/100; canonical old contexts are preserved.

Independent real lower-service inputs and genuine callback installation retain
general callable contracts. Actual binding/polar/offset support TUs use ordinary
COFF to preserve observed thiscall entries; primary remains /GL. Both the final
comparison and real-CRT driver use precise ordinary offset support. The initial
fast-math test helper was recompiled alone and the unchanged real graph relinked
before final verification; no irrelevant historical cohort was rebuilt.

Both-lock real-CRT checks pass positive/high-bit RNG samples, six/three/zero
available slots, final angle after all six publications even at capacity, actual
shared descriptor pointer/retained record fields, signed-zero Z, all ANMs/script 13/
translated offsets/sound pans, unchanged original shot/target/prefix/neighbors
and actual nonnull update invocation. For the prepared speed 3 shots, 31 decrement
callbacks leave state 1; the 32nd activates state 2/event 2 and exact 194 circular
area creation. A further callback adds no area. These are direct owned-callback
examples, not reconstructed frame scheduling or original-game runtime.

The bounded hit-burst dependency gate passes with actual factory, geometry,
update, event and area providers. The known nonnull damage callback can now be
used without a null/test replacement. Loader/configuration domain, other
configured callbacks, bootstrap, FP exceptions and whole product remain open.
Completed comparison/test families and raw hit review are discarded.
Next 439ED0/1438 joins all 256 shots, special dispatch and 128 timed areas before
the actor state/creator and concrete ending/controller group.

## Complete damage integration

[The full damage owner](SECONDARY_DAMAGE.md) now joins all actual providers,
including same-pass six-shot mutation and distinct shot/area FP/modulo protocols.
Cold complete primary1279/native1438 has all21 fields bound; strict size rejection
retains its nonexact frontier. Both-lock actual-graph CRT cases pass. The next
[retained-effect package](SECONDARY_EFFECTS.md) supplies the concrete controller's
prerequisites rather than substituting null descriptor callbacks.

## Preserve the concrete cycle

Ending 414AF0 dispatches the actor+103C callback after clearing primary/count
drop state. Its known callback 44A890 reaches 44AF00; that controller creates
`UFO_EtBreak2` through 412990, reentering state 413840. A complete ending gate
therefore needs this R04/R06 group, not a null hook or replacement callback.

The dispatch, its actual subowners and the complete damage owner are now sourced.
The controller's retained-effect dependencies, original seven-row descriptor
provider and complete1700-byte controller are also supplied in
[effects](SECONDARY_EFFECTS.md). State updater and actor creator now have complete
source. The outstanding runtime dependency is the full actor instruction
dispatcher; follow its [service queue](ACTOR_INSTRUCTIONS.md) before executing
the recursive state/creator/ending/controller cycle.
Keep native frontiers, source gates, original runtime and whole-product closure
separate.


## Rotated contact prerequisite for the actor hook

The distinct437A80/637 owner now has complete source in
`SecondaryRotatedContact.cpp`, using negative-angle float trig results,16-times
reference extent near margins and unscaled inner margins. All outside/near
rejections are ordered; NaNs proceed to the state gates. Rectangle returns1
only after calling the real transition for nonpositive grace, whereas the
circle returns1 even when positive grace skips that call. Shared host/state/
flag gates affect only inner contact, preserving near result2.

Cold full primary623/native637 retains491 differing/missing positions, including
14 missing bytes; all seven fields bind actual CRT math/constants/owners and
transition. EAX position/RET12 and repeated trig return roundings are recovered,
while frame14h/34h and spill/branch layouts remain nonexact. Expanded actual-
provider source examples pass both locks, rotated/edge/unordered/signed cases
and real ANM/transition side effects. No callback or virtual fixture replaces
an owned provider. See [full rotated contact contracts](ROTATED_CONTACT.md)
and continue the actual41B4D0 hook after the rest of the callback prerequisites.

## Rounded graze-derived setting query (00421880)

The independently reviewed37-byte owner reads the existing signed setting
at base+38h (the same field incremented by the graze service), divides
it by100 with truncation toward zero, and subtracts the signed remainder
of that quotient modulo10. The resulting multiple of ten is returned.
This is an integer quantization of the observed field, not a new global
or an assertion about its original nominal name. Seven direct calls
were identified in the still-open41FCC0h and425C20h owners; at420AECh
and426B3Fh EAX explicitly points to the canonical settings base4B0C40h.
The independent settings probe retains that physical input role.

The selected VC9 cold PE/MAP/PDB build owns43/native37 bytes, with
no linked fields. The first division agrees with the native signed
reciprocal multiply/shift, but the compiler transforms the second
remainder/subtract into a reciprocal divide/multiply. An /Os trial
uses two IDIVs and owns24 bytes; the ordinary generic inline
quantization helper again produces43 bytes. The native uses one
reciprocal divide and one IDIV with the quotient/remainder subtraction.
No artificial volatile, assembly or padding is introduced. The strict
comparator rejects the extent; source presence is not exact acceptance.

The bounded real-CRT source fixture passes seventeen cases covering
positive/negative quantization boundaries, zero, INT_MIN/INT_MAX,
and bytewise preservation of the settings record. Run
`scripts/repo-python scripts/test-session-graze-value.py`. This is
semantic source evidence, not an exactness claim.
