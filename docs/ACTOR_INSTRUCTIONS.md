# Actor instruction dispatcher and argument services

The actual virtual adapter 4154C0 is supplied by the
[global/adapter package](ACTOR_GLOBALS.md). Its destination, the state instruction
owner at **4154D0/17,740**, now has a [complete first source and cold comparison](ACTOR_DISPATCHER.md).
The latest selected source candidate retains a17,192/native17,740 frontier and an open concrete callback/runtime
gate. The following dependency packages prepare that complete owner. No code prefix, guessed opcode, substitute
dispatcher or fixture virtual implementation closes it.

## Complete native dispatch register

The main dispatch sign-extends the instruction's 16-bit opcode, subtracts 256
and accepts the unsigned range 0..355: actual opcodes **256..611**. The 356-byte
map at 419890 selects one of 143 destinations from the 572-byte table at 419654.
Compact index 142 is the common default. A private decompiler switch on those
compact indices is not a switch on actual ECL opcode values.

Two other indexed jumps use five-entry difficulty tables at 4199F4 and 419A08,
both guarded by unsigned difficulty <=4. The complete owned data comprise 572
main table bytes, 356 map bytes and these two 20-byte tables: 968 bytes total.
Their destinations are actual instruction starts within the owner.

Independent recursive CFG traversal from the real entry and all three tables
covers 4,263 instructions and 16,758 code bytes without unresolved branches or
overlapping decoded instructions. The contiguous entry-through-RET span is
**16,769 bytes**, including eleven unreachable alignment bytes at 41795D (3)
and 4188A8 (8, including its unreachable short jump). Three final alignment bytes
precede the tables, completing the existing reviewed 14-byte alignment total.
Taking a 16,758-byte prefix would truncate the real cookie check and epilogue.
Keep the complete **17,740-byte owner** for every native comparison.

The full code register identifies **74 distinct direct call targets at 486
sites**, including the compiler cookie check. Main instruction/table boundaries
remain the existing reviewed ones, and original authorship stays indeterminate.
The [maintained direct-target register](ACTOR_INSTRUCTION_CALLEES.md) joins these
entries to the current source ledger; it supersedes the stale private JSON.
The private decompiler hypothesis has unnormalized-switch and ABI warnings;
native bounded maps, field accesses and calls govern source reconstruction.

## Six actual argument bridges

`SecondaryActorArguments.cpp` now supplies six natural state members over the
existing owner at state+174C and its current VM. These account for 205 direct
call sites in the instruction owner. Their lower generic argument/reference/
destination services already have maintained source and are reused.

| Native entry | Bytes | Actual service | Cold complete result |
| --- | ---: | --- | --- |
| 41A900 | 16 | Read indexed integer argument | Exact |
| 41A910 | 61 | Integer destination at argument zero | 61 bytes, two exchanged ADD operands |
| 41A950 | 14 | Read indexed float argument | Exact |
| 41A960 | 14 | Indexed float destination | Exact |
| 41A970 | 49 | Resolve supplied integer literal/reference | Exact |
| 41A9B0 | 57 | Resolve supplied float literal/reference | Exact |

The indexed readers delegate to the real generic VM services. Integer destination
returns null when reference bit zero is clear, forms a frame-relative address
for a nonnegative reference, and otherwise dispatches actual global pointer slot
+8. Its stack subobject and wrapping 32-bit offset are explicit. No range or
null-owner guard is added. The float destination delegates to the real indexed
generic service rather than treating floats as raw integers.

The supplied-value resolvers use the instruction's 16-bit reference mask and
the original hardware-masked i386 shift count. Clear bits retain the supplied
literal. Set bits call the real integer/float reference owner. Integer resolution
naturally retains ECX state, EAX value, one stack index and RET4, including its
stack-slot rewrite before tail-jumping to 468F70. Float resolution naturally
retains EAX state, stack index/value and RET8, with the final float store/reload
after either branch before returning ST0. Its actual callee is 468FE0.

The float conditional result matters. Initializing a separate result from value
before the mask check produced an extra entry store and a 70-byte owner. Assigning
the parameter in the conditional branch produced 57 bytes but skipped the common
float store on the clear-mask path. A natural conditional result reproduces the
full 57-byte native owner without padding, volatile temporaries, register
annotations or manufactured returns.

