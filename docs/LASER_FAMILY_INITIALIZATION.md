# Infinite and curve initialization before native family execution

`LaserFamilyInitialization.cpp` supplies the complete nominal virtual Slot04
owners: infinite42AB80/543 and curve42C3F0/815. Both take ECX receiver and one
stack record pointer, return0 in EAX and RET4. Their native inputs, callbacks,
buffers and timer/motion writes are distinct from the line initializer758.
Source, exact codegen, concrete-family construction and runtime equivalence
remain separate obligations.

## Shared VM protocol

Copy the complete input extension before state or VM operations:208h infinite,
1E0h curve. Install state/unknown010 as3/1 and2/2, respectively; the line uses2/0.
These are separate words. Snapshot the signed descriptor/variant words into
common+450/+452, Reset first VM and install its actual sprite selector/owner
at VM+4AC/+4B0. Use the actual preserving185-byte binder, which does not Reset.
If a callback exists, call it with event2, then assign VM event2 and execute the
actual interpreter. First flags apply masksFFFFFF3F/F0C7FFFF and OR20/C00000.

Read the live variant and capture the current global manager's file+488 after
first execution. Reset second VM, assign both tail bytes+49D/+49C=16, then regular
BindScript(variant+35h), callback/event2/execute and flags masksFFFFFF3F/F0FFFFFF,
OR20/800000. The second regular binder clears the pre-bind tail writes; do not
move them later. Files, variant inputs and fields observed after callbacks must
not be replaced by stale snapshots or a single global-owner capture.

## Infinite543

Its initial data contains position+0, angle+18, value020+20, length+24, speed+2C,
sound+40, ID+48, offsetDistance+4C and signed descriptor/variant+50/+52. Remaining
record bytes stay opaque. Copy all208h bytes. VMs are at+660/+B14. First script
comes from the actual D0h descriptor row; selector428AC0 is shared with line.

After both VM executions, queue nonnegative sound at x0, then copy the live
settings position. If offsetDistance!=0 (including unordered), add the actual
paired polar(angle,offsetDistance) to x/y, leaving z copied. Store live length
to+6C, constant2 to+70, **input ID to+80**, unknown65C=0, live speed to+74 and angle
to+68. Thus this initializer overwrites the ID published by the generic factory;
do not move generic publication after the virtual call to restore that serial.
The factory still returns its captured manager's live serial after the call.

There is **no protection-timer setup**, second/third timer reset or velocity
polar call in this owner. Preserve velocity+5C/+60/+64, value078, other base
storage and timer values rather than importing line defaults. The constructor's
untouched+65C is first written here; extension speed+2C=8 was only its pre-copy
construction default.

## Curve815 and actual allocations

Its initial data contains position+0, angle+C, value010+10, speed+14, signed
descriptor/variant+18/+1A, signed nodeCount+1C, offsetDistance+20, sound+1D8 and
the final opaque word+1DC. VMs are at+634/+AE8. First script is signed descriptor
+D9h, with no descriptor table lookup; its selector is the separate42E6D0 body.

After the second VM flags, call actual CRT **malloc**, not new[]: first
nodeCount*56 bytes into+FA0, then nodeCount*20 into nodes+F9C. Sizes use32-bit
unsigned multiplication. Do not insert zeroing, failure guards, negative-count
clamps or old-buffer frees. The56-byte record type/contents remain unreviewed;
this owner leaves that allocation uninitialized. `storagefa0` now records the
observed pointer role without changing the FA4h class extent or constructor's
untouched tail behavior.

Copy live position, optionally add polar(angle,offsetDistance), then initialize
each20-byte node with the full position, live angle at+C and speed at+10. The
array pointer and signed count are live reads, not one cached allocation/count
pair. Existing physical node consumers retain their compatible20-byte view.

Set protection timer to30 using the real timer protocol, queue nonnegative sound
at x0, and SetFrame(-1) on **secondTime only**. Finally store value010 to+70,
angle to+68, speed to+74 and set velocity x/y using the actual paired polar.
Leave length+6C, velocity z+64, first/third timers and other base bytes alone.
No geometry buffer fill, protection clear or arbitrary node compaction is added.

## Actual curve sprite callback19

