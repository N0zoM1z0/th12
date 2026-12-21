# Animation VM execution — R02 B source gate

`AnimationVmExecution.cpp` supplies the complete first source candidate for
`00455630..004588EF`. It covers all 110 explicit opcode arms, default advancement,
event dispatch, frame updates and exits. R01 A/B/C and R02 A supply its lower
services. The real-CRT source examples and selected helper caller-context checks
are complete. The source dependency gate passes; exact acceptance remains open.

## Instruction and execution layout

`AnimationVmInstruction.hpp` supplies an eight-byte header and four-byte operand
union. Instruction length advances in bytes, not operand counts.

| Offset | Field | Native interpretation |
| --- | --- | --- |
| +0 | opcode | Signed word; dispatch adds one before unsigned <=111 guard |
| +2 | byteSize | Unsigned word used to advance the instruction pointer |
| +4 | time | Signed word compared to current VM time +6C |
| +6 | references | Unsigned word; each opcode decides which operands honor it |
| +8 | operands | Variable four-byte words, with integer, float, byte and halfword views |

Opcode 100 tests word masks 100h/200h at `004567B0`/`004567CD`, selecting
operands 8/9. This corrects R00's earlier byte projection. Opcode 65 instead
reads packed unsigned halfwords at +8/+A, attested at `004564DA`/`004564F3`.
Neither field permits generic reference resolution for every argument.

`AnimationVmExecutionState.hpp` supplies a VC9-checked 4B4-byte physical projection.
It preserves the argument, tween and scene layouts without claiming an original
nominal class. The +488 update, +48C draw, +4A8 execution and +4AC sprite-selection
slots remain distinct. The +524 additive vector aliases `g_MainRuntime`; the
vector rooted at `004CE8D0` is separate storage. Layout assertions also cover
saved timer/instruction state, both flag words and generated storage.

## Complete owner behavior

The captured instruction determines ordinary advancement even after callbacks.
Opcodes 0/64 and unsupported values advance through the default path. Jumps
reload the script base after the timer call. Event search retains the last -1
marker fallback, saves the full timer and instruction, and clears the pending
event. Wait subtracts one script frame but still performs motion, UV, tween,
geometry and hook work before the normal tick.

The sprite hook returns the selector used by binding. File and ASCII fallback
loads occur after that hook. Random sprite selection always uses the secondary
RNG and has no zero-span guard; integer random opcode 40 does have that guard.
Raw control fields, byte truncations, operand evaluation order, wrapped integer
arithmetic and writable destination fallbacks are retained per opcode.

Float comparisons use ordered C++ predicates. In particular, opcode 37's native
`FCOMPP`, `TEST AH,5` and shared parity branch at `00455A8A..00455B03` implement
ordered greater-than; a decompiler's apparent negated less-or-equal expression
would incorrectly accept NaN. Opcode 39 likewise uses ordered greater-or-equal.

Frame processing preserves motion before tweens, one-step UV wrapping, complete
color channels, parent-relative ribbon positions and generated strip closure.
The final timer update is inline, matching the absence of a native timer-advance
call there. Ordinary exits restore the captured global time scale. A nonzero
+4A8 hook result returns before both the tick and restoration; no unconditional
cleanup guard is introduced.

## First complete native comparison

The `execute-animation-vm` recipe cold-compiles the actual interpreter with 28
real provider sources, including the related/inherited factory, pool,
publication and script-binding recursion. It preserves independent exact
producer inputs. The diagnostic anchor PE is never executed.

The native manifest accounts for 435 fields across all 12,992 bytes, including
271 direct call sites to 40 targets and all 112 private table entries. The
non-address `AND ECX,600000h` operand is deliberately excluded. Fixed local
addresses remain fixed; they are not normalized into new candidate offsets.

The initial complete PDB contribution is **13,744 bytes**, versus **12,992**
native bytes. Full candidate decoding covers **421 fields**, including 113
local fields. The strict Oracle rejects its unequal complete extent. No prefix
comparison, size-only credit or exact ledger entry is used.

Candidate lowering merges some native suffixes: float reads have 84 rather than
92 call sites, and sprite binding and child lookup share tails. Conversely,
acos/atan have two sites each rather than one. One pooled double constant
(6.2831854820251465) lacks a unique MAP public; the other external candidate
fields resolve to manifest symbols with their actual addends. These are
codegen/ownership frontiers, not permission to relax acceptance.

## Source examples and next checks

`scripts/test-animation-vm-execution.py` passes with synthetic scripts/globals,
the actual interpreter and real lower/factory/pool/publication/binding owners.
Its only provider fixtures are six unexercised D3DX SDK math entrypoints that
terminate the test if called. All owned drawing providers needed for linking
come from maintained source; no diagnostic anchor code is executed.

The driver checks entry/disabled ordering, fractional and forced clocks, the
early-hook scale exception, wrapped arithmetic, writable operand fallback,
zero-bound RNG consumption, packed opcode 65, high reference bits in opcode 100,
all six float comparison predicates with NaN, event fallback and timer restore,
wait-frame work, sprite-hook cursor/file mutation, negative sprite fallback,
secondary random sprite selection, real child binding/publication recursion,
ribbon/arc vertices and closure, and UV updates before velocity tweens.

The initial child test incorrectly expected flags2 bit 0 to survive binding.
Native `0046176F` sets it before `00461797` calls BindScript; BindScript calls
the complete VM reset at `00454D3F`. The existing exact reset clears that bit.
The test now checks zero after successful child binding, preserving the native
ordering rather than moving the write after reset.

## Actual helper caller-context replays

Seven explicit `-vm-context` selectors cold-build three primary-owner contexts.
Each uses the actual VM/factory/binding SCC, without the old probe entry. The
independent R01/R02 A recipes and their accepted producer inputs are unchanged.
All complete contributions decode. The float argument reader now passes
strict replay; the other six remain nonexact. Among those, primary alpha alone
reaches the native full size and enters replay.

| Owner | Candidate/native bytes | Candidate fields | Retained finding |
| --- | --- | --- | --- |
| Secondary color initializer | 220/216 | 1 | Capture/store scheduling remains different |
| Primary color initializer | 220/216 | 1 | Capture/store scheduling remains different |
| Primary alpha initializer | 132/132 | 1 | Actual caller restores three stack bytes and RET12; 35 differing bytes remain |
| Generated creator | 803/805 | 46 | All native field sites represented; EDI VM and 38h frame differ from native EBX/28h |
| Generated update | 604/598 | 3 | Existing register/closure frontier remains |
| Generated draw | 29/26 | 2 | Existing fan-forwarding register frontier remains |
| Float argument reader | 568/568 | 48 | Exact in this graph and the independent graph; see [argument owners](ANIMATION_VM_ARGUMENTS.md) |

The creator's near size does not establish near exactness: full instruction
review still finds different center-position capture/copy lowering and register
allocation. Alpha's actual ABI is useful new evidence, while its first 35 bytes
still schedule mode/initial capture differently. Preserve both context variants
for R09 production TU/type/flag convergence; rendering consumers also inform the
R01 C frontiers in R03. ST0 precision establishes the returned hardware value,
not the original C++ float/double nominal declaration.