Separate reads of the live owner and current VM recover the EAX state and
ECX index in all three indexed bridges. Capture the owner pointer before
reading its named current member, as in the matching TH11 bridge shape.
Folding these into a single volatile member expression can leave an extra
address adjustment. No explicit register declaration is needed.

One cold producer supplies all six complete primary PE/MAP/PDB owners.
The five accepted units replay every byte and their single real generic
service REL32 with zero differences after boundary/origin review. Integer
destination has no linked field for its virtual call. Its two differences
remain: a chained pointer expression and the reversed integer sum both
produce the same exchanged ADDs. Equal sizes grant no exact credit.

Whole-file raw pointer review finds no exterior interior reference for the six
owners. Full raw text scanning finds two possible opcode starts at 41A8E1 and
41A8F2, inside the actual CMP at 41A8E0 and MOV at 41A8F1 in the already supplied
threshold selector. Neither is a decoded control instruction. The two exact
resolver scopes have no raw exterior interior candidate. Existing reviewed
boundaries and indeterminate origins are unchanged.

## Bounded real-CRT checks

```bash
scripts/repo-python scripts/test-actor-arguments.py
```

The fixture links the actual six bridges, generic value services and VC9 real
CRT. Prepared physical actor/current-VM/instruction/stack storage exercises
immediate values, relative cells, actual destination write/readback, typed integer/
float pops, signed truncation, zero-mask behavior, signed zero, index-32 hardware
masking, and reloading a changed current VM. No actor constructor, virtual
substitute, address anchor or owned dispatcher replacement is linked or invoked.

Empty typed-pop behavior is deliberately distinct. Indexed integer argument reads
retain the argument-index seed on failure, while supplied integer reference
resolution retains -1. Indexed float reads retain the index's **raw bit pattern**
(index three yields float bits 00000003h); supplied float reference resolution
retains -1.0f. The wrapper must not normalize these to a shared zero/default.
All bounded examples pass. Global virtual branches require the genuine concrete
owner and remain part of the later dispatcher/runtime gate; these examples do
not substitute base defaults to execute them.

```bash
scripts/repo-python scripts/replay-exact-units.py \
  --unit secondary-actor-argument-read-int --unit secondary-actor-argument-read-float \
  --unit secondary-actor-argument-float-destination \
  --unit secondary-actor-argument-resolve-int --unit secondary-actor-argument-resolve-float
```

## Six actual instruction setup leaves

`SecondaryActorInstructionSetup.cpp` supplies these complete owners:

| Native entry | Bytes | Service | Cold complete result |
| --- | ---: | --- | --- |
| 41C300 | 19 | Copy external XY into pair control 1 | Exact, both DIR32 fields |
| 41C320 | 19 | Copy external XY into pair control 2 | Exact, both DIR32 fields |
| 41C350 | 52 | Reset pair tween timer | Exact, sole time-scale DIR32 |
| 41C550 | 19 | Assign session value and conditionally clear progress | Exact, zero linked fields |
| 41C580 | 30 | Set pair from polar coordinates | Exact, no linked fields |
| 41C5E0 | 23 | Normalize and store motion tilt | Exact, sole real NormalizeAngle REL32 |

Both controls copy the first eight bytes of the canonical external pair at
4CE8DC into tween+10/+18. The intrinsic raw copy preserves nonfinite payloads
and signed zero without x87 conversion. Pair tween time is at +20; the existing
`SecondaryConstructionTimer::ResetFrame(-1)` supplies exactly the observed lazy
initialization, scale binding, flag preservation and final previous=-1 reset.
Do not apply the vector tween's +30 timer projection to these pair records.

The sole settings caller loads the canonical `g_SessionSettings` at 4B0C40.
The helper always writes +78, clearing +80 only when the value changes; +7C is
untouched. More specific gameplay names remain unproven. The selected VC9/LTCG owner now retains the native register frontier in its
actual caller context: the caller loads `g_SessionSettings` into EAX and the
resolved setting into ECX. The leaf compares and stores +78, then clears +80 only
when the old value differs. A fresh cold 19-byte primary PE/MAP/PDB build replays
with zero linked fields and zero differing bytes. This establishes exact codegen
for the leaf only; its origin remains indeterminate and product/runtime closure
remain separate.

