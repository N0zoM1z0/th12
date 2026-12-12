# Actor instruction UI and cleanup dependencies

These complete owners extend the dispatcher dependency chain before the retained
animation constructor and selector. Source presence, exact codegen and execution
of the complete actor cycle remain separate.

| Entry | Maintained owner | Complete cold result |
| --- | --- | --- |
| 421740/55 | PublishActorInstructionHostAnimation | 52/native55; all four fields bound; 35 full differences |
| 422C40/69 | CacheActorInstructionPosition | Linked exact; all nine fields |
| 43E250/225 | PublishActorInstructionPopup | 225 bytes; both fields bound; 119 full byte differences |
| 414C60/350 | RequestSecondaryMasterActorCleanup | 125 bytes; all four candidate fields bound; 343 differing/missing positions |

## Actual factory input contract

The native 4615A0 entry copies EAX into the layer register and ECX into the
position register. The stack contains file, hidden ID output, script and flags;
RET16 removes those four words. Native 421740 therefore passes **script 0,
layer 23**, null position and zero flags. The older direct-target label said
script 23 and was wrong. Native 41F900 similarly supplies scripts 0..3, all at
layer 23. The five-input logical factory declaration was already correct.

The first UI draft followed that stale label. Complete comparison rejected it,
and inspecting the actual callee corrected both source and runtime expectations.
That draft's successful source fixture did not validate the native contract.
Do not infer argument meaning from the caller's immediate or a decompiler list.
See [the general factory](SCENE_ANIMATION_FACTORY.md).

421740 reads actual runtime+558 mode, rejecting 8 before touching the host. It
then rejects resource flag20h. Otherwise it obtains host 43E4+6CE4's file and
calls the actual general factory, discarding its returned ID. Publication goes
to the primary back list. No missing-host/file guard or replacement interpreter
is introduced. Retaining only this constant factory call specialized the first
producer; the retained probe also passes independent real general-factory inputs.
The corrected cold owner is 52/native55 bytes with all four fields bound and
35 differing/missing positions, including all three absent native bytes.
Its actual factory calling context remains an exact obligation.

## Global coordinate cache and popup ring

422C40 checks global 4D50C0+0C bit0, setting only that bit when clear, then stores
`(double(x)+32.0)+192.0`, `double(y)+16.0` and z at+0/+4/+8. It always returns
the actual global vector pointer. It does not clamp or project through matrices.
The dispatcher copies the result into a VM offset. All 69 code bytes and all
nine fields replay exactly: six global references and three double constants.
The complete body and both native/local destinations remain enforced.

43E250 uses the existing session owner 4524, not the master actor list or retained
item pool. Its signed next index is+14; values>=10 reset to0. Ten 40h popup
records begin+4CC, immediately after the lifetime owner's VM. Each carries a
physical twelve-byte digit prefix, position+0C, value+18, timer+1C, active byte+38
and digit-count byte+39. Original nominal member declarations remain unknown.
No negative-index guard or extra clear is supplied.

Nonnegative values emit reversed decimal digits; zero emits one zero. Every
negative value emits one marker 10, including INT_MIN. Positive 32-bit values use
at most ten digits; unused digit bytes and unrelated record bytes remain intact.
The helper sets active, digit count and value, resets the actual SceneVmTimer to
frame-1, copies the raw vector and increments the ring index. Timer initialization
binds scale and sets bit0 only when uninitialized; otherwise its scale and other
flags are preserved. The vector copy retains raw signed-zero/nonfinite bits.

The negative-first natural source yielded 221 bytes. Placing the nonnegative
path first yields 225, but its negative/zero block stays before common setup and
its loop gets alignment; native places the negative marker block after RET.
The scale field is at candidate 173 versus native 168. Both complete fields are
canonically bound, and all 225 positions are compared: 119 differ. Equal size is
not exactness. No source padding, forced registers or fabricated return is used.

## Master cleanup prerequisite

The actual 41F900 constructor also calls 414C60. Its source now reuses actual
general animation creation and AdvanceStageTimer instead of substituting them.
It captures the original master and each node's next pointer before executing
an animation script. Actors are eligible when none of flags 6004A0h is set or
flag 100h overrides that exclusion. The existing ending settings supply script
and file index. A nonnegative script creates a layer 4 primary-back animation
with coordinate-conversion flag 1 at the actor's world position. The file lookup
reloads the real master global, as native does.