```bash
scripts/repo-python scripts/build-match-unit.py --unit execute-animation-vm
scripts/repo-python scripts/compare-linked-function.py --unit execute-animation-vm
scripts/repo-python scripts/test-animation-vm-execution.py
scripts/repo-python scripts/build-match-unit.py --unit configure-animation-secondary-color-tween-vm-context --unit configure-animation-color-tween-vm-context --unit configure-animation-alpha-tween-vm-context --unit create-generated-animation-vm-context --unit update-generated-animation-vertices-vm-context --unit draw-generated-animation-vertices-vm-context --unit read-animation-float-argument-vm-context
```

Use each explicit helper selector with `compare-linked-function.py --unit` after
its cold build. Only the float reader passes these comparisons. No historical cohort
replay is needed. Complete generated families may be removed after findings are
retained; their next comparison requires a cold build.

R02 B's source dependency gate passes: the complete owner, layouts, direct
providers and recursive binding interfaces are present, reviewed and exercised.
R02 C now integrates real interpretation into relevant binding/update/event/host
consumer drivers. Existing narrow fixture tests remain useful only as boundary
protocol evidence until replaced or supplemented with actual execution. Source
examples do not establish original-game equivalence or whole-product closure.


## Meaningful file-member binding and bounded baseline

Binding now has a real file receiver and VM/index inputs, retaining TH12's
lack of a VM-file write. Its canonical392-byte primary and ASCII391 are complete
exact, but this interpreter primary remains13744/12992 with421/native435 decoded
fields and strict complete-size rejection. Its binding support is399/392/all1/
full359, using EAX VM, ECX index and stack file/RET4. One bounded cold replay of
the exact prior source/recipe checkpoint gives the same399-byte binding body;
complete role-replayed old/new binding bytes have zero differences. The two
interpreter extents/field counts also agree, without claiming full byte equality
or exactness for the interpreter. No float/table/callee guard is relaxed.
See [file ownership, native ABI and baseline](SPRITE_BINDING_OWNER.md).

## Float operand flow and generated modes

The float operand path keeps the literal or resolved value wide until the
opcode rounds it. The generated drawing modes clear the other bits of the
mode field and set the requested mode. In 104 and 105, decode the width in
its own arm, then share the width store and count read. Move the arithmetic
and generated-mode arms into native relative order. The missing-instruction
and nonzero-hook exits share the stop return without restoring the clock;
explicit stop opcodes still restore the scale before reaching that return.

That cold `execute-animation-vm` checkpoint was **13,280/12,992**
bytes with 425/435 linked fields and 267/271 direct calls. The preceding
13,736-byte baseline had 421 fields and 262 calls. The dispatch table still
has all 112 entries and the same 110 destination classes. Case-order
inversions fell from 438 to 182; neither that measure nor the closer size
establishes a byte match. Strict comparison still rejects the complete extent.
Seven affected exact context units still replay with zero differences. The
real-CRT fixture checks both generated-width masks, a referenced width of
16,777,217 rounded at storage, and the subsequent referenced count write.

Opcodes 104/105 now emit the native generated-mode masks and share the count
read after the width write. They still share the float resolve call, which is
separate in the native arms. Opcode 97's second read, opcode 102's binder,
and the event marker's timer call still fold. Operand spills and the VM and
instruction registers remain different; the frame is `0xF4` instead of
`0xD4`. A `/fp:fast` control overshot at 11,920 bytes and lost call roles.
Do not adopt it as a substitute for the native narrowing and ordered tests.

## Scalar stores and captured instruction advance

Opcode 102 binds on its own path, then advances from the captured instruction
instead of taking the live cursor from the sprite hook. Opcode 97 advances
explicitly after both inherited-child offset writes. This restores 102's own
binder and the second float read in 97. The result paths of 27, 45 and 46
share a store. Opcode 17 joins at destination resolution only for a reference;
its literal write and opcode 41's random write remain separate.

The selected cold owner is **13,380/12,992** with 428/435 linked fields and
269/271 direct calls. All 110 destination classes remain. The per-case interval
deviation falls from 1,278 to 1,080 despite the larger extent. The frame grows
to `0xFC` versus native `0xD4`, and the binder still stacks its file argument
instead of passing it in EDX. The strict comparator rejects the complete owner.
The cold VM-context float reader remains exact. Complete field replays of the
other affected exact owners in receipt-checked diagnostic relinks have zero
differences. The real VC9/CRT examples check the randomized selector's file
and cursor changes, inherited XYZ writes, and the scalar math store paths.

### Cubic position operands and live event samples

Opcode 100 binds its operands to the captured instruction lanes and selects
the literal or resolved double result before narrowing into each vector
component. This drops the candidate's redundant float argument spill/reload
pairs without collapsing any of the nine float reads. The curve controls
still precede the duration read, and the endpoint is decoded Z, Y, X after
the initial position selection. Where entry or opcode 63 tests the event,
carry that signed sample into the marker search instead of loading it twice.

The cold owner is **13,348/12,992** bytes with **428/435** fields and **269/271**
direct calls. Opcode 100 is **533/460** (was 564), the event interval is
254/206 (was 257), and the interval deviation is 1,046 (was 1,080).
The new curve path still duplicates the literal load on the two sides of
its branch, and the initial-vector copy, stack homes and VM register remain
open. The independent timer and 104/105 float reads are still missing;
strict comparison rejects the complete extent.

Doing the same reference-return rewrite in every float operand loses six
more reader sites and adds two math calls. The common-result version also
loses those six readers despite shrinking the full owner. Keep the change
scoped to the cubic position tween. The real VC9/CRT tests distinguish high
mask bits, all referenced curve lanes with float rounding, the extra-offset
initial branch, and signed event marker selection from fallback. The seven
accepted units that include the execution TU cold-replay with zero differences:
the float reader, both VM event owners, inherited creation, billboard draw,
primary stage transition, and replay startup.

A receipt-checked follow-up groups the two simultaneously live controls in a
two-element vector array before their separate VM writes. It gives
13,332/12,992 bytes, a `0xE4` frame and 515/460 for opcode 100 with the same
call roster. It also grows the neighboring opcode-48 interval by 18 bytes;
it needs separate whole-owner verification before selection. Replacing the
two writes with a block copy keeps the smaller frame but gives 13,336 bytes
and a slightly worse interval deviation. Neither array trial is selected.
Applying the reference-lane load to opcode 48 alone gives 334/317 (was 349),
with both sets of three reads retained. Writing its components directly after
the three reads instead reduces the interval to 283/317 and the frame to
`0xE4`, losing the aggregate-copy shape. Neither is selected.

### Unselected timer, frame and TU controls

Capturing the event at its test and compiling the timer provider with `/Ob0`
restores the event timer call (270/271 direct calls), but the vector tween step
in that graph grows from 906 to 929 bytes against 883 native. Separating the
non-inline timer entry from its private inlined stage-tween assignments also
restores the call and keeps the full 59-byte timer support body identical. A
shared provider change must account for both call and inline sites in other
native owners; neither variant is selected. Normal COFF for the whole timer
TU in the current graph recovers the event call at 13,316 bytes and 270/271
calls, but stacks the timer receiver instead of passing EAX. The timer grows
from 59 to 63 bytes and the vector step shrinks to 866/883. Do not select
that profile to satisfy the call count alone. The 104/105 count-only join
and per-arm literal-load controls did not restore the last folded float read.