The callback at42E6D0 was missing from the function inventory. Its complete
four-instruction19-byte extent ends in RET at42E6E2, followed by CC padding.
The sole raw entry pointer is the actual curve initializer's VM selector write;
full unaligned pointer and exterior E8/E9 scans find no interior reference.
No verified original symbols/authorship/TU are known, so origin is indeterminate.

`SelectLaserCurveSprite` uses the real shared fastcall callback contract: VM
ECX, incoming sprite EDX. It ignores the incoming sprite and descriptor, reads
the signed owner variant at+452 through VM+4B0, and returns variant+1E0h.
Complete cold pinned VC9 normal-COFF19 bytes, zero relocations and every byte
replay exactly. This is separate from line's17-by-3 descriptor selector.

The actual-ANM/real-CRT driver passes both timer states through the preserving
binder and real interpreter sprite opcode, retaining this selector and producing
the expected sprite dimensions with variant-472 ->sprite8. Direct source calls
check ignored incoming values, an invalid unused descriptor and both signed-short
extremes. Synthetic descriptor rows and passive owner input are test data, not
canonical table data or native-family construction.

## Complete comparisons and remaining gates

| Nominal initializer | Candidate/native bytes | Candidate/native fields | Full differing/missing positions |
| --- | --- | --- | --- |
| LaserInfiniteInf::Slot04 | 482/543 | 13/13 | 514, including61 missing bytes |
| LaserCurveInf::Slot04 | 736/815 | 16/16 | 786, including79 missing bytes |

Each cold primary owner has complete matching PE/MAP/PDB identity, exhaustive
decoded fields and unique actual symbol/canonical-target bindings. Include the
infinite indexed descriptor displacement, all malloc and lower calls, selectors,
timer globals and constants. No linked field, internal branch, missing byte or
fixed local destination is masked. Strict acceptance rejects both complete
sizes; neither enters the exact ledger.

Required actual providers in this same context independently replay completely
with zero differences: base123/all3 fields, infinite constructor73/6, curve
constructor62/5, normal-ABI VM constructor107/1, Reset315/1, preserving binder
185/4, line selector59/2 and curve selector19/0. The real Stage VM member array
construction retains the constructor-address ABI; source declarations do not
invent register parameters. Other concrete virtual and descriptor/data owners
remain open, so the diagnostic anchor PE is never executed as a game or fixture.
The source examples above execute the real binder/interpreter/selectors without
claiming these full initializers or native-family runtime closure.

```bash
scripts/repo-python scripts/build-match-unit.py --unit select-laser-curve-sprite
scripts/repo-python scripts/compare-coff-function.py --unit select-laser-curve-sprite
scripts/repo-python scripts/build-match-unit.py --unit initialize-laser-infinite --unit initialize-laser-curve
scripts/repo-python scripts/compare-linked-function.py --unit initialize-laser-infinite
scripts/repo-python scripts/compare-linked-function.py --unit initialize-laser-curve
scripts/repo-python scripts/test-animation-vm-execution.py
```

The two initializer comparisons intentionally reject retained frontiers. Continue
the remaining dispatcher direct-callee register in producer/consumer order;
retain concrete virtual/data/native-family execution as the separate R06 gate.

## Infinite-family command decoder (0042C1A0)

The +00 virtual entry consumes the 18 packed 18h-byte control records starting
at +4AC, using the signed cursor at +42C and active flags at +430. Stop at
cursor >=18, a zero type, or a nonconcurrent instruction while any active
flag is set. Type 80000000h advances without action, 200h copies the raw
third 32-bit word to protection +44C, 2000h selects state 3, and 10000000h
changes first-VM flags at +ADC using the raw third word's zero/nonzero test.
Unknown types advance without a side effect. Neither the concurrency word
nor the third operand is interpreted as a float in this family.

`LaserInfiniteCommands.cpp` supplies the complete natural member source.
The selected cold normal-COFF contribution is 163/179 bytes, without
relocations; the strict size check rejects it. The native decoder compares
four explicit types and has separate memory increments in both VM-mode
arms, followed by the live cursor comparison. VC9 combines the advances
in the ordinary source. The explicit switch and volatile cursor controls
produced 155, 193 and 175 bytes and did not recover the full layout; keep the
ordinary typed source instead of imposing artificial qualifiers. The focused
real-CRT command fixture passes concurrency/stop, unknown and sentinel types,
raw negative-zero and NaN payloads, both VM masks, and the 18-record limit.
No exact ledger promotion.

