# Dispatcher drop emission and filtered actor cleanup

These are actual direct consumers of4154D0, after the record-area package.
They reuse existing item/distribution, ANM publication and timer providers.

## Optional primary drop emission412100/52

[EmitSecondaryDrops](../src/SecondaryDropEmission.cpp) takes the existing58h
SecondaryDropDistributionView and world position. It conditionally creates the
nonzero primary type at that position, angle-1.5707963705062866f and speed
2.200000047683716f, then **always** calls DistributeSecondaryDrops and clears the
primary type afterward. The distributor already clears all19 counts but emits
only the first18; the wrapper does not clear dimensions or normalize the input.
Even an empty descriptor consumes the distributor's initial RNG pair. Failure
to allocate a primary item does not prevent distribution or the final clear.

The actual dispatcher opcode409 enters at417A25, passes state+1620 in ESI and
state+34 in EAX, and calls at417A2E. No real ECX/EDX inputs exist; Ghidra's extra
fastcall arguments are hypotheses. The native wrapper saves EDI, copies position
there for the distributor, passes four stack arguments to actual item4273F0
(RET16), then pushes the descriptor to412140 (position EDI, RET4). It returns void
with RET. Natural stdcall source plus the real lower graph reproduces this ABI;
there are no fabricated register declarations.

Cold pinned VC9 Ob1 produces a complete52-byte primary PE/MAP/PDB contribution.
All four exhaustive fields (two float DIR32 and two real REL32) and every byte
replay with zero differences under the strict comparator. Actual item source is
normal COFF to preserve its native four-stack-input contract. Distribution stays
464/native451 in this context, with a natural aligned frame and its separate
numerical/codegen frontier; its position EDI and descriptor-stack/RET4 contract
are independently retained. Exactness of the wrapper does not extend to either
callee or the whole product.

The complete18-instruction entry/RET, preceding boundary and following padding
were reviewed. The sole decoded caller is the dispatcher; full raw executable
E8/E9 and unaligned pointer scans find no exterior interior entry. Existing
boundary confidence is high and original authorship remains indeterminate.

## Script-base-filtered deferred cleanup414DC0/369

[RequestSecondaryActorsByScriptCleanup](../src/SecondaryScriptCleanup.cpp) takes
one stack scriptBase and returns the actual master timer current in EAX, RET4.
Ghidra's ulonglong return has no native high-word contract. Actual dispatcher
opcode451 at417B82 resolves argument0, pushes it and calls at417B8C.

Capture the entry master for its list and final timer. Capture next+4 before
processing every actor. Eligibility is the same as existing unfiltered414C60:
`!(flags & 0x6004a0) || (flags & 0x100)`. Then compare actor+1274, the state script
base, to the requested value before any effect or marking.

For a selected actor, read actual ending script+26BC and file index+26C0. A
nonnegative script publishes the real primary-back/layer4 effect using the
**live global master's** file[index] and actor world position+1074. Retain the
actual allocator, optional-position offsets, BindScript execution, publication
and conditional lock/depth9 protocol. Only after that publication/unlock, OR
actor flags+26F8 with1000000h. A negative script still marks the selected actor.
Do not emit drops, play ending sound, invoke the actor ending hook, unlink or
synchronously delete the actor here. The scheduler owns subsequent destruction.

Always advance the **entry master's** timer+50, even with an empty list or no
matching script. An already marked actor is not excluded by1000000h alone.
The native input contract, list-next capture and post-publication mark
follow the established unfiltered service rather than invented nominal fields.

Full native369 bytes include89 instructions and17 external fields. Boundaries,
entry caller, adjacent owners and indeterminate origin were reviewed. No decoded
exterior interior reference or raw E8/E9 interior branch exists. Two unaligned
raw pointer values414E45 at file9E034/9E094 are the same null-terminated ASCII
language tag `ENA` in read-only language tables, interleaved with string pointers;
they do not establish an additional code entry.

The initial Ob1 candidate is137/native369, all four candidate fields uniquely
bound (master twice, real factory4615A0 and timer464A80), full357 differing/missing
positions including232 absent native bytes. Its actual general factory call
retains source behavior but does not reproduce the native expanded factory.
A directed Ob2 trial instead inlines the timer while retaining the factory:
215/native369, all seven fields uniquely bound, full352 differing/missing
positions including154 missing bytes. That is the wrong partition. Retain Ob1
and revisit the factory expansion in the real dispatcher/TU context; fixed local
destinations and all native17 fields remain required.


## Bounded execution and selected recovery

The expanded actual-provider drop driver passes both locking modes. It checks
primary-before-distribution ordering through distinct real item-ring slots,
angle/speed/position, clearing all counts and the primary type, the empty
wrapper's RNG consumption and allocation-failure cleanup. It links the real
item/distribution/ANM/interpreter/math providers and the real CRT, with SDK
exports forwarded to Wine. No owned callee is replaced for these examples.

The expanded actual-ANM driver also passes filtered cleanup examples: eligible
versus excluded flags, mismatched script base, negative ending script, layer4
publication, unchanged list/count, no-match and empty-list timer advancement,
returned current and both lock branches. Passive actor/master inputs do not
close genuine actor construction or the recursive dispatcher/controller cycle.

```bash
scripts/repo-python scripts/build-match-unit.py --unit emit-secondary-drops
scripts/repo-python scripts/compare-linked-function.py --unit emit-secondary-drops
scripts/repo-python scripts/build-match-unit.py --unit request-secondary-actors-by-script-cleanup
scripts/repo-python scripts/compare-linked-function.py --unit request-secondary-actors-by-script-cleanup
scripts/repo-python scripts/test-secondary-drop-distribution.py
scripts/repo-python scripts/test-animation-vm-execution.py
```

Only the wrapper strict comparison passes; filtered cleanup intentionally fails
its full owner-size check. Diagnostic address-anchor images are never executed.
Completed generated comparison/test/experiment families and private hypotheses
are removed after the maintained source, recipes and findings are saved.