Moving the X-motion prefix into the lexical wait region did not change the
size, call roster or interval deviation. An explicit dispatch loop in place
of redispatch jumps inlined two more timer calls and grew to 13,684 bytes.
Joining the argument and interpreter sources in one TU preserved the selected
body size, call roster and interval deviation of the earlier checkpoint; the
float reader still replayed zero differences. Retaining the real sprite-by-ID
caller in the current VM link did not restore the binder's EDX file argument:
the binder remained 399/392 and the interpreter audit was unchanged.

### Independent generated width and position staging

Keep opcode 104's narrowed width as a distinct float payload before joining
opcode 105's count read. The four-byte copy preserves the narrowed bits
without a second floating-point store. This restores the missing float
reader in the 104 interval without widening the stack frame. Applying a
volatile temporary or readback only to 104 also separated the calls, but
expanded the frame to `0x184`; applying it to both arms folded them again.

Pair the two live cubic control vectors while retaining the per-lane read
order and separate VM stores. Apply the captured-lane decode to opcode 48
but keep its two aggregate position writes. This recovers part of the
neighboring interval lost by the two-vector-only control. Combined with the
separate 104 capture, the selected cold worker is **13,336/12,992** bytes,
**429/435 fields**, and **270/271 direct calls**. Its frame is `0xE4` instead
of `0xFC` (native `0xD4`), interval deviation 1,024 instead of 1,046,
104/105 are 63/52 and 94/94, and the 100/48 intervals are 515/460 and
352/317. All 110 destination classes are retained. The event marker timer
still inlines. The equal-size 105 interval and call roster give no exact
credit; strict whole-owner comparison still rejects the extent.

The source fixture covers signed-zero literal widths, referenced width
rounding and shared count writes, and both opcode-48 position destinations
with referenced values at the float rounding boundary.

The reported 75 interval includes the native wait continuation and X-motion
prefix; its 102-byte deviation is not missing opcode-75 logic.

### Fill the opcode-48 vector in operand-read order

Assign the resolved Z, Y and X directly into the local vector, then copy
that vector to the destination selected before the reads. This removes a
second round of x87 spills to build the aggregate from three separate
scalars, without writing to the VM during resolution. Both destination
paths and all six reference-reader sites remain separate. The two local
vectors have disjoint code paths; forcing one shared source variable makes
case 48 too short and increases the opcode-100 interval.

The cold primary build reproduces the retained-object relink with the
current script binder: **13,056/12,992**, all 435 linked roles, and 112
switch entries. Opcode 48 moves from **352 to 320/317** and interval deviation
from 472 to 440. The frame remains CCh against native D4h. The native
operand loads, register assignments and destination order still differ;
no exact credit follows from the shorter interval. The VC9/CRT fixture
passes all eight reference masks for both destinations, including literal
negative zero, narrowing of referenced large integers and preservation of
the entire other vector.

### Stage the cubic tween target without rebuilding it from scalars

Opcode 100 stages the target after its independent control-vector writes
and initial position selection. The cold primary reproduces **13,040/12,992**,
with 100 at **463/460**, interval deviation 424 and all 435 linked roles.
The VC9/CRT fixture passes with the identical source snapshot. Applying
the same rewrite to 56 makes its interval too short (306/327 versus the
selected 322/327), so that arm is unchanged. Strict comparison still
rejects the whole interpreter extent.

All seventeen affected accepted graphs passed the prior opcode-48 scoped
cold replay. Replacing only their interpreter object with this source in
retained-object relinks keeps all seventeen complete owners at zero
differences. These relinks do not refresh producer receipts or assign new
exact credit. The new cubic-target source also cold-replays the actual
float reader and both batch entries with zero differences.

Re-linking through actual host registration and its retained interpreter
keeps the 13,336-byte ANM extent, `0xE4` frame and 270 call roles. The native
event path marks flag bit 0 before publishing the next instruction; a control
with that source order changes the local code but does not recover the timer
call or reduce the full extent. Neither control replaces the selected recipe.

### Default-vector copies and narrow comparison lanes

The 56 and 59 setup paths each read the external default vector twice,
writing all three words of the first control before writing the second.
Plain aggregate assignment reused the first three reads. Two raw
vector copies restore all six missing absolute operands without widening
the frame. Volatile component reads also restore the operands, but enlarge
the frame to `0x16C`. Narrow the target components only after the captured
float resolver returns, preserving the 56/59 operand order and both initial
position sources for 56. An explicit branch for the initial copy widened
56 to 340 bytes; keep the common initial copy.

For 29/31/33/35/37/39, read the captured literal lane without widening and
round each resolver result into its own float home before the comparison.
This retains all twelve calls and all six predicates. The comparison-only
control reaches 13,300 bytes and interval deviation 988, but its 29/37 arms
are still 98 versus 68/65: the literal loads and ordinary-advance tail are
duplicated. The local-float and pair-array controls both give 13,328 bytes.

The cold worker at this checkpoint was **13,312/12,992** bytes,
`0xE4/0xD4` frame, and interval deviation 996. Its 56/59 intervals are
322/327 and 294/282, respectively. There are 435 decoded fields, but they
are not the native set: the event `SetStageTimer` call is still inlined,
adding a scale reference in its place. The closed-ribbon double two-pi
literal has the native value but no public label for its operand. The strict
comparison rejects the extent. The fixture covers bit-exact default-vector
copies (signed zero and NaN payload), both 56 baselines, and the comparison
rounding boundary for all six predicates. All seven affected exact units
cold-replay with zero differences.

Splitting the real timer assignment from its private inline uses in the
vector and fog steppers gives 13,264 bytes, all 271 call roles, the native
206-byte event interval, and no extra absolute role. The anonymous two-pi
literal remains. The timer itself retains the native 59-byte EAX/stack shape
with just the scale operand relocated; the vector step remains 906/883.
This retained-object diagnostic does not replace the selected source or recipe.

### Bind the closed-ribbon turn constant

With the same maintained angle source built as normal COFF, the VM's
`fdivr` operand names the compiler's public `__real@401921fb60000000`.
In the all-LTCG recipe, the exact same float-rounded double was pooled at
an anonymous address with the angle providers. Normal COFF leaves the
complete VM extent, frame, call count and interval deviation unchanged and
retains both angle service extents. This native-ABI provider mode is selected for `execute-animation-vm` only.
All native absolute roles resolve. At this checkpoint the remaining extra
scale reference belonged to the inlined event timer.
Combining normal angle objects with the timer split gives 435 decoded roles
with no missing or extra absolute or direct-call roles at 13,264 bytes.
This is a semantic operand audit, not matching native field offsets.

The initial split timer diagnostic retained the eight exact standalone
stage/timer contributions and six of seven sampled exact consumer graphs. It shrinks
`BeginPrimaryStageSceneTransition` from its native 103 bytes to 29 by making
its assignment an out-of-line call. Using the real inline assignment at
that native inline site restores all 103 bytes and three bound fields in
a diagnostic link. Marking the timer declaration `noinline` only in ANM
has no effect. Do not select the provider split before reviewing its other
native inline sites and replaying its actual affected consumers.