## Infinite-family update (0042ADA0)

The complete slot+08 owner first dispatches virtual +00, then processes the
1000h wait at +188 and decrements the protection word only while the initial
active-control flags are nonzero. It grows length towards the live target at
+474, turns by the scaled +470 angle delta, conditionally copies the tracked
actor's raw position (+1074), and applies the three separately rounded motion
components at +460. The native four-entry switch implements startup (3),
fade in (4), active (2), and fade out (5). Startup only enters fade in; the
fade-in completion falls into the active expiry test, which in turn falls
into the fade-out test after resetting the timer. A zero fade-out duration
can terminate the same update. No additional tick of firstTime is invented:
the outer list owner advances it.

The active and fade-in phases classify rotated contact only for length >16.
The contact width is half the live width below 32, otherwise width minus
(16+width)/3. Classification 1 invokes virtual +18 on the reference position
with full 32x32 bounds, flags 0 and protection 1. Classification 2 registers
graze only when firstTime.current is divisible by three. The primary VM
gets X/Y scales from live width/length and sprite dimensions with the two
observed flag-bit updates; the secondary VM runs only when +78 is ordered
zero. Expiry returns 1 without executing either VM.

The first cold graph produced 848/native852 bytes but specialized the frame
argument of SetStageTimer to zero. Retain the actual family initializer
(which assigns frame 30) alongside the actual command, timer, angle, contact
and graze providers. The aligned-vector and aligned-scalar controls were
880 bytes with excess 0x18 scratch storage and were discarded. Reusing the
real scalar/vector scratch lifetimes without artificial alignment, and
retaining the two native flag writes without intermediate float spills,
produces **856/852** in the final selected cold graph. All 22 external field
roles bind and all five local switch fields exist in order; their offsets
and branch destinations are not all identical. The candidate has an
unaligned 0x10 frame instead of the native aligned 0x10 frame. Strict extent
comparison rejects it. ExecuteAnimationVm remains an external named anchor
in this bounded comparison, not an executable surrogate or exact provider.
The actual timer contribution retains the 59-byte general frame assignment.

### Restore native extent and phase-tail order

The next selected cold VC9 build is **852/852** bytes. Reverse the fade-in
predicate to put the timer reset and active-state transition on the primary
path and the width computation on the shared tail, matching the native
case layout. Give the contact-width value its own scope and publish the
rectangle's X and Y in the native order. Keep the first VM as the explicit
receiver for both flag writes, scale assignments and execution; this yields
the native receiver-relative flag and scale fields rather than laser-relative
stores. The diagnostic phase-only and phase/contact variants were 856 bytes;
the explicit receiver reduced the complete body to 852. The scale-local and
aligned-aggregate variants grew to 880 and 864 bytes, so they were discarded.

All 22 external linked roles and five local switch fields are retained with
complete decoding and no unbound fields. The sum of absolute external field
offset deviations fell from 94 to 64. The native aligned frame and remaining
register/branch scheduling are still different; the strict linked-field
manifest rejects the candidate. No exact credit is assigned. The new source
fixture also covers the width boundary at 32, negative-zero second-VM gate,
contact rectangle and preservation of unrelated primary VM flags.

The independent VC9 real-CRT source fixture exercises the actual command
member, timers and angle helper, including wait/expiry and protection gates,
length clamp, scaled displacement, follow-position capture, all four phases,
zero-duration fall-through, contact/graze branches, width calculation and
first/second VM dispatch. Test-only virtual and contact/animation observers
record arguments, not reconstructed game providers. It passes; no native
runtime equivalence or exact credit is claimed.

### Match the curve turn control

