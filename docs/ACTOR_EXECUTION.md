# R04 C actor execution entry register

R04 B's installed-program dependency gate passes; actor creation and execution
must now reuse that actual graph together with existing construction, motion,
position, animation and lifetime owners. This register records the next native
dependencies. It does not claim new source, exact acceptance or actor execution.

## Actual creation depends on state update

The 582-byte creator at 00412990 allocates 27B8h and calls the maintained actor
constructor at 00413230. It initializes caller-supplied state, then calls the
unmapped 4,773-byte state updater at 00413840 before publishing the actor's
embedded node. Only afterward does it update master first/last/count and serial
cells. Its three direct callees are operator new, constructor and state update.
Skipping state update or reusing test-only manual registration would not supply
this production creation path.

State update's target-attested read-only Ghidra callee query identifies 39
distinct targets, including Win32/SDK/CRT boundaries. Existing owned source
already supplies timer/tween/counter, motion/position, program lookup, main/aux
reset, generic scheduling, mesh reset, animation allocation/publication/lookup/
creation/binding/events and sound enqueue. Existing nonexact contexts stay
nonexact. Query signatures, names and extents are hypotheses until the focused
native owner review; no database changes or inventory refresh are needed.

## Lower services before the state consumer

Nine direct targets currently have no mapped source. Their current reviewed
inventory sizes guide bounded packages, not acceptance by size:

| Entry | Current bytes | Initial observation / next action |
| --- | ---: | --- |
| 00412780 | 25 | Tests bits zero and five together at the existing 4B43CC owner's +7C; reuse that global declaration |
| 00461E30 | 63 | Actual VM-ID lookup followed by coordinate stores with three native double constants; review alias/order contract |
| 00461F40 | 36 | Actual VM-ID lookup followed by 00454FA0 with the found VM's +3F8 file; recover that lower owner first |
| 00414AF0 | 362 | Actor-associated state service; full semantic/ABI review pending |
| 0041A6F0 | 525 | Actor-associated state service; full semantic/ABI review pending |
| 0041C020 | 673 | Actor-associated state service; full semantic/ABI review pending |
| 00437980 | 244 | Cross-system state-update service; full semantic/ABI review pending |
| 004391C0 | 304 | Cross-system state-update service; full semantic/ABI review pending |
| 00439ED0 | 1438 | Cross-system state-update service; full semantic/ABI review pending |

The first package is the three small direct services plus the 285-byte lower
owner at 00454FA0. That owner was already recorded as unmapped in the R02
[consumer dependency register](ANIMATION_VM_DEPENDENCIES.md); this actual actor
caller now provides a concrete next context. Reuse actual VM lookup and existing
physical views. Review complete boundaries/origin, operand layout, callee/global
contracts and incoming consumers before adding natural source or a native recipe.
Compile early and compare complete selected owners. No new source is present at
this entry-register checkpoint.

Then review the remaining actor-associated and cross-system services as coherent
lower packages before closing the full state updater and creator. Identify any
R06 cycle from actual calls and record its revised dependency order. A missing
required service keeps its consumer execution path open; optional null inputs,
base virtual defaults and aborting fixtures do not implement it.

## Reuse and separate obligations

Keep the actual constructor's state clear after member construction, its
untouched tail/main bytes and borrowed installed program. Preserve sixteen VM
IDs at state +E0 separately from sixteen +1E0 sentinels. Real creation must
publish the embedded node once; actual detach/destruction must own subsequent
master bookkeeping, VM invalidation, reference cleanup and auxiliary deletion.

The actor's actual vtable at 0049FC50 supplies instruction wrapper 004154C0,
integer read/pointer 00419A20/00419EF0, float read/pointer 0041A000/0041A560 and
deleting destructor 004123A0. The instruction wrapper leads to the large
004154D0 dispatcher. These concrete game services remain explicit R04 C/R06
work; the generic manager's actual defaults do not establish actor behavior.
Native TU/private-ABI convergence, whole-product closure, original/reconstructed
runtime and portability remain separate from this dependency plan.
