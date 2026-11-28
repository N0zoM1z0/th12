# R04 C actor execution entry register

R04 B's installed-program dependency gate passes; actor creation and execution
must now reuse that actual graph together with existing construction, motion,
position, animation and lifetime owners. This register records the next native
dependencies. [The first lower package](ACTOR_SERVICES.md) now has complete
source and passes its bounded dependency gate, with exact status/position and
explicit complete rebind frontiers. Full actor execution remains open.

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

The initial query found nine direct targets without source. The first three,
threshold selector, pair step, ending, graze and contact now have maintained
source; only the damage service remains unmapped.
Their reviewed inventory sizes guide bounded packages, not acceptance by size:

| Entry | Current bytes | Initial observation / next action |
| --- | ---: | --- |
| 00412780 | 25 | Actual distortion query, complete cold exact; [source](../src/SecondaryActorDistortionStatus.cpp) |
| 00461E30 | 63 | Actual ID-pointer position, complete cold exact; [source](../src/SecondaryAnimationPosition.cpp) |
| 00461F40 | 36 | Actual ID-pointer rebind, two register-byte frontier; [source](../src/SecondaryAnimationScript.cpp) |
| 00414AF0 | 362 | [Ending body](ACTOR_DROPS.md), complete 344/362 frontier; direct-path examples pass, concrete callback/controller gate remains open |
| 0041A6F0 | 525 | [Life/time threshold selector](ACTOR_THRESHOLDS.md), complete 506/525 frontier; source dependency gate passes |
| 0041C020 | 673 | [Pair tween step](ACTOR_PAIR_TWEEN.md), complete 673/673 frontier; its 39-byte actor factor is exact |
| 00437980 | 244 | [Contact classifier](ACTOR_CROSS_SYSTEM.md); full238/244 with all5 fields, actual48-provider source gate passes |
| 004391C0 | 304 | [Graze source](ACTOR_CROSS_SYSTEM.md); full304/all22-field replay with ten stack bytes different; bounded source gate passes |
| 00439ED0 | 1438 | Cross-system state-update service; full semantic/ABI review pending |

The completed first lower package is the three small direct services plus the
285-byte rebind owner at 00454FA0. That owner was already recorded as unmapped in the R02
[consumer dependency register](ANIMATION_VM_DEPENDENCIES.md); this actual actor
caller now provides a concrete next context. Reuse actual VM lookup and existing
physical views. Review complete boundaries/origin, operand layout, callee/global
contracts and incoming consumers before adding natural source or a native recipe.
Compile early and compare complete selected owners. The first package now has
complete source, four cold comparisons and a passing 48-provider real-CRT graph;
its equal-size lower rebind remains field-rejected.

Then review the remaining actor-associated and cross-system services as coherent
lower packages before closing the full state updater and creator. Identify any
R06 cycle from actual calls and record its revised dependency order. A missing
required service keeps its consumer execution path open; optional null inputs,
base virtual defaults and aborting fixtures do not implement it.

The ending service at 00414AF0 now has its complete body and a 344/362 frontier.
Its direct lower distribution 00412140/451 and item factory 004273F0/1798 have
complete maintained source, passing 49/48-provider real-CRT graphs and classified
full native frontiers. Its
actual sound/animation providers also have source. The 50-provider direct-path
examples pass in both lock modes; its known nonnull controller cycle remains
unexecuted and the complete ending gate stays open. Next follow the explicit
[cross-system provider order](ACTOR_CROSS_SYSTEM.md) before state/creator closure.
The threshold selector has no outbound calls and uses actual timer/session
projections with a classified complete frontier.

[Drop review](ACTOR_DROPS.md) identifies 451 as distribution over the existing 58h
descriptor, not counter handling. Factory 1798 reuses the actual 2664-record pool
and its ordinary 600/special 16/ring 2048 partition. Its lower velocity helper and
distribution's ellipse helper now have source with complete 26/32 versus native
30/30 frontiers. Factory/distribution source gates now pass, retaining native
full/busy returns and the count/RNG distinctions. Next ending must retain the
concrete R06 cycle:
44A92F stores callback 44A890 at actor+103C; the 8-byte callback calls 44AF00/1700,
which reloads session 4B4534/actor+34 and reaches creator 412990 again. The callback
entry was absent from inventory at discovery and now has its own reviewed
boundary/indeterminate origin records. Close the ending/callback/controller/
creator/state group using actual providers; a null hook or test replacement
cannot establish that path.

The actor pair step at 0041C020/673 is a distinct physical copy of the existing
ANM step at 00458E40/673. All nonfield bytes agree when the four decoded address
operands are accounted for. Reuse the maintained pair/timer/easing implementation
under the actor's physical identities; its factor binding is 0041C3B0/39 rather
than animation 00459360/39. This target-copy finding is not exact/source credit.

The actor pair/factor source and complete comparisons now close their bounded
dependency gate. Factor is cold exact at 39 bytes/all one field; step 673/673 replays all
four fields with 52 differing mode17/Hermite bytes. Two native-order expression
diagnostics retain 677/four fields and are not adopted. Next inspect the ending
service's actual lower dependencies before adding its production body.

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
