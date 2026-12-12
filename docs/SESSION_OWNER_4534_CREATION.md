# Session4534 three-chain owner initialization and creation

Outer startup 421CD0 calls factory 44A230 after the actor instruction popups.
The complete initializer and factory now have ordinary source in
`SessionOwner4534Initialization.cpp`, with complete cold zero-difference results
in one eight-TU actual-provider producer. Existing individual boundary reviews
and indeterminate origins remain separate from source/codegen acceptance.

| Owner | Complete native extent | Instructions | Exhaustive linked fields |
| --- | --- | ---: | ---: |
| InitializeSessionOwner4534 | 449FA0..44A0D9 / 314 bytes | 103 | 10 |
| CreateSessionOwner4534 | 44A230..44A289 / 90 bytes | 38 | 6 |

## Allocation, timer and publication

The factory allocates 6Ch bytes. Its complete asserted view names flags at 00,
update/draw chain pointers at 08/0C, the actual SceneVmTimer member at 10, third
chain at 24 and animation ID at 3C. Remaining storage is opaque physical owner
data. The timer's ordinary member constructor first clears flags20 mask 1;
then the owner constructor clears the entire allocation, sets stateFlags mask 2,
and publishes g_SessionOwner4534 before invoking initialization.

The initializer constructs and configures three ordinary 24h chain elements:

1. Update callback 44A860, update priority 19, owner pointer 08.
2. Draw callback 44A870, draw priority 60, owner pointer 0C.
3. Auxiliary callback 44A880, draw priority 22, owner pointer 24.

Callback/context stores precede flags=(flags&~2)|1. Each owner pointer follows
its registration call. Results are ignored, and a later allocation exception
retains completed publication prefixes without rollback. The two draw nodes
therefore sort auxiliary-before-draw even though draw registers first.

Only after the third registration does timer10.SetFrame(-1) run. It publishes
previous=-1, current=0 and fraction=0. A preinitialized timer retains its scale
pointer and other flags. Otherwise it sets scale to g_AnimationTimeScale and
sets mask 1, retaining the native initialization stores before the final -1
publication. Do not move this timer operation into construction or before a
chain allocation; existing-object exception prefixes retain their old timer.

The native initializer's sole completed result is 0. Nevertheless, the actual
factory checks any nonzero result, calls the existing DestroySessionOwner4534,
deletes the captured allocation and returns null; zero returns the captured
owner. Ordinary source and the selected real context preserve this complete
failure branch naturally. No synthetic failing return, unused argument, volatile
variable, fake ABI declaration or padding was introduced to keep it.

## Providers and remaining ownership

The eight-TU producer contains actual shared cleanup, registration/removal,
animation-ID release/lookup and the established independent variable-priority
registration probe. It binds the initializer and cleanup symbols to these real
providers. The primary PE/MAP/PDB owns all 314/90 bytes; all 10/6 decoded linked
fields and complete bytes replay with zero differences. Logical source stdcall
initialization naturally lowers to the native EDI receiver/plain RET in this
context. Source syntax alone does not establish that private LTCG convention.

The update callback `0x0044A860` is now [cold exact](SECONDARY_ENDING_SPAWN.md)
at seven bytes with its real ending-update tail bound. Draw 44A870/10 and
auxiliary 44A880/10 have natural C++ callback wrappers and helper bodies in
`SecondaryEndingControllerDrawing.cpp`. The draw helper emits both counters and
the truncated percentage; the auxiliary helper handles the notification,
countdown, actor lookup and VM visibility/scale/position publication. Their
focused real-CRT fixture exercises both callbacks and passes 35 cases.

Draw and auxiliary codegen remain nonexact: normal-COFF helper candidates are
223/593 bytes versus
native 210/649, and the selected linked-PE PDB contributions are 217/592. Both
normal and linked callback wrappers are 7 bytes versus native 10. Native wrappers
preserve the owner in EBX across the helper call, while the ordinary C++ helpers
use stdcall stack parameters; strict complete-helper PDB extent checks reject
both. No exact credit is claimed. The 44A870/44A880 boundaries were already
reviewed and their origins remain indeterminate.
The diagnostic PE is not runnable. No callback semantics or whole-product
closure is claimed from the initializer/factory comparison.

All 26 seven-TU real-CRT cases pass. The fixture uses the real initializer,
factory, cleanup, registration,
removal, ID lookup and animation invalidation providers. It checks complete
owner snapshots, both timer-scale states, constructor/singleton publication,
all allocation exception prefixes, all three chain identities/priorities and
intrusive ordering, delayed timer publication and cleanup after singleton
replacement. The actual cleanup removes all three nodes, clears the singleton,
invalidates the selected animation and related VM, then clears animationId.
Both chain critical-section paths are exercised. Whole-owner snapshots compare
6Ch bytes; the double-aligned scratch union rounds to70h and must not extend a
heap-owner comparison into those extra four bytes. Uncalled callbacks and
unrelated cleanup methods are explicit fail-fast test boundaries. Tests of
maintained source do not prove original-game runtime equivalence.

Selected recovery commands (one producer for both extents):

```bash
scripts/repo-python scripts/build-match-unit.py --unit initialize-session-owner-4534
scripts/repo-python scripts/compare-linked-function.py --unit initialize-session-owner-4534
scripts/repo-python scripts/compare-linked-function.py --unit create-session-owner-4534
scripts/repo-python scripts/test-session-owner-4534.py
```

The recurring reference refresh4385B0/1968 and outer startup421CD0/1452 now have
complete nonexact source; worker entry422280 is exact. Refresh4385B0 is distinct
from allocation initializer435AE0. The registered callbacks remain separate
source obligations as described above. See [the current handoff](RE_HANDOFF.md).
Rebuild only selected affected units when
intentionally removed caches are needed again.