The polar member owns its separate physical pair type and uses the same genuine
paired FSINCOS primitive as the maintained ribbon owner. It retains one argument
reduction and both extended products before float stores. The tilt caller selects
state.local (+68) or state.offset (+9C), then passes that actual motion record
and angle on the stack. The helper normalizes first and stores tilt at +28;
it neither recomposes motion nor changes its flags.

All six candidates had verified cold receipts, complete primary PE/MAP/PDB
ownership and exhaustive decoding at the recorded checkpoint. Those output
families are disposable and are no longer retained. The five accepted extents
replay with zero differences, including the real callee's required stack ABI. Full raw text review
over 617,173 bytes and unaligned whole-file pointer scanning find no exterior
interior candidate for these owners or the now-supplied41C6A0 factory. Existing
reviewed boundaries and indeterminate origins are preserved. No new whole-state
runtime or product claim follows from these complete byte comparisons.

```bash
scripts/repo-python scripts/build-match-unit.py --unit reset-actor-pair-control-1 --unit reset-actor-pair-control-2 --unit reset-actor-pair-tween-time --unit set-actor-instruction-setting --unit actor-instruction-polar --unit set-secondary-motion-tilt
scripts/repo-python scripts/compare-linked-function.py --unit reset-actor-pair-control-1
scripts/repo-python scripts/compare-linked-function.py --unit reset-actor-pair-control-2
scripts/repo-python scripts/compare-linked-function.py --unit reset-actor-pair-tween-time
scripts/repo-python scripts/compare-linked-function.py --unit actor-instruction-polar
scripts/repo-python scripts/compare-linked-function.py --unit set-secondary-motion-tilt
```

## Actor animation factory

`SecondaryActorAnimation.cpp` supplies the complete 41C6A0/181 service through
the actual allocation, script binding and primary-front publication providers.
Its logical inputs are file, script and layer, returning the existing by-value
ID wrapper. There are no position or routing-flag inputs. A negative layer
retains the allocator's existing layer, and the three-component offset is
explicitly zeroed before binding. File+130 increments before allocation.

The runtime guard uses critical section nine and its byte depth, reloading the
runtime flag after binding/publication before deciding whether to unlock.
The native result is copied from the publisher's local ID into the hidden caller
destination before LeaveCriticalSection. Constructing the returned ID from the
published object's value (rather than copy-initializing the named return
object directly from the publisher) preserves this temporary and the
pre-unlock copy in the selected VC9 candidate. Initializing an ID to zero
and then assigning the publisher's result was also tried; that emitted an
extra zero store into the hidden result and was rejected.

The former cold candidate was174/native181 bytes. The new selected
compile/link produces a complete181-byte primary PDB contribution and retains
the two-stage publication/copy with the flag test before the copy. It still
passes file in ECX/layer in EAX, instead of native EDI/EAX, and reserves
0Ch rather than native10h stack bytes; binding and publication private
registers also differ. The cold producer timed out during its final link;
all five freshly compiled objects were then linked successfully with a
validated probe entry. This resumed link has no complete cold receipt and
is diagnostic only. The remaining ABI, instruction ordering and linkage
differences preclude exact acceptance.

Reintegrating the freshly built factory into the actual dispatcher link
preserves the dispatcher16,828-byte contribution, 2E8h frame, ECX receiver
and 143-way main partition. In that larger LTCG context the factory itself
owns186/native181 bytes (previously179); standalone181-byte extent agreement
does not establish context-independent code generation.

In the current cold dispatcher graph, the actual creator is **182/181**
with all eleven roles bound. Like the native body, it already takes the
file in EDI. It still stacks the layer and returns with `RET 0Ch`, rather
than taking layer in EAX and returning with `RET 8`. It reserves 0Ch,
and the primary-front publisher still takes a stacked VM rather than EBX.
A member declaration preserves the same 182-byte body and dispatcher
layout, including with an independent dynamic factory caller. Adding the
actual reference-emitter refresh caller likewise preserves both extents
and the dispatcher call/field roster. Capturing the release test before
constructing the result grows the creator to 185 bytes. None of those
alternatives is selected or exact.

