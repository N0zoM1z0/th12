# Actor instruction dispatcher and argument services

The actual virtual adapter 4154C0 is supplied by the
[global/adapter package](ACTOR_GLOBALS.md). Its destination, the state instruction
owner at **4154D0/17,740**, remains declaration-only. The following dependency
packages prepare that complete owner. No code prefix, guessed opcode, substitute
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
| 41A900 | 16 | Read indexed integer argument | 16 bytes, three register-allocation differences |
| 41A910 | 61 | Integer destination at argument zero | 61 bytes, two exchanged ADD operands |
| 41A950 | 14 | Read indexed float argument | 14 bytes, two temporary-register differences |
| 41A960 | 14 | Indexed float destination | 14 bytes, two temporary-register differences |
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

All six retained primary PE/MAP/PDB contributions have complete decoding and
current cold producer receipts. Each has its sole canonical generic-service
field, except integer destination, whose virtual call has no link-resolved field.
The two accepted units replay every byte and their sole REL32 with zero
differences after boundary/origin review. The other four explicitly retain
their full 3/2/2/2-byte mismatches. Equal sizes grant no exact credit and fixed
call/branch destinations remain enforced.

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
scripts/repo-python scripts/build-match-unit.py --unit secondary-actor-argument-read-int --unit secondary-actor-argument-int-destination --unit secondary-actor-argument-read-float --unit secondary-actor-argument-float-destination --unit secondary-actor-argument-resolve-int --unit secondary-actor-argument-resolve-float
scripts/repo-python scripts/compare-linked-function.py --unit secondary-actor-argument-resolve-int
scripts/repo-python scripts/compare-linked-function.py --unit secondary-actor-argument-resolve-float
```

## Six actual instruction setup leaves

`SecondaryActorInstructionSetup.cpp` supplies these complete owners:

| Native entry | Bytes | Service | Cold complete result |
| --- | ---: | --- | --- |
| 41C300 | 19 | Copy external XY into pair control 1 | Exact, both DIR32 fields |
| 41C320 | 19 | Copy external XY into pair control 2 | Exact, both DIR32 fields |
| 41C350 | 52 | Reset pair tween timer | Exact, sole time-scale DIR32 |
| 41C550 | 19 | Assign session value and conditionally clear progress | 21 bytes, previous-value register frontier |
| 41C580 | 30 | Set pair from polar coordinates | Exact, no linked fields |
| 41C5E0 | 23 | Normalize and store motion tilt | Exact, sole real NormalizeAngle REL32 |

Both controls copy the first eight bytes of the canonical external vector at
4CE8DC into tween+10/+18. The intrinsic raw copy preserves nonfinite payloads
and signed zero without x87 conversion. Pair tween time is at +20; the existing
`SecondaryConstructionTimer::ResetFrame(-1)` supplies exactly the observed lazy
initialization, scale binding, flag preservation and final previous=-1 reset.
Do not apply the vector tween's +30 timer projection to these pair records.

The sole settings caller loads the canonical `g_SessionSettings` at 4B0C40.
The helper always writes +78, clearing +80 only when the value changes; +7C is
untouched. More specific gameplay names remain unproven. A bool comparison
temporary produced 24 bytes with SETNE/TEST. Retaining the previous integer
instead gives a natural 21-byte owner: a load then comparison against the saved
value, versus native CMP/store/JE. Full comparison has twelve differing/missing
byte positions, including both extra bytes; strict ownership rejects it. Equal
behavior is not exact codegen, and this owner receives no exact credit.

The polar member owns its separate physical pair type and uses the same genuine
paired FSINCOS primitive as the maintained ribbon owner. It retains one argument
reduction and both extended products before float stores. The tilt caller selects
state.local (+68) or state.offset (+9C), then passes that actual motion record
and angle on the stack. The helper normalizes first and stores tilt at +28;
it neither recomposes motion nor changes its flags.

All six candidates have current cold receipts, complete primary PE/MAP/PDB
ownership and exhaustive decoding. The five accepted extents replay with zero
differences, including the real callee's required stack ABI. Full raw text review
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
destination before LeaveCriticalSection. The candidate also writes that output
before unlocking, but passes it directly to the publisher and removes the local
ID/copy. The relative timing of the flag test and result store consequently
differs. Preserve that native observation when recovering genuine caller context.

The cold primary candidate is **174/native181 bytes**, with complete PDB/MAP
ownership and exhaustive decoding. All eleven fields have unique canonical
bindings and native external multiplicities: six runtime references, two Win32
IAT fields and three actual game services. Full replay has 160 differing/missing
positions, including all seven absent native bytes. Native file EDI/layer EAX
and two stack words differ from candidate file ECX/layer EAX at entry, although
both end RET8. Script binding and publication also have different private
register assignments in this bounded actual-provider context. Strict comparison
rejects ownership size; this is a complete source frontier, not an exact unit.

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

## Remaining dependency order

Continue through actual service groups before supplying the complete dispatcher:

1. Master actor-ID queries and all seven host/object helpers now have complete
   source. Preserve distortion, threshold, settings and factory codegen frontiers
   for genuine dispatcher context; do not count them as exact dependencies.
2. Close the selected animation/projection services, then actual drop/session/
   projectile services exposed by this same register. In particular **412100/52
   is a drop convenience wrapper**, calling the actual item factory and drop
   distributor; it is not the existing counter reset at 4120A0. The real 40B5E0
   consumer and its 40A250 factory now belong to this dependency chain.
3. Reconstruct all main/difficulty opcode groups in the complete 4154D0 owner,
   retain its allocation/EH/cookie protocols, then compare the complete extent
   and execute the real constructor/script/controller cycle when its dependencies
   are supplied. Revisit bridge private-register frontiers in that genuine caller.

This refines the active R04 C/R06 dependency package without opening unrelated
adjacent functions. Source gates, exact acceptance, complete native product and
original-game runtime remain separate. Completed selected bridge comparison/test
families are removed. Historical private dispatcher hypotheses were also removed
for transfer after preserving native contracts here and the live-source-joined
[direct-callee register](ACTOR_INSTRUCTION_CALLEES.md). Recreate selected read-only
analysis when needed; old JSON source-presence snapshots are not current evidence.
