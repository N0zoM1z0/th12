# EnemyInf actor and state construction

TH11 supplies a useful typed member-construction pattern. TH12's actual offsets,
allocation, initialization operations and constructor ordering were reviewed
independently before adapting it. The new construction views coexist with the
existing narrow scheduler views; they do not merge unreviewed actor behavior.

| TH12 entry | Full native bytes | Operation | Canonical status |
| --- | ---: | --- | --- |
| `004123C0` | 126 | ConstructSecondaryActorState | Exact |
| `00413230` | 819 | ConstructSecondaryActor | Frontier: 825-byte candidate |
| `00412990` | 582 | CreateSecondaryActor | Frontier: dispatcher support 582 bytes, 14 differences |

Both complete existing extents have CFG/reference/neighbor review and no external
interior entry. There is no new inventory gap or match-size waiver. Original
member declarations, authorship and production TU partition remain open.

## Identity, allocation and physical layout

The actor vtable at 0049FC50 has complete-object locator 004AA3E4 and type
descriptor 004B2EF8 naming `.?AVEnemyInf@@`. Its hierarchy names EnemyInf then
SptInf, independently supporting the observed manager base. The actual factory
pushes **27B8h** before operator new at 004129A0 and calls the constructor at
004129B3. The complete factory is now supplied below; this allocation observation
alone did not establish its behavior.

The maintained construction view has the existing 103Ch manager base, one word
at +103C, state at +1040 with observed clear extent **1774h**, and a final word
at +27B4. The actor constructor clears +103C but leaves +27B4 untouched. It does
not clear the entire 27B8h allocation. Source role names still produce different
candidate RTTI text; no exact RTTI/data or whole-product credit follows.

The state view retains four 34h motion records, sixteen VM IDs at +E0, opaque
storage at +120..1DF, sixteen separate values at +1E0, frame timer +26C,
actor node +280, two vector tweens and six
pair tweens, eight 214h records at +48C, counter +1608 and a 58h effect at +1620.
Late timers are +1690/+16A4, flags +16B8, eight slots +16CC and owner +174C.
Static checks bind extents and key offsets. Unknown bytes and tail hooks receive
no invented ownership or behavior.

TH11's state was 163Ch, IDs numbered ten and the effect prefix was 3Ch. Its
layout must not be copied unchanged into TH12. Lifetime review independently
binds the VM ID walk to +E0; the original purpose of the +1E0 values remains open.

## State member construction

The state constructor itself has an empty C++ body. Timer member constructors
clear only flags bit zero at eleven actual locations: +27C, +2CC, +318, +354,
+390, +3CC, +408, +444, +480, +16A0 and +16B4. Other timer values remain as found.
Each of the eight records clears all 214h bytes and stores sentinel -1 at +208.
Other state bytes are untouched at this stage.

Ordinary typed timer/tween/record members generate the full 126-byte owner,
including its record-construction loop and one actual memset field. No loop
counter return, fake private ABI, copied instruction sequence or inert operation
is added to force codegen.

## Complete actor initialization

The manager base supplies its vptr and two embedded stack-counter zeroes. The
derived actor installs its own vptr and constructs the state members, then
**clears all 1774h state bytes**. This erases the record sentinels just installed:
standalone state construction leaves -1, while completed actor construction
leaves those sentinels zero. Reversing these operations would change behavior.

The body resets the embedded main VM: current/root pointers refer to main,
instruction and time become zero, ID becomes -1, owner refers to the actor and
root next/previous become null. It clears only main.flags bit zero; stack data,
difficulty and other preexisting main flag bits are not blanket-cleared.

State setup stores the owner and self-node, zeros tween durations and three
motion records, sets four extent scalars to 24, writes -1 at +168C and index,
clears the effect and sets width/height to 32. The three timer member resets
initialize scale/flag as required and leave previous -1, current/fraction zero.
This is the observed member reset, distinct from global SetStageTimer's frame
assignment semantics. The other tween timers remain zero after the full clear.

Enabled becomes one and the actor borrows master.program. The real subroutine
lookup supplies current.instruction and time is zeroed again. A lookup miss
leaves a null instruction; no new error return or master/program guard is added.
Counter bit one and its first three values are cleared. Each of eight slots
gets life/frame thresholds -1 and a null life-script pointer. Finally, **all
sixteen +1E0 values become FFFFFFFFh**, replacing the earlier clear values.
The distinct VM ID cells at +E0 retain zero from the full clear.
No master-list registration or original virtual override is fabricated here.

