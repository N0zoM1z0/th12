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

## Next prerequisites

The selected constructor 41F900/732 still needs the actual session-record cleanup
chain: 40D560/93 boundary predicate ->40C8B0/494 single-record transition ->
40D230/96 sweep. Reuse the existing 9F8h SessionActorFileRecordView and host storage;
the sweep visits the first 2000 of 2001 records, preserving its final sentinel.
Then supply 41F900 before 41FBE0/180. The existing 41CD90 destructor is already
maintained. Its virtual session-object+14 callbacks remain actual providers,
not defaults.