After animation creation it ORs actor state bit01000000h; a negative script
still sets that bit. It never unlinks or deletes the actor in this traversal.
The existing master scheduler performs destruction later. Finally it advances
the captured master's already initialized timer, including when the list is
empty. It does not invent timer initialization or cache the runtime lock flag.

Native 350 bytes inline the factory's lock/allocation/binding/publication and
contain 17 fields. The natural shared-factory candidate owns 125 bytes with four
uniquely bound fields (two master globals, actual factory and actual timer).
Full strict actual-size PE/MAP/PDB ownership and complete decoding pass; the
native-size oracle rejects it. Full diagnostic comparison has 343 differences,
including all 225 missing native bytes. This is complete source, not exact.

## Evidence and execution scope

All four native scopes, adjacent boundaries, actual callers and origin were
reviewed. Read-only Ghidra reports no exterior interior references. Full raw-text
E8/E9 and unaligned whole-file pointer scans find no exterior interior candidate.
Original authorship remains indeterminate.

The expanded real-CRT ANM driver links all four actual owners, general factory,
allocator, interpreter, binding, publication and timer providers. It supplies
physical input storage; no owned provider is replaced. It checks cache flags/
aliasing/signed zero; popup zero/negative/INT_MAX digits, ring wrap, retained
bytes and both timer-init branches; guarded host avoidance and real script 0/
layer 23 back publication in both lock modes; and master eligibility, request-bit
preservation, skipped scripts, unchanged list links/count, actual converted
animation positions, both lock modes and empty-list timer advancement.

```bash
scripts/repo-python scripts/build-match-unit.py --unit publish-actor-instruction-host-animation --unit cache-actor-instruction-position --unit publish-actor-instruction-popup
scripts/repo-python scripts/build-match-unit.py --unit request-secondary-master-actor-cleanup
scripts/repo-python scripts/test-animation-vm-execution.py
```

Use the linked comparator with each explicit unit. Only the coordinate cache is
currently exact. These bounded examples do not execute the complete actor
constructor/script/controller cycle or establish original-game equivalence.

## Session actor-record cleanup chain

The next constructor prerequisites now have complete source in
`SessionActorRecordCleanup.cpp` and `SessionActorRecordTransition.cpp`.

| Entry | Service | Cold complete result |
| --- | --- | --- |
| 40D560/93 | IsSessionActorPositionOutside | Normal-COFF exact; all four double fields |
| 40C8B0/494 | BeginSessionActorRecordCleanup | 495 bytes; all 18 field roles; strict extent rejection |
| 40D230/96 | SweepSessionActorRecords | 95 bytes; three bound fields; 53 differing/missing positions |

The boundary predicate receives a real vector in ECX and two stack floats,
returns integer zero/one and ends RET8. It tests x+halfWidth<=-192,
x-halfWidth>=192, y+halfHeight<=0 and y-halfHeight>=448, in that order.
Touching an exterior boundary is outside. Ordered comparisons retain the native
NaN behavior: an unordered comparison alone does not mark outside. Z is not read.
Both the entry and actual record+4BC callers establish this physical contract;
the analyzer's inferred nominal member is not an original class declaration.
Every byte and all four canonical constant DIR32 fields compare exactly.

The transition reuses the existing 9F8h SessionActorFileRecordView, its actual
embedded VM+8 and timer+4E4. Only state532 values 1/2 transition; other values
return 0 unchanged. The independent observed fields are flags+0, filter value+4,
position+4BC and ending script+524. The position predicate receives 8.0f for both
extents. No secondary record allocation or replacement VM is introduced.

On the inside path it stores state 3 **before** invoking the actual VM event
callback with event 1. It then writes VM event 1 and reloads the ending script.
For a nonnegative script, the inlined publication path increments the real
actor-file reference count, allocates a VM at layer 23, copies the relative
position (X + 224, Y + 16, unchanged Z), binds the script and appends it to
the primary back list. Both lock decisions read the live runtime flags.
It resets the actual first timer to frame -1.
A callback's subsequent state write remains in effect. On the outside path the
callback sees the old state, VM event 1 follows the callback, flags OR 8 follows,
and state 3 is stored last; the timer and factory are untouched. The source keeps
these two callback sequences separate to preserve that observable order.