## Compiler and ownership evidence

The actual constructor caller supplies the state initializer's native ESI
receiver naturally. Its cold pinned VC9 /GL complete primary-source PE/MAP/PDB
contribution and exhaustive memset field have zero differences over 126 bytes.
The actor source is complete but its primary contribution has 825 bytes against
all 819 required native bytes. Its early cached EBP main-subobject pointer and
store/register schedule differ; the strict full-extent guard rejects it. Native
constructor/profile/subobject lifetime context remains open. No padding or fake
register declarations relax that rejection.

The later [global package](ACTOR_GLOBALS.md) supplies all four real overrides
and the exact instruction adapter. The full [state instruction dispatcher](ACTOR_DISPATCHER.md)
now has source but remains nonexact. Subsequent
[lifetime review](ACTOR_LIFETIME.md) supplies the actual actor destructor,
detach and binding cleanup source, now included in the construction producer.
Its address-anchor image is never executed. Private review, RTTI/allocation records,
field manifests and cold reports formerly under `.analysis/actor-construction/`
were discarded under the artifact policy; source and replay recipes remain.

## Bounded source examples

```bash
scripts/repo-python scripts/test-actor-construction.py
```

The maintained construction, program, lookup and manager-default sources link
with VC9 i386 and the real CRT. Explicit byte-pattern storage verifies the entire
standalone state mutation set, the actor's preserved tail/main bytes, root/self
links, borrowed program and both successful/missing subroutine results. It also
checks record-sentinel erasure, timer reset semantics, slot thresholds, zero VM
IDs and all sixteen separate +1E0 sentinels. Raw fixed-offset checks after real
destruction retain that distinction independently of the source field names.

Test-only virtual service bodies abort if construction calls them. Each fixture
registers its completed node before invoking the real actor/base destructor
chain, and verifies the master becomes empty afterward. Unreviewed game-global
overrides are not supplied. Full gameplay, original/reconstructed game runtime
equivalence and portability remain open.

## Actual creator and state-before-publication protocol

`SecondaryActorFactory.cpp` now supplies all of `00412990`, including its
504 native code bytes, 20-byte five-entry switch table and 58-byte index map.
The existing checked 80-byte creation block and name/block/RET8 declaration
remain unchanged. No code-only prefix or shortened owner is substituted.

The creator captures the canonical master before allocation and invokes the
actual constructor. It copies position into local motion, the +1604 word,
both initial counter values and primary drop type. The low bits of two parameter
words assign state flag bits 18 and 25; unrelated bits survive. Difficulty is
the low byte of the masked shift derived from canonical settings+68. All twelve
raw parameter words copy into the existing 48-byte +23C storage, without numeric
conversion of possible float values. The late timer is initialized if required
and then set to previous 1, current 2, fraction 2. The +234 word becomes zero;
counter values at least 1,000 add state flag 20000000h.

**Actual state update runs before list publication, ID assignment and default
ending settings. Its return value is ignored.** This order allows scripts/hooks
to create and register children first. The outer creator continues to use its
captured master after that call. It reads the current master ID twice, assigns
the actor's +27B4 identity and ending sound `(id&1)+3`, and defaults the ending
script to 84. If state +224 is 1, indices 0/54 select 84, 5/55 select 81,
10/56 select 87 and 15/57 select 90. Other indices retain the default. File index
becomes zero. These writes occur after the first script run, as native does.

The real embedded node is appended to the captured master's list. If an existing
tail has a successor, the creator preserves and relinks that successor before
installing the new tail. It does not blanket-clear the node or replace native
publication with a fixture registration. Count increments, the previous-ID word
captures the current ID, and incremented unsigned ID zero wraps to one.

The selected cold pinned VC9 producer includes actual state, its direct game
providers, actor construction/state construction/destruction, detach, bindings,
and independent incoming creation/construction/update inputs. The earlier
primary PE/MAP/PDB contribution was **610 bytes**, with full decoded ownership: 532 code bytes, 20 table bytes and 58 map bytes. All **14 fields**
are accounted: seven canonical externals with native multiplicities and seven
owned switch/table fields. The full 58-byte byte map agrees with native.