The existing animation VM execution real-CRT fixture passes after rebuilding the changed
factory and one missing scene factory object and reusing80 objects whose
source/local-header modification times were checked. No full cold fixture
rebuild or original-game runtime comparison is claimed.


The existing real-CRT ANM execution fixture now includes this actual factory.
It exercises valid scripts through the real interpreter and lower providers,
both guard branches, retained/explicit layers, zero offset, primary-front node
repair, untouched secondary list, unsigned ID/counter wrap, and missing/busy
scripts which still allocate/count/publish a cleared VM. The fixture does not
replace owned interpretation or factory functions; unexercised SDK math remains
an aborting fixture. Hidden-result timing is checked in complete native/candidate
code, not inferred from a local caller result. Whole actor execution remains open.

```bash
scripts/repo-python scripts/build-match-unit.py --unit create-actor-animation-vm-id
scripts/repo-python scripts/compare-linked-function.py --unit create-actor-animation-vm-id
scripts/repo-python scripts/test-animation-vm-execution.py
```

The strict comparison intentionally rejects this retained frontier. Completed
selected factory producer/test families are removed with their receipts.

## Master actor-ID queries

`SecondaryActorLookup.cpp` supplies 412500/42 (`SecondaryActorIdExists`) and
412530/39 (`FindSecondaryActorById`). Both receive the unsigned ID in ECX,
reject zero before accessing the master, and walk master+68 using node+4.
They compare the actual actor+27B4 ID assigned by the existing actor factory.
No null-master guard, indexing array or cached pointer validation is added.
Existence returns integer zero/one; pointer lookup returns the first matching
actor or null. Duplicate IDs therefore retain front-list precedence.

Actual dispatcher opcodes **455** and **456** call these owners. Opcode 455
reads integer argument 1 and writes existence through integer destination 0.
Opcode 456 reads integer argument 2 and writes the found actor's +1074/+1078 XY
through float destinations 0/1, without a missing-ID check. The other raw direct
callers are 43A870 (validate its saved actor ID before keeping its cached pointer)
and 44A743 (lookup followed by unchecked position reads). Analyzer caller counts
omit the first of these; the native call instructions are authoritative.

Both cold normal-COFF complete single-function COMDATs replay exactly: 42/42
and 39/39 bytes, including each sole master DIR32 at offset 5 to 4B43DC. Both
boundaries/RET exits, neighboring INT3 gaps, actual callers and origin were
reviewed. Whole-file unaligned pointer and raw text E8/E9 scans find no exterior
interior entry candidates; Ghidra read-only review also finds none. Original
authorship remains indeterminate.

Returning the pointer immediately from the comparison produced 36 bytes with
EAX actor/EDX node; a bounded /GL context also retained 36 bytes and reassigned
its input register. Breaking from the search and then returning the found
node's actor naturally preserves EAX node/EDX actor and the complete 39-byte
native sequence. No register annotations or inert code are needed.

```bash
scripts/repo-python scripts/build-match-unit.py --unit secondary-actor-id-exists --unit find-secondary-actor-by-id
scripts/repo-python scripts/compare-coff-function.py --unit secondary-actor-id-exists
scripts/repo-python scripts/compare-coff-function.py --unit find-secondary-actor-by-id
```

## Instruction host and selected-object helpers

The next seven complete owners are supplied by `SecondaryInstructionHosts.cpp`
and `SecondaryInstructionRecords.cpp`. Native dispatcher inputs establish three
independent receivers: session host 43E4, distortion gate 43CC, and session
list owner 44F4. None is the master actor list. The existing lifetime projections
and actual animation release service are reused; no replacement provider or
virtual default closes these dependencies.