For the curve family's +30 control at 0042D800, the original angle return is
stored immediately in the object, then reloaded for the real polar call.
The previous ordinary expression allowed VC9 to keep the rounded angle in a
local temporary. Qualify the actual angle storage to preserve those observed
memory operations, and capture the rounded updated speed independently.
Keep the genuine control timer and both real math providers. Complete the
formerly empty native linkage manifest with the two scale loads, AddAngles,
SetPolar and AdvanceStageTimer calls. The selected cold primary contribution
is **137/137 bytes**, all five fields at the native offsets and zero differences;
add the exact ledger row. The affected existing +50 countdown also passes
its complete 57-byte, two-field cold replay. No other exact unit is changed.
The new VC9 real-CRT fixture uses the actual turn/wait bodies and their real
math and timer providers; it checks scaled speed/angle and polar lanes,
untouched Z, timer advancement, expiry-only flag clearing, and countdown
completion. It passes. The separate infinite decoder's additional ordinary
loop controls (163, 157 and 158 bytes) did not improve the selected 163-byte
source and were discarded.

### Recover vector-control temporary storage

The line and curve slot+2C implementations at 00429520 and 0042D890 both
have the native aligned 0x14 frame, three rounded scaled-vector components
and one reused scalar slot for the two absolute-value tests and the angle
return. Their earlier natural source produced 225/231 bytes. Aligning the
actual scaled vector restored 231 bytes but placed the vector and scalar
four bytes too low (12 displaced bytes). Instead capture the float scalar
explicitly for both comparisons and the angle assignment and give that
actual local its observed eight-byte alignment. The vector remains an
ordinary three-component value. Both selected cold contributions are now
**231/231**, all five linked fields at the native offsets, with only six
byte differences at +106..111: the X addition uses the scaled operand as
its initial x87 load instead of the live X. Operand spelling, implicit
vector temporaries, by-value parameter and qualifier controls did not
recover this last order; do not force it with artificial qualifiers.
Neither owner enters the exact ledger.

The VC9 real-CRT `test-laser-vector-controls.py` passes for both nominal
families, including scaled acceleration of all three components, angle
calculation, equality at the rounded-float threshold, timer advancement
and expiry that clears only the active control bit.


### Restore the shared wide motion-scale capture

The native update loads the shared animation time scale once before
computing the three velocity products, retains it in the x87 stack,
and rounds each product to its own single-precision coordinate before
adding that coordinate to the position. Express the captured scale as
a natural double local; this does not widen the stored coordinate
products. The selected cold pinned VC9 primary contribution is
**852/852**, with all 27 linked fields (22 external and five local)
at their native offsets and with the native aligned 10h frame and
ESI/EDI entry saves restored. External field-offset deviation falls
from 64 to **0**.

The strict complete replay now reaches the byte comparison and reports
**122 differing bytes**, rather than rejecting the linked-field
layout. The remaining differences are localized to the movement
instruction scheduling, contact-width argument staging and first
animation VM scale/flag publication. No exact credit is assigned.
A separate wide contact-width control grew the retained-provider
candidate to 856 bytes with deviation 69 and was not selected.

The actual VC9 CRT fixture passes the previous update cases and a new
4097-by-4097 per-coordinate rounding discriminator, cancelling
position sums and signed-zero Z. The fixture uses the existing real
command and timer providers, with contact/graze/VM observations at
their established test boundaries. No target-runtime equivalence is
claimed.

```sh
scripts/repo-python scripts/build-match-unit.py --unit laser-infinite-update
scripts/repo-python scripts/compare-linked-function.py --unit laser-infinite-update
scripts/repo-python scripts/test-laser-infinite-update.py
```

### Keep contact and VM scale quotients wide until publication

The native contact-width expression remains on the x87 stack until the
float argument is written, and the VM scaling quotient precedes the
corresponding dirty-bit publication. Keep the actual intermediate values
wide, then round only at the call or field store. The independent
retained-provider controls reduce the normalized differing byte count
from 122 to 112 (contact) and 100 (scale). Combining both yields a
complete **852/852** owner with all 27 native fields at their exact
offsets and **90 differing bytes** in strict cold comparison.
The aligned 10h frame, saved ESI/EDI, and switch targets are retained.
A float motion-scale capture grew to 864 bytes; a separate motion
vector retained 852 bytes but 108 differences. Neither is selected.
The remaining differences chiefly concern the early phase load, x87
motion instruction scheduling, and sprite operand registers. No exact
credit is assigned.