The genuine constructor context removes the normal-COFF candidate's EH frame
(666-byte preliminary owner); no exception-model flag was changed. The linked
diagnostic still promotes the parameter block to EBX/RET4, while native keeps
both inputs on the stack/RET8. It caches the state subobject and spills the
captured master/actor; register and store scheduling also differ. All fixed local
table destinations remain acceptance obligations. Complete diagnostic replay
includes the 28 additional candidate bytes; strict native acceptance rejects
the owner size. No exact credit follows the matching byte-map contents.

```bash
scripts/repo-python scripts/build-match-unit.py --unit create-secondary-actor
scripts/repo-python scripts/compare-linked-function.py --unit create-secondary-actor
```

The diagnostic is never run. Completed creator/state comparison families are
removed after checkpointing. The real controller/state/creator/ending cycle
still needs the game virtual services before runtime execution. Actual slot-zero
adapter 4154C0/11 tail-jumps to state instruction dispatcher **4154D0/17,740**;
the adapter alone cannot close it. Global accessors 419A20/1,232, 419EF0/270,
41A000/1,364 and 41A560/278 now have maintained source, as do leaves 41C4C0/52
(XY distance), 41C530/32 (motion velocity angle) and 4377A0/106 (reference angle
with float-rounded deltas and special coincident-vector result +pi/2). Reuse
the existing random, VM and generic interpreter providers. Follow the
[instruction dependency queue](ACTOR_INSTRUCTIONS.md) before the large
instruction dispatcher, then revisit creator
ABI in its genuine instruction/controller callers and execute the recursive
gate. Base defaults, aborting virtuals and manual node publication do not close
those dependencies.

### December 12: actual dispatcher creation context

Use actor-relative member accesses throughout the factory. This avoids the
candidate's separately cached state base and brings back the native EBP actor
and EBX captured master. Use the concrete `SetStageTimer` operation, which
inlines into the creator. The difficulty shift takes the runtime count
through i386 CL, and the `>=1000` path applies its mask to the live flags
word after the flag25 write.

The selected dispatcher graph now includes the actual constructor, state
constructor, master base, subroutine lookup and state update. The two
allocation/constructor TUs omit `/EHsc` in this context: neither native body
has the compiler's EH frame. This changes the prior
674-byte integrated creator to a complete 582-byte owner with stack name and
parameters (`RET 8`). It also restores the child's EDI constructor receiver
and preserves the stack state-update call. Across all 14 fields, including the
fixed owned table destinations, the retained-object comparison finds 29 byte
differences. The remaining differences are the zero/one registers and the
flag25/zero-store schedule. The 58-byte map is unchanged. This is not an
accepted exact owner, and the dispatcher itself still has an open extent.

The bounded construction executable now exercises the real factory with a
test-only updater observing the prepared actor. It checks both sides of the
1,000 threshold, raw copied values, both flag low bits, timer initialization,
list insertion, unsigned ID wrap, and ending-script selection. The updater
replaces the global master and returns -1; the factory still publishes to the
captured master. Both actors then use the real destructor. This fixture does
not execute the full state update or dispatcher.

### December 12: recover flag25's copy schedule

Express flag25 inheritance before clearing the independent word at state +234h.
VC9 interleaves the zero store between the flag word's initial XOR and its
mask/final XOR, as native does. The selected cold dispatcher graph still has
the complete 582-byte support contribution, stack name and parameter inputs,
`RET 8`, child constructor receiver EDI, and all 14 linked fields at their
native offsets. The full bound comparison now has 14 differences, down from
29: the registers carrying constant zero and one are still reversed. The
byte map and fixed local branch targets are unchanged.

The selected standalone cold owner also has 582 bytes and stack/RET8
inputs, but omits the initial ECX save. Its decoded fields do not land
at all the native offsets. Strict replay rejects it; equal extents do
not grant exactness. The focused factory/constructor CRT example still
passes with the test observer, not the actual recursive updater.

### Other actual creator call sites