The sweep captures host records at actual actor-file owner+64. If distortion
flag 1 is set and its independent value+78 is in 96..99 inclusive, it returns
before record reads. Otherwise it visits precisely the first 2000 records of
the existing 2001-record allocation, skipping state 0/3. Any nonzero filter,
including -1, additionally skips records whose+4 value is nonzero. It calls the
actual transition; it does not clear records or create items by substitution.
The final slot is excluded even if prepared with active state 1.

The predicate is retained as an actual normal-COFF support producer in the
linked caller context, preserving the observed ECX/two-float/RET8 ABI. The
selected transition now has a complete 495-byte PE/MAP/PDB contribution
(native 494), with native ESI input and all 18 linked field roles. The
previous out-of-line factory candidate had only 291 bytes and five fields.
The normal-COFF binder preserves the actual ECX file and two stack words;
its displacement and the primary-back call's displacement are at their
native offsets. The 10h local frame is present, but register saves, embedded
VM addressing and the late position/script scheduling still differ. Strict
extent rejects the transition and the 95/native96-byte sweep, whose three
field roles are unchanged. In the selected record-tick graph the transition
support body is 497/native494 with all 18 roles, and the tick remains
1,630/native1,586 with all 56 fields. No size-only exactness is assigned.

All three boundaries, RET exits, adjacency, actual callers and origins were
reviewed. Ghidra finds no exterior interior references; full raw E8/E9 and
unaligned whole-file pointer scans also find none. Original authorship remains
indeterminate. The expanded actual-ANM/real-CRT driver checks all four rectangle
edges, neighboring inside values, quiet-NaN comparisons, both locks, callback
observations and writes, event ordering, real layer 23 ending animation positions,
first-timer preservation/reset, nonzero filtering, both guard endpoints and an
active excluded final slot. All corrected bounded examples pass without owned
provider replacements or a claim of whole-game equivalence. The focused
factory fixture also exercises the actual inlined cleanup with both lock
modes, an ordered outside-edge case, callback/event order, and independent
timer behavior. Its interpreter observation is a fixture boundary.

```bash
scripts/repo-python scripts/build-match-unit.py --unit begin-session-actor-record-cleanup
scripts/repo-python scripts/compare-linked-function.py --unit begin-session-actor-record-cleanup
scripts/repo-python scripts/compare-linked-function.py --unit sweep-session-actor-records
scripts/repo-python scripts/test-scene-animation-factory.py
```

The selected linked units share the same producer and need one cold build,
not two.

## Retained construction checkpoint

The complete 41F900/732 and 41FBE0/180 owners now have source in
`SessionRetainedAnimationConstruction.cpp`; see
[construction and replacement](SESSION_RETAINED_ANIMATION.md). Initial complete
comparisons retain 663/native732 and 162/native180 frontiers, with all 24/eight
fields assigned. Actual ANM/CRT execution covers construction, replacement,
release/publication order, settings and transitive cleanup through real providers.
No constructor prefix or settings-inlining diagnostic grants exact credit.

The observed object+0C word is transition state, not a class selector. All three
actual slot+14 bodies store 1 there on transition, and the constructor skips that
state. Its prepared state 1/empty-list examples do not exercise those unsupplied
virtual game bodies. The paired polar dependency 42E880/30 is now complete exact.

## Next prerequisites

Supply the real virtual transitions 42A800/604,42BD90/741,42E3E0/460 with their
actual receiver, stack inputs, loops, return and publication behavior. Their
existing item/ANM providers are supplied; 42E880 is now exact. Preserve all 604
bytes of 42A800, including its three alignment bytes, instead of Ghidra's 601
instruction bytes. Mixed-list execution stays open until actual providers and
creation/publication contexts are present; do not substitute base defaults or
prepared empty-list results for that gate. Continue the same dispatcher callee
register afterward, before supplying the complete 4154D0 owner.