| Entry | Service | Cold complete comparison |
| --- | --- | --- |
| 4126F0/26 | Host indexed float/integer pair assignment | Normal-COFF exact; sole host DIR32 |
| 412720/18 | Retained animations+8C read | Normal-COFF exact; sole host DIR32 |
| 4127B0/29 | Distortion flag/release/ID-clear | 29 bytes; seven scheduling differences; both fields bound |
| 4128E0/28 | Local 208h record constructor | Linked exact; actual memset REL32 and 8.0f DIR32 |
| 412900/27 | Session object vector+460 assignment | Linked exact; zero fields |
| 412960/34 | Session object ID lookup | Normal-COFF exact; sole 44F4 DIR32 |
| 41A680/32 | Actor threshold frame-limit/script setup | Fully owned 26/native32; private limit ABI frontier |

4126F0 takes index ECX, integer EDX and float stack+4, ending RET4. It writes
host+6CF8+index*8 and+6CFC+index*8 without bounds checks. The four reset call
sites pass indices 0..3, float zero and integer zero; the existing host lifetime
has precisely 32 opaque bytes before flags+6D18. Keeping a local reference to
one pair encouraged LEA/common-address allocation and 24 bytes. Direct indexed
member stores naturally recover the exact 26-byte owner. 412720 dereferences
host+6D30 then+8C; its caller checks the animation pointer before calling.

4127B0 has no logical parameter. It sets the full distortion+7C word's bit10h,
passes animation ID+20 to the real 461A70 release service, then clears+20. It
retains the same gate pointer across the call. Native OR precedes the ID load;
the candidate loads the ID before OR. Both operations precede the release, but
seven complete byte positions differ. The inferred decompiler parameter was
spurious. No exact credit is assigned for equal size or source-level behavior.

The actor release now uses the shared `SessionDistortionFields` owner,
including its named `positionId` rather than a second opaque gate projection.
The native +20 field is the position animation released by `EndSessionDistortion`
and updated by `UpdateSessionDistortion`. The other four ID slots are independent;
the extended real-CRT fixture checks they survive both found and missing
position IDs. Cold normal-COFF replay still reports seven scheduling differences
and both bound relocations. All three exact siblings in the same object replay
with zero differences. Separate `/Os` and `/O1` diagnostics produce 25-byte
release bodies and regress siblings; keep the selected `/O2` profile.

412960 first reads 44F4+18, then rejects zero ID. It follows each object's+8
next link and compares its+80 ID. `SessionInstructionObjectView` extends the
existing actual intrusive-node projection; creator 428450 assigns+80 and joins
this list. The dispatcher checks missing objects and uses their own fields,
including+50 position and the distinct+460 vector. 412900 copies all twelve
vector bytes with integer loads/stores: signed zero and nonfinite payloads
survive. The native private receiver is ECX and vector EAX; natural member
assignment reproduces it in the bounded linked context.

4128E0 is an actual constructor: it clears the complete 208h local record, then
sets float+2C to 8.0f. The real caller passes the stack+84 record in ESI before
populating projectile fields and copying the actor's selected record. The
natural constructor reproduces its implicit EAX self result and full ESI ABI
without an explicit return or register annotation.

The 41A680 caller loads actor from state+174C. Before the call it stores integer
argument 1 in actor+270C+index*16 (`lifeThreshold`) and calls only if nonnegative.
The helper writes integer argument 2 to+2710 (`frameLimit`) and the inline
instruction+20 script pointer to both+2714/+2718 (`lifeScript`/`frameScript`).
No hidden extra parameter, range check or threshold reset is supplied. Native
uses EAX index, EDX actor, EDI limit and ECX script with RET. The bounded natural
stdcall candidate keeps the first, second and fourth private registers but
passes limit on the stack and ends RET4. It owns 26 bytes with exhaustive zero
linked fields; complete comparison has 32 differing/missing positions including
all six absent native bytes. Strict expected-size comparison rejects it. Revisit
this ABI in the genuine complete dispatcher instead of forcing registers.

All seven full native scopes/RET exits, adjacency and original origin were
reviewed. Ghidra read-only review, full raw-text E8/E9 scan and unaligned
whole-file pointer scan find no exterior interior reference candidate. Origin
remains indeterminate. The five exact additions have complete cold owners and
exhaustive field replay; the two frontiers remain outside the exact ledger.