The recompiled real CRT fixture passes five additional width/scale
examples, including signed zero, both float neighbors of 32, fractional
width, rounded quotient publication and preservation of unrelated VM
flags. It retains all prior motion, phase, contact and graze examples.

### Capture the live sprite operands independently

The native scale paths load the sprite pointer from the embedded first
VM separately for the two quotients, while keeping the explicit VM
receiver for dirty-bit publication. Express both pointer captures
directly from the embedded VM. Capture the wide first velocity product
before its single-precision store, preserving the per-coordinate
rounding contract. The selected complete cold graph is **852/852**,
all 27 linked fields at native offsets, with **67 differing bytes**
(previously 90). The sprite tail now agrees in native instruction order
and operand registers; the remaining differences concern movement
scheduling and the early phase load. No exact promotion.

In retained-provider diagnostics, independent sprite capture alone
reduced the count to 68. A separate first product or consumption of
the motion scale in the Z product gave 67 with sprite capture. Reversing
the first product's operands did not improve it. Aggregate position
publication and an explicit old-position snapshot each grew to 876
bytes; a separate phase local and explicitly spelled additions did
not improve the 68-byte difference. Retain the straightforward
per-component stores and the named wide first product.
The full affected real CRT fixture passes, including the rounding and
width/scale cases from the preceding checkpoints.

### Preserve ordered live position accesses

The native motion block reads each live XYZ coordinate and publishes its
separately rounded sum before reading the phase selector. The prior C++
version allowed the phase read and selector subtraction to be hoisted into
the first x87 product, and exchanged the Y addition operands. Qualifying the
actual position access retains the three coordinate read/store pairs and
the following phase read in native order. The selected complete cold
contribution is **852/852** with all 27 linked fields at the native offsets,
and only **seven differing bytes**, offsets 256--262 (prior 67).
The sole remaining instruction difference is the first velocity product:
native duplicates the live x87 scale before multiplying by the X memory
operand; the candidate loads X and multiplies by the retained scale.
No exact credit is assigned.

An independent qualified phase read alone gave 13 differing bytes.
The selected position access gives seven, with or without that separate
phase qualification. Commuting the Y operands and several ordinary
first-product captures or multiply assignments gave no further improvement.
Keep the actual position accesses, not the redundant phase qualification
or unsuccessful product variants. Full real CRT update regression passes,
including the separately rounded products, signed zero, followed position,
contact and both VM scale publications.

#### Isolate the first multiply from temporary placement

A fresh selected `laser-infinite-update` replay reproduces **852/852**,
27 linked fields at the native offsets, and exactly seven differing bytes
at `+100h..+106h`. This is a single x87 stack scheduling difference, not
an unbound constant, missing rounding point or different VM ABI. Native
loads the global scale, duplicates ST(0) and multiplies by `[EDI+460h]`.
The candidate loads the same scale, then loads X and multiplies by ST(1).
Both store the first rounded product at `[ESP+0Ch]` and agree from there.

Retained-provider controls with a qualified live scale, qualified velocity,
a float first-result capture, and an in-place wide result constructor leave
those seven bytes unchanged. Two separate source scale captures recover the
leading ST(0) duplicate but add a register multiply-pop/exchange sequence,
giving 856 bytes instead of 852. A float-scale constructor with a separate
result can produce the native memory multiply, but spills and reloads the
factor and adds a temporary vector copy (884 bytes). Splitting motion and
contact scratch storage retains the size but moves the motion homes and
worsens the byte comparison. These observations constrain the remaining
work to preserving the live scale and the current result homes while
recovering the memory multiply. Capturing the factor before the optional
follow changes the prefix without fixing the multiply; copying the velocity
into a local grows the body to 876 bytes. The `/fp:except` and `/fp:strict`
controls grow the body to 856 and 924 bytes; the latter spills the factor.
The vector multiplication operator from the related laser controls, tested
with a direct scratch initializer, reproduces
the 856-byte duplicate/multiply-pop shape with a float factor and the
852-byte seven-byte frontier with a double factor. A primary-only `/fp:fast`
control shrinks unrelated code as well (816 bytes), not a local solution.
None of the controls replaces the selected source or receives exact credit.