The [ending startup](SECONDARY_ENDING_SPAWN.md) calls the shared creator at
`0x0044A916`. The second recovered owner, `SpawnSecondaryRecordReplacements`
at `0x0041AFF0`, passes a stack state pointer and returns zero with `RET 4`.
Its `0x50` creation request snapshots the source actor's twelve inherited
words once, sets counter and value to 10 and primary drop to -2, and captures
the start of the 2,000-record pool. It walks the pool in physical order,
selecting active-bit records in state 1 whose signed descriptor row has script
71. The matching record supplies XYZ to a real `MBossCard2_at2` creation at
`0x0041B08F`. Neither the host pointer nor inherited words are reloaded after
that nested call. The sentinel after the 2,000 records is not processed. No
external direct or valid literal incoming reference to this owner was found.
The raw interior hit in unaligned read-only constant bytes is not a pointer
field. Reachability and original authorship remain separate from the body.

The construction fixture now exercises this path with the real creator and
its test-only state update. It changes the actor's inherited source words and
the global host after the first selected record, checks that the two actors
still use the snapshot, and verifies the script lookup, complete XYZ copies,
filtering, publication and actual destruction.

The first selected candidate was 185/186 but LTCG folded the fixed script
name into the single creator caller. With the real ending startup also in
the selected recipe, cold `--unit spawn-secondary-record-replacements`
owns 190/186 bytes with all five decoded fields. The record stride and
counted-loop tail agree; the aligned 54h frame and record register differ
from native's unaligned 50h frame. Strict extent still rejects.

A retained-object dispatcher relink with both recovered creation callers,
the real ending update and the ordinary normal-COFF refresh has complete
decode, 143 ordered classes and 835/836 fields, at 17,676/17,740. Its local
interval deviation is 252 (versus 228 in the maintained 17,628-byte
checkpoint); 260 and 263 remain open. The integrated creator still has
582 bytes and 14 differences after binding all 14 fields, including its
fixed local destinations. Adding these genuine callers does not resolve
the swapped zero/one registers. Typed assignment of the inherited words
preserves the same 582-byte creator but does not change those registers;
a separate typed snapshot expands it to 614/582. Neither is retained.

The latest selected dispatcher cold build still gives 582 bytes and all 14
creator fields. Explicit timer flag snapshots and spelling the known frame
as one local constant both reproduce the same 14 non-linkage differences;
neither changes the ESI/EDI zero/one choice. Improving this body needs a
register-lifetime change rather than further rearranging the timer stores.

Two later dispatcher re-links isolated the remaining zero/one register swap.
Capturing the publication ID in a named local before increment and wrap
expands the creator to 590 bytes. Expressing the inlined timer stores directly
retains the complete 582-byte owner and all 14 fields, but leaves exactly the
same 14 differing register encodings. Neither variant replaces the maintained
creator. No diagnostic earns exact credit.

Extracting the real ending setup, list publication, or the complete
post-update tail into inline helpers does not change the 582-byte
contribution or its 14 differences in the dispatcher graph. A size-only
profile instead emits 444 bytes with six of the 14 native fields. Neither
lexical extraction nor a blanket size preference is a fix for the live
ESI/EDI assignments.

### Restore the creator's in-body timer assignment

The out-of-line `SetStageTimer` selected for animation event callers had
also introduced a call in this creator. The native body instead assigns
frame 2 in place. Call the existing inline `AssignStageTimerFrame` here
without changing the out-of-line timer entry used by the VM.

A retained-object control with the former world-position source gives the
same **518/582** standalone creator as the new position source, so the
loss of the in-body timer was independent of that provider. With the inline
assignment restored, the standalone control returns to **582/582** with
all 14 field roles; the absent ECX reservation still shifts field offsets.
The actual dispatcher provider returns from **522/582** to **582/582**,
with all 14 field positions, fixed table destinations, and only the 14
previously isolated ESI/EDI constant-register differences. A scoped cold
dispatcher build reproduces that complete creator contribution, including
all 14 native field positions. The dispatcher body and field roles are
unchanged by the provider change. The creator remains nonexact. The
affected script-viewer update cold replay still matches its full 1,228-byte
owner and all 78 fields. The standalone cold producer also restores the
same 582-byte extent and 14 roles as its retained control; strict comparison
rejects the field positions. The VC9/CRT actor-construction fixture and the
scoped exact ending-controller callback replay pass.