```bash
scripts/repo-python scripts/build-match-unit.py --unit set-actor-instruction-host-pair --unit read-actor-instruction-retention-value --unit release-actor-instruction-distortion --unit find-session-instruction-object
scripts/repo-python scripts/build-match-unit.py --unit construct-actor-instruction-record-208 --unit set-session-instruction-object-vector --unit set-secondary-actor-threshold-scripts
scripts/repo-python scripts/test-actor-instruction-hosts.py
```

Use the matching normal-COFF or linked comparator with each explicit unit. The
distortion and threshold units intentionally reject exactness. The real-CRT
fixture links all nine supplied queries/helpers and the actual animation lookup/
release providers. It covers independent ID namespaces, duplicate precedence,
high-bit and missing IDs, zero-ID master avoidance, retained value read, signed
zero pair stores, payload-preserving vector copies, complete record clearing,
last threshold slot and preserved neighboring fields, actual related-animation
release, and missing animation ID clearing. It supplies physical input storage and executes the maintained constructor and
providers without owned substitutes. These bounded examples pass without
claiming the later constructor/script/controller cycle or game equivalence.

## Presentation and angle dependencies

`SecondaryInstructionPresentation.cpp` now supplies the next five direct owners
through the existing actual camera, angle, RNG and mesh-lifetime providers.

| Entry | Maintained role | Cold complete result |
| --- | --- | --- |
| 402410/62 | `SelectActorInstructionCamera` | Exact linked owner; sole perspective-camera call |
| 402F20/21 | `DeleteActorInstructionMeshScalar` | Exact compiler-emitted scalar deleting destructor; two real callees |
| 4061B0/20 | `ConstructActorInstructionAngle` | Exact linked constructor; real NormalizeAngle |
| 408910/32 | `SetActorInstructionMotionAngle` | Exact linked owner; both NormalizeAngle calls |
| 409310/63 | `ActorInstructionRandomAngle` | Exact linked owner; all six linked fields |

402410 selects runtime+204+index*118h, publishes activeCamera+54C, invokes
**ApplyStagePerspectiveCamera 430A70**, reloads activeCamera and runtime device,
sets its viewport through actual COM slot+BC, then publishes index+550. This is
a separate native owner from the existing 406550 selector, which calls
ApplyCamera 430910. Equal 62-byte native sizes do not make them interchangeable.
The dispatcher passes global runtime in ESI and index zero in EBX before
D3DXVec3Project. The dedicated selected cold build is now exact at all 62 bytes,
including the perspective call field at offset 23. The actual `FlushRenderBatch`
provider alone specializes its receiver when all callers supply the global.
Using `SceneAnimationWorldState.cpp` supplies a real independent renderer and
restores ESI at the flush boundary. The perspective callee then uses EDI, and
the selector uses ESI runtime and EBX index without a source or signature change.
Inspecting the complete body and inbound references confirms the sole decoded
call at `0x00415618`, with no external interior entry. Original names and
production TU remain unknown.

The real-CRT source examples cover indices 0 and 2, transform order, actual
flush, renderer offsets and reloading a viewport changed by the projection
callback. The dispatcher itself still specializes its sole selector call with
hardcoded runtime/index, even with the real perspective chain linked. Its
projection path is not exact; neither is the perspective body in this graph.

402F20 is the **compiler-emitted scalar deleting destructor** of the existing
mesh block. Natural `delete mesh` emits both the ordinary guarded void helper
and a distinct 21-byte `??_GVmBindingBlockView` contribution. The latter exactly
matches the native owner, including the real 402870 destructor and 46CA4F
operator delete fields, and the implicit EAX self result. No handwritten return,
new virtual destructor, fake ABI or manual free sequence is needed. The actual
dispatcher checks nonnull before this native entry and ignores its result.
The guarded void source wrapper is not claimed as that native owner.

4061B0 receives a four-byte angle subobject in ESI and float on the stack. Its
natural constructor calls NormalizeAngle once, stores the result and returns
self implicitly, ending RET4. The dispatcher constructs state+1760/+1764 this
way. 408910 takes the actual 34h motion pointer and float on the stack, normalizes
twice and stores+1C, ending RET8. Its dispatcher consumers choose actual local/
offset motion records; other raw callers 407DA3/43A634 confirm the same service.
The two calls must remain distinct: the normalizer has a bounded correction
budget, so repeated normalization of a very large angle can change it again.