## Curve-family strip drawing (`0042CCA0`)

The curve vtable +0C is a complete 911-byte owner. The retained node record
contains XYZ, angle and segment length at offsets 0/0C/10; the vertex buffer
at +FA0 holds two 28-byte vertices per node. `LaserCurveDrawing.cpp` recovers
both edge normals with float-rounded pi/2, normalization, shortest-arc
midpoint correction, another normalization and the live half-width at +464.
It writes full white diffuse color, RHW 1, normalized longitudinal U and
V from first-VM corners 0 and 2, planar Z zero, and the separate stage
translation after the node-relative position has been rounded. The actual
strip provider receives the live node count times two and the original
buffer. Its status is ignored. After that call the owner rereads count and
renderer and draws the second VM at the current tail when firstTime.current
is no greater than node count. No extra native-unobserved count guard is added.

Initial cold 916/911 had 36 fields (several named constants remained anonymous);
using literal float-rounded double constants and preserving the live renderer
read gave 920/911, 37 bound fields. Reading the previous node's angle only
after normalizing the current edge restores the remaining two pi/2 references.
Selected cold full primary contribution: **918/911**, **39/39** uniquely bound
native roles; the strict extent check still rejects it. No exact promotion.
The VC9 real-CRT strip fixture passes straight geometry, opposite edge UVs,
white diffuse/RHW, untouched buffer guard, +/-pi seam, the live renderer read,
tail timing and empty-list submission. It uses real normalization/polar and
test-only renderer observations, not native runtime equivalence.

## Curve-family node update (`0042C770`)

The curve +08 owner is 1,327 bytes with 29 direct linked fields and a live
virtual dispatch. `LaserCurveUpdate.cpp` decodes repeatedly while control
completions request redispatch. It calls the same ordered controls as line,
plus flag 400h/slot+50 before flag 1000h's inline timer. Decrement the signed
protection counter only after an active-control iteration. Retain the native
rounded float lower scale comparison. Once decoding ends, shift all five
words of each history node backwards, add raw velocity (not another global
scale multiplication) to the head and publish its XYZ, angle and segment
length. The live node count is at +470. The node field projection is shared
with strip drawing; the lifetime layout is not changed.

The protection timer at +438 counts down whenever it is positive or control
400h remains active. Otherwise scan all live nodes against the four ordered
screen rejections using the base width at +70. Native calls polar on the
head angle/length in that scan, even though the visibility predicate reads
the node coordinates. Return 1 before contact/VM work if all nodes are outside.
The original scratch Z lane has no dominating initialization in this extent;
the maintained source initializes it to zero rather than reproduce an
uninitialized read. The planar contact provider reads only X/Y.

The segment walk excludes the tail, computes a midpoint at half the stored
segment length along the node angle and accumulates the lengths. Contact
starts when the accumulated length is at least 16, with unordered values
excluded. Native `FCOMP` against the accumulated length followed by
`TEST AH,41h; JP` rejects greater and unordered outcomes for the
constant-side comparison, but accepts equality.
Class 1 dispatches +18 on a live reference position and a 32x32 rectangle
with forced protection. Reload the count on every iteration, since the
rectangle worker can truncate the curve. Class 2 registers graze at most
once when secondTime.current is divisible by three. Execute only the second
VM, then advance the second timer using its captured scale.

The selected cold graph retains the actual rotated-contact and graze source
providers and an explicit ANM execution symbol binding (the non-runnable
linked anchor harness is not a game). Complete primary contribution:
**1,281/1,327** (previously 1,278), all 27 candidate fields bound uniquely, two native double
1.0 references missing in the inline decrement paths. Strict extent check
rejects; no exact promotion. The VC9 real-CRT focused fixture passes ordered
11-control dispatch and redispatch, full history records, raw motion under
fractional scale, all-outside removal, protection/wait countdown, live
truncation, below/equal/above-16 thresholds, unordered accumulated length,
graze rate and single second-VM invocation. The selected cold owner now
uses the native 41h status mask and a full-word graze latch. The two unit
scale multiplications remain folded by VC9, and the frame remains aligned
unlike native.
Virtual/contact/ANM observers are test-only; runtime equivalence is open.