Both scene transition starters inline the frame assignment. Their native
scale stores are at `004058BF` (frame 60) and `00405847` (frame 30). The
circular damage allocator also inlines the assignment, with a dynamic
frame and a scale store at `00439173`. The green trail (frame 1), pulse
(frame 0), and ribbon emitter (frame 0) store the scale at `0041067E`,
`00410782`, and `0046A2B8` respectively, followed by their inlined frame
stores. If the timer provider is made out-of-line for the animation
interpreter, preserve the inline assignment at these sites. A recipe
which includes `StageTween.cpp` may use such a site only through a
support owner; a zero timer-call count in the primary manifest alone
is not evidence that the recipe is unaffected.

On the 13,300-byte cold owner with the new publisher source, the split
assignment diagnostic reaches **13,248/12,992** bytes, with all **271
calls and 435 decoded roles** and none missing, extra or anonymous. The
206-byte event interval still differs in register choice and control
destinations. Explicitly testing for a missing fallback only after failing
to find the requested marker restores the native fallback branch shape;
it keeps the same extent and role set and does not recover the out-of-line
call without the provider split. The out-of-line provider and explicit
inline assignment preserve the green-trail initializer (308 bytes, nine
fields) and circular-damage allocator (194 bytes, three fields) in
receipt-checked diagnostic re-links. That diagnostic preceded the
cold replay of the inline consumers.

### Preserve the event assignment call

The source keeps `SetStageTimer` as the out-of-line entry and uses
`AssignStageTimerFrame` at reviewed inline sites. The VM confirms the
requested marker or falls back to the last wildcard; a missing fallback
rewinds the active timer without modifying the saved timer or cursor.
The bounded VC9 fixture checks a negative matching frame, first-use flags,
fallback priority and the saved state when no marker exists.

Cold `execute-animation-vm` is **13,248/12,992** bytes with all 271 calls and
435 decoded roles, 110 destination classes and interval deviation 936. Its
59-byte timer provider also matches the native body with the scale field
bound in this graph. Opcode 63 has the native 206-byte interval, but its
registers and destinations still differ. The VM frame stays at `0xE4`
(native `0xD4`), and the strict complete-size check still rejects the VM.
All 61 affected exact units pass targeted cold replay, and both the animation
VM and stage-drawing real-CRT fixtures pass. The 83/87/99 frame and flag
controls below are separate, unselected trials.

### Diagnose the opcode-83 frame spill

At `00456E41`, opcode 83 reads the three old offset words as integer
payloads, then alternates clearing an offset lane and storing the captured
word to position. The maintained aggregate assignment constructs a second,
zero-valued `CameraVector`; VC9 materializes all three zero lanes and copies
through that stack temporary. Snapshot the old vector, clear each lane
individually, and copy the corresponding captured word with `memcpy` to keep
raw payloads rather than round trips through x87. Three word locals and one
captured vector give the same extents and frame, but schedule the loads
differently.

In the outlined-event graph, this reduces the interval from 97/73 to 73/73
bytes and the whole frame from `0xE4` to native `0xD4`. The owner is
13,200/12,992 bytes, with all 271 calls and 435 decoded field roles. The
three clears no longer use stack homes; the register choice and load/store
schedule still differ. This is a receipt-checked diagnostic, not a match.

Opcode 99 computes a bit-4 XOR delta and jumps into opcode 87's bit-0
read-modify-write at `00457C8B`. A shared nonvolatile delta tail on top of
83 gives 13,184/12,992 bytes, keeps the `0xD4` frame and both complete field
rosters, and changes 99 from 55/33 to 35/33 bytes. Opcode 87 still uses a
register for the full flags word; making the final XOR volatile recovers
33/33 and 19/19 intervals but grows the frame to `0x174`. Use the native
bitfield representation instead: with unsigned one-bit fields at 0 and 4,
VC9 emits the common memory XOR and the branch into 87 while retaining the
`0xD4` frame. Combined with 83, this gives 13,192/12,992 bytes, all 435 roles,
and interval deviation 854 rather than 936 for the outlined event alone.
The VM/instruction registers and branch locations still differ. These arm
changes need their own cold replay before selection.

### Select the raw offset snapshot and secondary flags

Cold-built the canonical `execute-animation-vm` with the reviewed opcode
83/87/99 changes selected. The offset snapshot uses three raw component
copies, preserving signed zero and NaN payloads. The secondary flag word
has a four-byte union projection with the primary RNG and frame UV bits;
its offset remains `0x480` and the full allocation remains `0x4B4`.
The original raw word remains available to existing consumers.

The receipt-checked full-owner diagnostic reports **13,192/12,992** bytes
(previous 13,248), a native `0xD4` stack frame (previous `0xE4`), and
435/435 decoded fields including 271 REL32 and 164 DIR32 fields. Strict
comparison still rejects the owner on size; the extra 200 bytes and
register/branch scheduling remain open. The first build timed out during
support compilation; the second cold producer completed. The existing
`OffsetSnapshotAndSecondaryFlagWrites` fixture covers payload preservation,
bit truncation and unrelated flags; it was not rerun in this checkpoint.
No exact status or accepted ledger entry is changed.

### Remaining frame and branch placement

The nominal opcode-75 interval is 41/143 bytes, but the native subtraction
body ends at the jump at `00456450`, making its actual path 45 bytes. The
following bytes are the event-wait rewind and first angular-velocity arm,
not missing subtraction work. Placing explicit rewind and X-update labels
beside case 75 in the timer-split source still leaves the compiler's
interval at 41 bytes with the same complete call and field rosters.

A control on the selected opcode-67 graph also moves the event scan into
case 63 and tries the rewind label with and without the first angular axis
beside case 75. All four combinations remain 13,092/12,992 with the `0xCC`
frame, interval deviation 476, and all 435 roles. The rewind/first-axis
block still does not follow the subtraction in the linked extent. Moving
source labels alone does not reproduce the native placement; no trial
replaces the selected source.

The 182 body-order inversions come from moving the two stop destinations
from after the comparisons to the end; the other 108 destination classes
remain in native order. Sharing an explicit comparison outcome over all
12 arms shortens the worker to 13,248 bytes but moves the integer 28 arm
from 59 to 79 bytes (native 52) and raises interval deviation to 1,012.
Using a named advance continuation or reversing the condition at the join
leaves that result unchanged. A float-only join reproduces the baseline.
Separate plain returns and a common exit label outside dispatch both leave
the 182 inversions. The split stop intervals remain 7/7 and 35/34 bytes.