409310 consumes the canonical text RNG 4CE568 through actual RandomNext32,
forms the signed unit with double 2^-31 and 1.0, rounds to float, multiplies by
the **float-rounded pi represented as double**, then rounds/reloads the final
float. It does not itself call NormalizeAngle. The returned 32-bit RNG word uses
the two pre-rotation 16-bit values, while the saved seed is rotated after each
half. Initial fixture expectations incorrectly concatenated the rotated seeds;
independent native-step reconstruction corrected those expected bits and added
a high-bit unsigned-conversion sample. All six fields are exhaustive:
RNG global, actual RNG call, uint-conversion 2^32 float, scale double, one double
and pi double. A context retaining only the fixed global call specialized away
the RNG receiver and yielded 54 bytes. Retaining an independent actual RNG input
keeps its genuine generic receiver ABI and recovers 63 bytes. Compiling the real
AngleMath support as normal COFF preserves its stack ABI and prevents anonymous
TU constants from absorbing the primary pi's public binding; no missing field
is accepted. All four exact owners are complete primary PE/MAP/PDB contributions
with verified producer receipts and zero-difference full replay at that checkpoint.
Cold-build the selected recipe to recreate removed outputs.

Boundary/origin/caller review covers all five complete native scopes. No raw
exterior E8/E9 interior candidate was found. An unaligned whole-file pointer
scan finds 402444 at file+5268A, but those bytes are the ModR/M/SIB/displacement/
immediate of the actual MOV at 453289 (`[esp+40]=8000h`), not a data pointer.
Ghidra finds no exterior interior reference. Native origins remain indeterminate.

```bash
scripts/repo-python scripts/build-match-unit.py --unit select-actor-instruction-camera --unit delete-actor-instruction-mesh --unit construct-actor-instruction-angle --unit set-actor-instruction-motion-angle --unit actor-instruction-random-angle
scripts/repo-python scripts/test-actor-instruction-presentation.py
```

The real-CRT driver uses actual perspective-camera application and render flush,
actual angle/RNG services, actual mesh destructor and CRT allocation/deallocation.
SDK math forwards through the existing Wine d3dx9_40 boundary, without owned
provider replacements. Device COM methods are fixture observations. Checks
cover perspective near/far planes, transform/viewport order, post-provider active
camera reload, null/empty renderer, retained camera offsets, signed zero, repeated
bounded normalization, fixed RNG output bits/state/call counts and mesh release
of the actual animation/related IDs. These are bounded source checks, not original
SDK numerical equivalence or execution of the complete actor cycle.

## UI and retained-animation cleanup prerequisites

The [UI/cleanup package](ACTOR_INSTRUCTION_UI.md) supplies 421740,422C40,43E250
and 414C60 through the actual lower providers. The coordinate cache 422C40/69 is
complete exact; the other full owners retain their explicit codegen frontiers.
The actual general factory takes layer in EAX, position in ECX and script on the
stack: 421740 creates **script 0/layer 23**, correcting the earlier register label.
The retained constructor 41F900 therefore creates scripts 0..3 at layer 23.
The cleanup chain 40D560 ->40C8B0 ->40D230 now has complete source, with 93-byte
predicate exact and 291/native494,95/native96 caller frontiers. The complete
41F900/41FBE0 construction/replacement source is now supplied; see
[retained animation construction](SESSION_RETAINED_ANIMATION.md). Its full
663/native732 and 162/native180 comparisons remain nonexact, and the actual
session-object slot+14 source is also supplied; concrete-family execution remains
open. The master cleanup
prerequisite 414C60 now has source, while its factory-inline codegen remains open.

## Remaining dependency order

The74-target direct-service register now has maintained game-provider source,
and the complete4154D0 switch/default/difficulty source is supplied. Actor-ID
412500/412530 and the required host/presentation/UI/drop/session/text/emission
packages are not missing-body queues. Preserve each owner's actual exact or
frontier classification in the ledgers.