## Match both family deceleration controls (`00429400`, `0042D6E0`)

The existing natural slot+34 bodies for line and curve are now accepted in
their selected, targeted cold VC9 graph. Both complete **279-byte** primary
contributions replay all five linked fields at native offsets with zero
byte differences. This verifies the existing source rather than inventing
another owner or counting a size-only result. The native optional sound
comes from line+638 or curve+630 and runs before the restart count, live
angle addition, magnitude capture and timer reset. The expiry arm still
publishes velocity but does not advance the reset timer. Preserve the
unchanged velocity Z lane and unrelated control bits.

The new real-CRT `test-laser-deceleration-controls.py` fixture uses the real
polar and timer providers. It exercises fractional deceleration, restart
sound ordering with a test observer that changes the live command fields,
first-use timer initialization, retained alternate scale on terminal reset,
family-specific sound offsets, silent expiry, count/flag updates and XY
publication without overwriting Z. Both families pass. The sound observer
is test-only; the selected comparison binds the actual sound enqueue source.
The vector-control operand-reversal trial did not improve either 231-byte
owner (still six differences at +106..111) and was reverted; no new source
or exact claim for those two.

## Line and curve packed command decoders (`00428B00`, `0042D030`)

The complete +00 virtual bodies are 1,604 and 1,712 bytes, respectively.
`LaserPackedCommands.cpp` shares their typed command/control projection,
with compile-time family distinctions. The line command array begins at
+484 and curve at +47C; both have eighteen 24-byte records and a signed
cursor at +42C. The third and concurrency words are raw integers where
used as such. Both stop on zero type or nonconcurrent work with active
flags; only curve rejects a type overlapping an already active flag.
The common controls initialize the observed timer, magnitude, angle,
vector and count members. Control 4 resolves -990/990 sentinels and
preserves vector Z. 10h/20h/40h share the decrement control storage and
use a speed fallback at -999. Control 100h mutates the command count
in place after a positive signed-count test. Curve alone accepts 400h,
using its actual slot+50 timer. 20000h and 40000h both address +1BC,
not two adjacent timers. The 1000h countdown has native first-use init.

The 800h rebind captures the actor document and indexed descriptor
script before resetting the first VM and writing bytes +49D/+49C. The
80000h request uses the head endpoint XY, forces Z to zero, clears the
full 214h record with followupSound -1, and copies both command records'
payloads and the entire 18-record control array. Packed descriptor and
variant are both unsigned bytes, pattern excludes the high transition
bit, and firstControl is the low byte. The cursor advances before
emission and again after return; the high bit calls virtual transition
with both arguments zero and advances once more. Preserve signed cursor
jumps, raw id/protection, positioned sound and VM flag masks.

The initial selected cold graph includes the real timer, geometry,
polar, VM reset/binder, sound and emission source. Complete primary
contributions are **1,564/1,604** and **1,652/1,712**. The external role
counts are 21/23 and 22/24; both retain all seven decoded local switch
fields and the native 16/32-byte selector maps. The missing roles are
one of two calls to the shared +1BC timer and the inline memset replaced
by the genuine request constructor. Strict extent checks reject both;
no exact promotion. The real-CRT fixture `test-laser-packed-commands.py`
passes both family protocols, raw bit payloads, control concurrency,
reference angle and polar, timer initialization, live command mutation,
rebind, two-record request copying, cursor jumps and high-bit transition.
It uses the real request constructor, emission loop, timer and VM reset;
record creation, sound, binder and virtual transition are test observers.

### Retain the two native shared-timer dispatch arms

Use separate constant-bit cases for 20000h and 40000h, both targeting
+1BC, instead of joining the cases before the store and call. The natural
source now retains both native timer invocations. Selected cold complete
owners are **1,596/1,604** (line) and **1,684/1,712** (curve), with 22/23
and 23/24 external roles and seven local fields each. All selector bytes
remain identical; the only missing external role in each is memset,
replaced by the genuine separately compiled request constructor. A
primary-only /Ob2 control did not improve the result and was discarded.
The selected cold rebuild and both-family real-CRT fixture pass again;
strict extent checks still reject. No exact promotion or change to the
accepted shared request constructor is claimed.