The high local slots serve returned child IDs in 88/90/91/92/95 and the
56/60 vectors. The selected captured float lanes for both scale tween arms
(60/107) retain independent pairs and bring their intervals to 134/136 and
125/124, and the whole extent to 13,300/12,992 bytes. The `0xE4` frame,
435 decoded fields and 270 direct calls remain. The source fixture observes
Y-before-X RNG consumption and the independent tween flags, mode and clocks.
Direct
component stores give 13,284, and sharing one pair gives 13,280 with a
`0xDC` frame. The shared pair does not preserve the two separate native
homes; its narrower frame is not a reason to select it. The first pair
also has a real call in `PublishReadyHints` at `004237E0`. That larger
caller was retained in a diagnostic link. It left the primary scale setup
142/138 bytes (stack receiver instead of EAX), and the then-current VM grew
13,312 to 13,328 bytes. Neither real caller layout nor shared-pair storage is
selected as an ABI fix. The related primary alpha initializer now passes full
exact replay in the actual interpreter graph; see
[the tween setup checkpoint](ANIMATION_VM_TWEEN_SETUP.md#match-primary-alpha-through-the-actual-interpreter).
Applying a size preference to the entire VM instead collapses 15 native
calls, emits 11,224 bytes and widens the frame to `0xFC`; keep the preference
scoped to the alpha helper.

### Recover the random floating-point destination continuation

Opcode 41 selects its random state and resolves the maximum before generating
the float. The native store resolves a destination pointer, writes once and
advances from the captured instruction. Using the general RealTarget helper
with a switch break folded a native call into a shared arithmetic tail:
13,128 bytes and only 434 fields. Explicit destination resolution with the
captured operand reader retained all calls but added a primary RNG reference
(13,172 bytes, 436 fields). Keep the original two maximum-read paths, and
resolve the destination once before explicitly advancing. Cold canonical
producer: **13,168/12,992** bytes, all 271 REL32 and 435 decoded fields with
unchanged role multiplicities. The strict extent check still rejects the
owner. The earlier comparison-arm trial grew to 13,216 bytes and the opcode
48 branch reorder did not improve the complete extent; both were reverted.
No exact promotion; the full VM real-CRT fixture has not been rerun.

### Recover the common comparison failure advance

Native opcodes 28--39 branch to the shared instruction-advance
destination when their comparison fails and to the common conditional
jump otherwise. Express those two continuations explicitly, using the
negation of the original predicate (not an inverted ordered relation,
which would change unordered float behavior). The integer-only control
gives 13,096/12,992 bytes and preserves the complete linked field
roster. Applying the same continuation to the float arms gives
**13,024/12,992** in the complete fresh selected cold graph, down
144 bytes from the prior 13,168. All 435 native linked roles (271
relative and 164 absolute), 112 switch entries and the D4h stack frame
are retained. Summed destination-interval deviation falls from 830
to 746 bytes (the metric includes native tails between destinations).
The six float comparison arms shrink by 72 bytes in total; their
remaining excess is 12 bytes per interval. A direct local float
operand capture experiment instead gave 13,200 and was reverted.
Strict extent comparison still rejects this entire owner; no exact
credit. The real-CRT execution fixture now also tests all twelve comparison
opcodes with three ordered relations and all four literal/reference
masks (144 cases), using signed integer extremes and mixed float
references. Each branch checks the selected write and whether the
instruction timer stays at zero or jumps to frame seven. The full
affected VM execution fixture passed, including the earlier NaN and
rounded integer-reference cases.

### Recover captured float arithmetic lanes

The native arithmetic arms load a literal float before an optional reference
resolution, and round the resolved operand before arithmetic or destination
storage. Use the existing captured-float reader for opcodes 7, 9, 11, 13,
15, 19, 21, 23 and 25 rather than the wide-local general reader.
No operand evaluation order or destination fallback changes.

The selected fresh cold primary graph is now **12,992/12,992** bytes,
down 32 bytes from the common comparison-advance checkpoint. All 435
linked field roles (271 relative and 164 absolute) and 112 switch entries
remain, with the native D4h frame. Destination-interval deviation drops
from 746 to 714 bytes; four binary float arithmetic intervals shrink
from 113 to 107 bytes (native 101). The strict comparator rejects the
exhaustive field offsets despite equal extent. This is not a byte match.

The affected real-CRT execution fixture was rebuilt using the unchanged
support objects from the preceding full fixture, and recompiling the
interpreter and test source. All existing tests and the new 19 captured
arithmetic examples pass. They cover each of the nine opcodes with literal
and referenced operands and a two-reference subtraction distinguishing
single-precision rounding from wider integer arithmetic.

### Recover explicit integer reference branches

The original integer comparison arms resolve the first operand on a
separate reference/literal branch before reading the second operand.
The five three-operand integer arithmetic instructions similarly retain
independent literal/reference paths for both source operands, with
the first or second word captured before resolving the destination.
Express those explicit branches in natural C++, preserving the current
left-to-right evaluation, wrapped arithmetic and destination fallback.
An integer spill-only control gave 13,024 bytes and interval deviation
728. Explicit arithmetic branches instead give 13,040 bytes and
deviation 658; adding the six comparison first-operand branches
gives **13,072/12,992** bytes in the fresh selected cold primary graph,
with interval deviation **630** (prior 714). All 435 linked roles,
112 switch entries and native D4h frame remain. Cases 20/22/24/26
now have their native 91/83/96/96-byte intervals; comparison cases
28/30/32/34/36/38 have 52/52/52/52/52/49-byte intervals, all native.
Case 18 is 84/93. The extra 80 bytes in the whole owner mean that
this selection trades exact total extent for substantially more
faithful individual branch layout; strict size comparison rejects.
A rounded-float helper control increased deviation to 758 and was
not selected. No exact credit is claimed.

The real-CRT VM execution fixture recompiles the changed interpreter
and test source and reuses unchanged previously built fixture support
objects. It passes all existing examples and 40 new integer arithmetic
cases covering the five opcodes and all eight operand/destination
reference masks, signed division and remainder, and direct literal
destination writes. This is source protocol verification.

### Recover the two random-sprite operand branches

In opcode 102 the selector and non-selector paths each decode their
own first sprite and unsigned range. Keep the reference and literal
arms explicit for both inputs rather than using the generic integer
capture. This preserves the separate argument reads and RNG calls,
the live file selection after the selector returns, and advancement
from the captured instruction.

The fresh selected cold primary graph gives **13,096/12,992** bytes,
all 435 native linked roles and 112 switch entries. Opcode 102's
destination interval is now **240/240**, previously 212/240. Summed
destination-interval deviation decreases from 630 to 598, even
though the entire extent grows by 24 bytes. The native D4h frame
and prior integer and captured-float arithmetic changes remain.
Strict extent comparison still rejects the complete owner; no
exact credit. Explicit comparison-float arms and a general wide
reader for the cubic controls increased the deviation to 630 and
626 respectively and were reverted.

The affected real-CRT fixture was relinked with the updated VM,
test driver and changed providers. Eight additional random-sprite
examples cover all four literal/reference masks with and without
the selector, unchanged inputs, two secondary RNG calls, no
primary RNG calls, the live file replacement and the captured
instruction advance. The fixture passes. Other historical caller
graphs are not rebuilt for this checkpoint.

### Recover the integer compound-assignment operand branches

Opcodes 6, 8, 10, 12, 14 and 16 explicitly select the referenced or
literal right operand before resolving the destination. This retains
the native read-before-write order and all existing word arithmetic.
The five compound-assignment intervals now have their native lengths;
the ordinary assignment interval improves from 53 to 58 against 62.

The fresh selected cold primary contribution is **13,124/12,992**
bytes, with all 435 linked roles and 112 switch entries. Summed
destination-interval deviation decreases from 598 to 566, although
the whole extent grows by 28 bytes. The shared literal/random-result
store experiment raises the deviation to 584 and is not selected.
Scoped child-offset capture experiments also failed to improve the
selected overall layout. The strict extent comparison rejects the
complete owner; no exact credit.

The affected real-CRT VM fixture passes after rebuilding the changed
VM and driver and linking the maintained providers. Twenty-four new
examples cover the six assignment opcodes and all four literal/reference
masks, including signed division/remainder and preservation of source
words. Other historical caller graphs are not rebuilt in this checkpoint.

### Recover UV tween captures and generated-mode continuation

Opcodes 93 and 94 resolve the target using the captured float lane
before reading duration, then clear both controls. The U branch
writes its initial value before the raw mode word, while the V
branch retains its mode-before-initial sequence. Both preserve the
native single-precision target storage. Opcode 67 branches directly
to ordinary instruction advance for modes other than ten; the
generated-mode path invokes the actual geometry creation owner and
advances from the captured instruction separately.

The selected fresh cold primary graph produces **13,120/12,992**
bytes (previous 13,124), all 435 linked roles, 112 switch entries,
and summed destination-interval deviation **558** (previous 566).
The UV intervals improve from 123/115 and 127/119 to 120/115 and
124/119. The generated-mode interval still has its six-byte excess;
the explicit continuation improves the complete interval metric.
The strict extent guard rejects the complete owner; no exact credit.
Shared Z capture, explicit related-VM advances, captured width
reads, direct local UV target reads and the fmod capture trial
either grow deviation or lose/add linked calls; none are selected.
Explicit maximum branches in opcode 40 give unchanged code and
are not retained.

The affected real-CRT VM fixture was rebuilt for the changed source
and driver and relinked with maintained providers. It passes sixteen
additional UV tween examples (both opcodes, all eight masks,
ignored mode reference bit, rounded integer target and negative
zero) and two generated-mode continuation examples. The latter
verify the real allocation and callback installation, vertex center,
RNG consumption, unchanged non-generated pointer and execution of
the following marker. Historical caller graphs are not rebuilt.

### Capture each child offset as a single-precision result

The related and inherited creation arms 96/97 each read the two child
offset operands from the captured parent instruction after actual creation
and lookup. Native stores each resolved result to a single-precision
stack word before reloading it for the child field store. Keep the
reference selection and float result in a narrowly scoped operand helper
rather than letting the wide result flow directly into the child fields.
The X publication still precedes the Y read and the existing independent
advance in 97 is preserved.

The complete retained-object linked diagnostic is 13,152/12,992 bytes,
with all 435 linked roles and 112 switch entries, no missing or extra
roles, and interval deviation 540 (previous 558). Opcodes 96/97 are
148/145 and 146/142 (previous 132/145 and 130/142). This recovers the
result stores/reloads, although the outgoing argument still has an extra
spill and the full extent grows. Scope the helper to these two child
arms: applying it to 48, 100 or the six float predicates raises interval
deviation to 590, 642 or 582. The global by-value operand control also
worsens the whole layout. None is selected. These are retained-object
diagnostics, not new cold receipts or exact claims.

The real-CRT fixture was relinked with rebuilt changed sources and the
existing maintained providers. Eight new examples exercise both actual
child factories and all four offset reference masks, rounding large
signed integers, preserving signed zero and a reference-looking literal,
and continuing to the following parent marker. All pass.

### Retain wide angular results and scale motion until final publication

The native Y/Z rotation updates write the flag after calling AddAngles
and store the returned x87 value directly. A double result capture
retains that order without the extra single-word spill/reload. The
scale Y/X paths likewise multiply velocity by the live time scale,
set the flag, add the old scale, then narrow once. The old float delta
rounded the product too early. Explicit wide product captures restore
both native instruction sequences without changing the time input or
axis ordering.

The full retained-object diagnostic is 13,120/12,992 bytes (previous
13,152), all 435 native linked roles and 112 table entries, with no
missing or extra roles. Interval deviation improves from 540 to 508;
the final frame interval is 2,751/2,719 (previous 2,783). The angular
result-only control gives 13,136 bytes and deviation 524. Sharing the
angular input delta has no effect; a separate position Z input capture
worsens the interval audit. Neither is selected. The native complete
extent remains unmatched; the diagnostic reuses unchanged provider
objects and is not a new cold receipt.

The affected real VC9 CRT source fixture recompiles the interpreter
and test driver and passes all examples, including signed scale
products at the single-precision rounding boundary (4097 squared
plus one, and its negative counterpart), simultaneous XYZ angular
motion, flags and fractional clock advancement. No original-game
runtime equivalence or new exact credit is claimed.

### Capture full color operands and the pre-duration rotation target

The native primary and secondary color tween arms capture their current
B/G/R bytes, resolve the integer B/G/R target operands in reverse index
order and pack them into three bytes before the duration read. Retain the
full integer values in the source until packing, rather than truncating
each local at declaration. For the rotation tween, form the rounded
three-component target before reading the duration, as the native stack
vector at 456B4Ah precedes that resolver call. The initial rotation and
both independent external control-vector copies remain live after the
duration read.

The selected retained-provider diagnostic relink is **13,104/12,992**
bytes (previous 13,120), all 435 linked roles and 112 switch entries, with
no missing or extra roles. Summed destination-interval deviation decreases
from 508 to 484. The rotation interval improves to 286/282 (previous
294/282); the cubic-position interval is 479/460 (previous 491/460). The primary color interval is still 159/168. The
whole result reflects frame/local allocation effects, not a claim of
matching individual instruction encodings. Single color-arm changes
were unchanged, the two color arms together gave deviation 492, and
rotation-only gave 500. Explicit per-channel reference branches were
also tested; the best such control reached deviation 482 but grew the
extent to 13,120 and overshot the primary color interval to 177/168.
The combined capture form is selected. No new cold receipt or exact
credit is claimed; the complete extent remains unequal.

The affected real VC9 CRT fixture recompiles the changed interpreter
and test driver and relinks maintained providers. It passes 32 new
primary/secondary color reference-mask examples, including signed and
wide integer truncation, ignored mode reference bit and literal
reference-looking words, two random B/G/R order examples, and one
rotation Z/Y/X random-target example. Existing cases also pass.

### Cold verification and independent execution flag controls

The selected 13,104-byte animation interpreter was rebuilt from cold
using only the execute-animation-vm unit and its declared providers.
Receipt provenance verifies and the complete decoded comparison repeats
all 435 field roles, 112 switch entries and interval deviation 484.
The aligned local frame is CCh rather than native D4h, and the whole
extent still fails the strict size guard. The previous diagnostic-only
checkpoint is now supported by a fresh cold producer, not an exact match.

Two previously unlisted independent entries have also been reconstructed
using the checked SceneAnimationVmView flags word at +47Ch:

| Address | Physical operation | Cold candidate/native | Result |
| --- | --- | --- | --- |
| 004061D0 | Clear bit 0 | 8/8 | Exact |
| 004092C0 | Set the three-bit field at bits 5–7 to one | 22/22 | Exact |

The latter keeps the native mask-and-OR expression, preserving every
unrelated bit. The same three-bit field is written by interpreter opcode
66; the independent native entries have no established original caller
and are not inserted into existing inline code. Both have complete
straight-line extents between INT3 bytes. Raw mapped E8/E9 and whole-image
absolute reference scans found no entry/interior candidates. Original
nominal names and attribution remain indeterminate. The real dynamic
VM-input producer yields the native EAX receiver and both complete
primary PDB extents, without any linked fields. The focused real CRT
fixture verifies all eight starting modes with four unrelated-bit
patterns, idempotence and preservation of every other VM byte.

### Unselected comparison, frame and generated-width controls

The selected 13,104-byte cold source remains unchanged. Explicit
float comparison captures, separate or shared UV locals, component
publication of tween results, existing independent tween producer
contexts, and corner/control-vector lifetime changes were evaluated
using retained-provider diagnostic links. None improves the complete
484 interval-deviation baseline with all 435 roles. The generated
width shared-tail control gives 13,092 bytes but loses one float
resolver occurrence, so is not selected. The most recent experimental
linked outputs are not new cold receipts. These trials are not exact
credit and do not change the maintained source.

### Capture the ribbon parent and generated cursor before composition

Both generated ribbon paths (modes 9 and 13) load the parent VM and
the generated-vertex cursor before computing the child and parent
position sums. The native blocks at 4581BBh and 458467h attest these
loads. Keep both pointer captures at the caller and pass the captured
parent to the shared inline coordinate helper. Do not reload the parent
inside the helper. The separate rounded child sum, parent sum and
one-level composition, color selection and closure remain unchanged.

The retained-provider diagnostic gives **13,096/12,992** bytes (prior
13,104), all 435 linked roles and 112 switch entries, no unbound or
extra roles. The final interval decreases from 2,751 to 2,743 bytes
(native 2,719), reducing summed interval deviation from 484 to 476.
The early generated-pointer-only controls are unchanged. Sequential
vertex-cursor controls grow the whole extent, and an independent
geometry-probe context does not restore the quad builder's native
input ABI. Those alternatives are not selected. The full owner remains
nonexact; a fresh cold build is still required.

The real VC9 CRT fixture recompiles the changed VM and test driver
and relinks the maintained providers. Six additional cases cover both
ribbon modes with null, distinct and self parent pointers; separately
rounded coordinates, ignored grandparent, colors, UVs, closure, and
unchanged guard vertices around the generated allocation. The full
fixture passes. No target-game runtime equivalence is claimed.

The subsequent selected cold build of execute-animation-vm completed,
with a verified producer receipt. It reproduces the 13,096-byte primary
PDB extent, all 435 field roles, 112 switch entries and interval deviation
476. The aligned local frame is still CCh (native D4h), and strict
complete-extent comparison rejects the unequal size. No exact credit.

### Restore the ordered Y UV wrap predicate

The native frame update at 457D9Dh rounds the updated V coordinate to
a single-precision word, publishes it, and compares it with one. Its
`TEST AH,1; JNE` takes the lower-bound path for less-than or unordered
results, rather than subtracting one for an unordered result. The lower
comparison also excludes unordered results. Express the upper test as
ordered greater-or-equal, followed by ordered less-than zero, instead of
negating the less-than-one case. The one-step wrap, rounding point and
subsequent tween/update ordering remain unchanged.

The selected retained-provider diagnostic restores the native status
mask, branch sense and add/subtract path ordering throughout the 68-byte
Y wrap region, with only register, stack-home and address placement
differences in that region. Complete extent remains 13,096/12,992, all
435 linked roles, 112 switch entries and interval deviation 476.
This is a localized source and instruction-flow correction, not new
exact credit or a fresh cold receipt. Six early position-operand capture
variants and five integer/fmod result controls were also evaluated;
none improved both the complete and local layout and field roster.
They are not retained.

The affected real VC9 CRT fixture passes ten new frame UV examples:
zero, exact +/-1, single wraps beyond +/-2, positive/negative motion,
rounding to exactly one, and two signed quiet-NaN payloads. Both axes
and the frame tick are checked. The NaN examples establish source
behavior, not a standalone proof of the internal branch; that distinction
is independently attested by the decoded x87 instructions.

The selected execute-animation-vm cold build subsequently reproduced the
13,096-byte extent, all 435 roles, 112 table entries and deviation 476.
The producer receipt verifies, and the complete cold disassembly retains
the native ordered Y wrap status tests and branch ordering. Strict
comparison rejects the unequal whole-function size; no exact credit.


### Related-child creation caller ABI and retained cold owner

The five related-child opcodes now call the maintained
`CreateRelatedSceneAnimationVmInternal` body directly. The public
`CreateRelatedSceneAnimationVmId` is retained as a small wrapper for the
separate factory/test entry. This is a source-ownership split only: child
allocation, parent-layer capture, zero offset, script binding, parent link,
publication flags, draw-node insertion and lock-depth order remain unchanged.
The parent's layer is read before `flags2` bit 0 is set, matching the native
load/store order at `0046175C` and `0046176F`.

The cold interpreter owner remains **13,096/12,992** bytes with all 435
linked field roles, 112 switch entries and interval deviation 476; its
aligned frame remains `0xCC` against native `0xD4`. In the actual interpreter
graph, the related helper contributes 280 bytes against the native 282. The
separate factory context contributes 284/282. Neither helper comparison is
exact. Native call sites supply file in EDI and flags in EAX. The selected
LTCG interpreter graph passes file in EAX and stacks flags with the hidden
result, script and parent; it emits `RET 16` rather than native `RET 12`.
The source remains natural C++; no hand-written assembly or padding is used.

### Publish opcode 67 through the native generated-mode field

At `00456DFB`–`00456E23`, the interpreter takes the raw operand, updates
bits 23–27 of VM+47Ch with a memory XOR, and reloads the full flags word
before testing for mode 10. Model this as a checked five-bit projection of
the existing flags word. Other consumers still have the raw word; no VM
fields move. The reload matters for code shape: the prior helper kept the
whole new flags word in a register and tested that instead.

The selected cold interpreter is **13,092/12,992** bytes and retains all
435 roles (113 local fields and 322 external fields) and 112 switch slots.
The opcode interval shrinks from 76 to 72 bytes (native 70) and now has the
native 11-instruction write/reload/test prefix, with VM and instruction
registers still different. The real generated creator and both paths to
instruction advance remain. The frame stays CCh/D4h; summed interval
length deviation remains 476. The raw same-offset difference count after
field binding rises from 11,985 to 12,018, including the downstream layout
shift. Strict extent comparison rejects the whole owner; no exact credit.

The VC9 real-CRT fixture recompiles the changed VM, related owner and test
with retained support. All 64 mode cases pass, covering every five-bit mode
with literal and reference-marked words, preservation of unrelated flags,
65 RNG draws only on mode 10, and the dispatch continuation. This does not establish original-game runtime
behavior. The separate operand-load and exit-layout controls did not improve
the whole layout. In particular, rounding the position operands through the
child-offset helper restores D4h but grows the VM to 13,232 bytes and worsens
interval deviation to 620; a native frame extent is not enough to select it. Selected cold regressions for
`read-animation-float-argument-vm-context` (568/568) and
`create-inherited-scene-animation-vm-id` (216/216) both remain exact.

### Publish opcode 72 through the event-active bit

At `004564B7`–`004564D5`, opcode 72 takes bit zero of the raw operand,
updates VM+47Ch with a memory XOR and advances the instruction. The
one-bit projection in the existing flags word recovers the eight-instruction
shape and the 35-byte interval (was 39). Register assignments still differ.
The cold owner is **13,088/12,992** bytes, retains all 435 linked roles and
112 switch slots, and lowers interval deviation from 476 to 472. The
CCh/D4h frames are still different and the strict extent rejects. The real
VC9/CRT fixture covers both incoming bit values, raw operands with high bits,
and reference-marked words that must not be resolved. The two actual event
providers still cold-compare exact at 102 and 129 bytes. The full scoped
cold replay of 14 accepted graphs using the interpreter body passed.

Bitfield controls for opcode 65's two packed values and opcode 66's mode
left the overall extent and interval deviation unchanged. Applying a
bitfield to opcode 89 alongside 72 folds its continuation and raises
interval deviation to 492 despite the further size reduction. Qualifying
both packed stores in opcode 65 widened the frame and increased extent.
Only the independent opcode-72 projection was selected at that checkpoint.

### Update blend and additive-offset bits in place

Opcodes 66 and 74 take their respective lanes directly from the raw
operand, even with a reference mask: the blend selector in bits 5–7 and
the additive-offset flag at bit 14. Store each through its projected field.
This restores the native load/shift/masked XOR followed by a memory XOR.
The prior generic mask helper kept two data registers and ended with a
full-word store.

The cold primary reproduces the retained-object result: **13,032/12,992**,
all 435 roles and 112 switch entries. Strict extent comparison still rejects. Each affected interval moves from 45 to **41/40**; no
other interval changes. The remaining one byte per arm is register
encoding. The full interval deviation falls from 424 to 416, and the
frame remains CCh/D4h. One field alone did not reduce the whole-owner
extent; using volatile whole-word updates widened the frame. All 14
retained-current affected exact units pass their complete warm checks.
The other three affected units, the two event paths and inherited creator,
passed cold replay with zero differences.

The VC9/CRT interpreter fixture tests 160 incoming-lane/operand/mask
combinations and preservation of the other flags. It also checks all 32
opcode-40 combinations of RNG owner, reference mask and range: zero must
not tick either RNG, while a nonzero range uses unsigned remainder and
updates only the selected RNG and destination. The shared-zero control
merged the two native RNG call sites, so the existing opcode-40 source
is retained.

Other controls kept separate: the generated-width join also folds a
float reader; using a rounded remainder reader restores the D4h frame
but increases interval deviation to 448. Whole-color capture can
produce the native total extent while worsening frame and interval
layout, and the typed quad selector still stacks the VM in this graph.
None of these controls improves the complete match.

Follow-up retained-object controls on this cold graph: opcode 73's field
alone takes the VM to **13,028/12,992** and deviation 414. Pairing it
with opcode 89's point-filter field restores 89's **37-byte** interval
instead of 41, but moves four bytes into the final interval and leaves
whole-owner deviation unchanged from the 73-only control. Converting 89
alone folds its advance, and converting the three high flags moves 18
bytes into opcode 99. These are not selected source or exact credit.

### Rejoin the width store without merging its two readers

Opcodes 104 and 105 now enter one width store before resolving and writing
the count. The first path widens the raw literal before selection; the
second selects from the captured float lane and narrows at the shared
store. This retains both native float-resolver sites. Using the same
capture in both paths, or reversing the two captures, can merge one site.
An extra volatile capture in 104 widens the frame instead.

The selected cold interpreter reproduces the retained **13,040/12,992**
extent, all 435 roles and 112 switch entries. Opcode 104 shrinks from 63 to
the native **52** bytes; 105 grows from 94 to 99, and the final interval
absorbs five bytes. Complete interval deviation falls from 416 to 406
and field-bound unequal positions from 11,955 to 11,811, despite the
larger extent. The CCh frame is unchanged; strict extent still rejects.

The same source keeps one explicit rewind continuation for a waiting VM
and a failed event lookup, without setting the wait bit on the failed
lookup. In the successful event path, calculate the continuation, set the
active bit, then publish the cursor, as in the native order. Capturing a
widened event ID or collapsing the marker tests did not improve the full
layout. Adding the separate opcode-73 bitfield to this combined source
raises the deviation to 408 and is not selected.

The VC9/CRT fixture passes all width/count mask combinations for both
opcodes, including negative-zero literals and narrowing a referenced
`16777217` to binary32. Consecutive 104/105 and 105/104 scripts verify
that the later width lookup sees the count published by the earlier
instruction. Three event cases distinguish signed IDs from other
markers with the same low word. All 17 affected exact owners pass complete
retained-object replays; the two real event paths and the inherited creator
also pass scoped cold replays with zero differences.

### Compare the literal-load and frame scratch controls

Reusing `Real` in both float comparison lanes hoists the literal load ahead
of the reference branch, as in the native owner. It introduces an extra
round trip through the stack on the reference path, however, and raises
size to 13,080 bytes and interval deviation to 446. Forcing the lane stores
with a volatile right operand widens the frame further. Neither fixes the
reference-path argument staging.

Keeping separate blue literal and reference paths in opcode 57 reaches its
native 168-byte interval and the B/G/R initial load order, but moves other
operands farther from native. Combined bitfield controls for 73/89 reduce
interval deviation to 390 with that blue branch, but increase the whole
role-bound difference count to 11,826. A shared corner array for opcode 98
and the frame UV update widens the local frame to E4h and does not restore
the private quad selector arguments. These retained links do not replace the
maintained recipes.

### Compare the two rounded lanes without an x87 exchange

Keep the operand reads and binary32 captures left to right, then express
31/33/35/37/39 as the equivalent predicate on the right lane against the
left. The ordered predicates still reject unordered operands, and 31
still treats NaN as unequal. VC9 now stores the second captured result
and reloads the two rounded values without the extra `FXCH` in those
five arms. Both real resolver call sites remain in each arm. Opcode 29
keeps its previous predicate spelling: reversing it as well keeps the
same total size but raises the role-bound difference count to 11,760.
Adding the point-filter bitfield control gets closer in size at 13,008
bytes, but raises interval deviation to 422.

The cold VM reproduces the retained **13,028/12,992**-byte owner with all
435 roles and 112 switch slots. Each changed float arm shrinks by two
bytes, but remains ten bytes larger than native. The adjacent 28/29
intervals redistribute six bytes between them, and total interval
deviation stays 406. Role-bound differing positions fall from 11,811 to
11,373. The local frame remains CCh versus D4h, and the strict extent
check still rejects. The actual 568-byte float reader and 132-byte alpha
tween setup still agree across their complete contributions.

The VC9/CRT fixture passes NaN in either lane, the three reference masks
that expose integer-to-binary32 rounding, and 48 RNG comparison cases
covering all four masks and both streams. Distinct draws in the two-reference
cases verify that the predicate rewrite did not reverse operand resolution.
All 17 affected exact owners also pass retained-object comparison, and
`read-animation-float-argument-vm-context` passes its scoped cold replay.