1. Continue the seven nonexact state callbacks through their real callee/vector/
   local-lifetime contracts. All eight have source; Track41BF50/193 is exact.
   See [callback results and rejected experiments](ACTOR_INSTRUCTION_HOOKS.md).
2. Close concrete laser overrides and canonical data needed by live split/
   create/scatter. Source-level fixture vtables or inherited defaults cannot
   establish native family construction.
3. Revisit dispatcher/updater private ABI, allocation/EH/cookie, switch/table
   ownership and complete codegen in genuine callers. The entire dispatcher is
   still nonexact; the complete retained comparison is in [its topic](ACTOR_DISPATCHER.md).
4. Execute the actual constructor/script/controller cycle after its concrete
   dependencies are available. Bounded lower-provider tests do not close that
   cycle, the native product, or original-game runtime parity.

This remains R04 C with concrete R06 dependencies. Use the
[current handoff](RE_HANDOFF.md) rather than task directions in old checkpoint
notes. Historical JSON/decompiler hypotheses and generated comparison families
have been removed; regenerate only a selected read-only analysis or cold unit.

## Joint dispatcher data identity

The full dispatcher references both the vector at4CE8D0 and the separate pair
at4CE8DC. The old isolated setup recipe used the vector symbol for the latter;
that would conflate distinct storage when the contexts join. The pair reset
providers now name `g_ActorInstructionExternalPair`, without changing their
19-byte code or either required absolute destination. Selected cold full
PE/MAP/PDB replay of41C300/41C320 remains zero-difference, both DIR32 fields
in each owner included. The actual-provider source driver seeds the pair7/8
and vector1/2/3 independently and checks both resets. No table/data initializer
ownership or new exact unit follows from this declaration correction.

## Direct animation VM event (0040D6E0)

The reviewed25-byte native owner takes the concrete animation VM in ESI
and a signed16-bit event in DI. It reads VM+494h once, calls that callback
with ECX=VM and EDX=sign-extended event if non-null, then stores the
original low16-bit event to VM+3C4h. The callback sees the prior field
value and can change it; the final native store takes precedence.
There is no VM lookup, child traversal or interpreter step in this
distinct direct owner.

Direct calls at409B75h,449805h and4498D6h were reviewed; the first passes
object+8h as its VM and event1. The bounded probe retains the embedded
VM member relation with an independent event value. It is not a claim
that the surrounding unclassified caller has been reconstructed.
The cold VC9 PE/MAP/PDB owner of animation-vm-direct-event is all25
bytes, has no linked fields, and compares with zero differences.

The bounded real-CRT fixture verifies the null-callback path, signed
event extension including both short endpoints, the callback's view of
the prior event value, the final overwrite after callback mutation,
and preservation of the related child VM. It invokes the maintained
direct event owner without anchor stubs or interpreter substitutions.
Run `scripts/repo-python scripts/test-animation-vm-direct-event.py`.

## Offset animation VM event (00421A10)

The independently reviewed33-byte owner receives a concrete VM in ESI
and a selector in EAX. It adds seven, retains the low16 bits across
the optional callback at VM+494h, sign-extends those bits for the
callback, and stores the same event at VM+3C4h after the callback.
The explicit direct caller42631Ch in the open425C20h owner passes
selector zero and the existing VM. The maintained session host
counter code has a related selector+7 operation, but this does not
establish that all such inlined copies call this native owner.

The C++ source uses unsigned addition before narrowing to short to
retain wrapping at the integer extremes. The bounded independent
input probe retains the complete general owner, not a specialized
constant-zero copy or an inferred caller implementation. The selected
cold VC9 PE/MAP/PDB build owns all33 bytes, has no linked fields and
passes the strict comparator with zero differences. Original nominal
type and whole caller reconstruction remain open.

The existing direct-event real-CRT fixture now also checks the offset
owner with nine explicit selector/event pairs, including positive and
negative signed-short boundaries, 16-bit wrap, INT_MIN and INT_MAX,
and the no-callback case. The callback sees the previous event value;
its mutation is overwritten with the narrowed event, and related
child VMs are untouched. Run
`scripts/repo-python scripts/test-animation-vm-direct-event.py`.
