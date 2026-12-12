# Session44F4 list owner initialization and creation

Outer startup 421CD0 calls factory 4281C0. Both complete owners now have ordinary
source in `SessionOwner44f4Initialization.cpp` and cold zero-difference comparisons
in one 36-TU actual-provider context. The existing individual boundary reviews
remain valid; origin is indeterminate. This closes their source/codegen gates,
not the registered callbacks, complete laser subsystem or native game product.

| Owner | Complete native extent | Instructions | Exhaustive linked fields |
| --- | --- | ---: | ---: |
| InitializeSessionOwner44f4 | 427FD0..4280C9 / 250 bytes | 83 | 11 |
| CreateSessionOwner44f4 | 4281C0..428229 / 106 bytes | 39 | 7 |

## Allocation and embedded sentinel

The factory allocates 490h bytes. The complete asserted physical view contains
update/draw chains at 08/0C, an actual LaserDataInf member at 10, the tail pointer
at 464, count at 468, serial at 46C and animation document at 488. Unreviewed
storage remains opaque. Native cleanup's first-node word at 18 is the embedded
sentinel's `next` member, not a separate unrelated list root.

C++ first constructs the embedded LaserDataInf through the existing real
427EC0 constructor. The owner constructor then clears **the entire allocation**,
including the newly constructed sentinel's vtable, timers and scale pointers.
It writes serial=10000h and publishes g_SessionOwner44f4. Unlike 43D4, it does
not set stateFlags mask 2. Do not reconstruct this as a raw allocation with an
omitted member constructor, retain its virtual table, or initialize only the
owner's nonmember prefix. The canonical factory calls the real member constructor
before its own memset, and the full comparison retains both calls.

The factory invokes the real initializer with its captured owner. Any nonzero
result calls the existing DestroySessionOwner44f4 and operator delete, then
returns null. Zero returns the captured owner. Resource/chain exceptions propagate
without a new local rollback. No native null-allocation guard is added.

## Resource and chain publication

The initializer acquires slot 6 / `bullet.anm` through the existing actual
AcquireAnimationDocument45FE60. It stores the result at 488 before testing it.
Null appends the distinct 49F6A8 diagnostic through ordinary AppendLog464220,
returns -1, and leaves both chains and the tail pointer unchanged. It does not
set hasError or restore an old document or singleton.

Success constructs two real 24h chain elements. It installs callback/context
before flags=(flags&~2)|1, then registers update at priority 20 and draw at 29.
Each owner chain pointer is published after registration returns; registration
results are ignored. Only after both registrations does `last` become
`&sentinel`. Existing object bytes outside those explicit stores are retained.
The independently supplied variable-priority registration probe preserves the
real shared registration interface, following the established 43D4 context.

The callback addresses 4283D0 and 428430 and their draw helper 4283A0 now have
complete ordinary C++ source in `SessionOwner44f4Callbacks.cpp`. The update
callback gates session flags 1/4/400 and temporarily zeros/restores the animation
time scale under flag 2; the draw callback gates flag4 and tail-jumps to the list
traversal. The update body handles tween expiry, virtual/state removal, list
repair, count/tail maintenance and first-timer advancement; the draw traversal
captures next before virtual Slot0c and skips transition-state 1 nodes.

Their read-only native spans and incoming references now have independent
boundary reviews: 4283A0..4283CC (45 bytes, including six bytes of unreachable
LEA alignment), 4283D0..42842B (92 bytes) and 428430..428448 (25 bytes). The
initializer references the two callback entries; the draw wrapper jumps to the
traversal. No external interior references were found. The 36-case real-CRT
fixture now exercises update/draw traversal and callback pause/gates. These are
source-semantic results only: the private native EDI/EAX owner-register protocol
is not reproduced by ordinary C++ signatures, and no exact codegen credit is
claimed. Origin remains indeterminate. See [secondary effects](SECONDARY_EFFECTS.md).

## Comparison and source protocols

The primary PE/MAP/PDB binds the actual acquisition/resource/ANM/texture chain,
ordinary logger, registration/removal, existing lower cleanup, real LaserDataInf
constructor/default virtuals and scene-VM provider. All 250/106 bytes and all
11/7 decoded linked fields compare with zero differences. No padding, fake
register declarations, copied target instructions or syntax/profile search was
needed. Required constructor, initializer and cleanup fields bind the actual
source providers. The existing cleanup/constructor historical acceptance is
not replayed merely because the new caller consumes them.

All 32 eight-TU real-CRT protocol cases pass. The fixture uses the actual
initializer, factory, member
constructor/defaults, logger, registration, removal and lower cleanup. It checks
whole-owner snapshots, constructor clearing/publication at resource acquisition,
resource failure, global replacement, every allocation exception prefix, chain
identities/priorities, deferred tail publication and linked-node destruction.
Both critical-section paths are covered. The fixture must initialize both chain
section 0 and logger section 3: the initial fixture omitted section 3 and
deadlocked only in the locked resource-failure cases. This was a fixture defect,
not a source/native mismatch. Resource acquisition and uncalled
callback identities are explicit test boundaries; unrelated cleanup entry points
fail fast. These tests do not observe original-game runtime equivalence.

Selected recovery commands (one producer for both extents):

```bash
scripts/repo-python scripts/build-match-unit.py --unit initialize-session-owner-44f4
scripts/repo-python scripts/compare-linked-function.py --unit initialize-session-owner-44f4
scripts/repo-python scripts/compare-linked-function.py --unit create-session-owner-44f4
scripts/repo-python scripts/test-session-owner-44f4.py
```

The4534 initializer/factory and worker entry are now exact; recurring refresh
4385B0 and outer startup421CD0 have complete nonexact source. See
[reference refresh](REFERENCE_EMITTER_REFRESH.md) and
[runtime startup](RUNTIME_SESSION_START_REVIEW.md) for those contexts. The
44F4 callback and traversal codegen frontiers are separate from the exact
initializer/factory. Rebuild only the selected affected unit when needed.
