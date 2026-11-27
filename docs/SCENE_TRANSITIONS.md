# Scene transition owners — R03 C2

The six-word Stage consumer is corrected. Reconstruction now follows the
transition's lower drawing/timer/cleanup services, callbacks, initializer and
factory before actual Stage integration. Original nominal class, callback names,
authorship and production TU remain indeterminate.

## Bounded inventory extension

Five initializer-referenced callback entries had no analyzer function and were
absent from the provisional ledger. Canonical-byte recursive CFG recovery and
target-attested read-only explicit-span review establish these complete owners:

| Entry | Inclusive end | Bytes | Reachable instructions |
| --- | --- | ---: | ---: |
| 451ED0 | 451F2C | 93 | 34 |
| 4523E0 | 452461 | 130 | 45 |
| 4524C0 | 45253A | 123 | 41 |
| 452580 | 4525C9 | 74 | 21 |
| 4527F0 | 452958 | 361 | 124 |

Every byte is reachable code. There are no tables, internal alignment gaps,
escaping branches, overlapping existing owners or external interior references.
Following CC is excluded. Each entry has actual callback-address stores in
452A60's initializer; their locations agree between mapped analyzer references
and independent unaligned absolute-value scanning of every PE section.

Whole-text E8/E9 scanning finds no real outside call/branch into these spans.
Two apparent interior E9 candidates for 451ED0 occur inside the absolute address
operands of MOV instructions at 451E7D/451E89 in the already reviewed viewport
owner. They are not instruction starts. Native entry, adjacent code/padding,
complete reachable paths and every reference are reviewed together rather than
inferring boundaries from a RET pattern alone.

The analyzer project is unchanged: explicit-span queries use a read-only pseudo
decoder and do not create functions or alter listing bytes. New ledger current
names are UNANALYZED placeholders. Origin remains unknown/indeterminate: dedicated
timer/drawing behavior and game-state references do not prove original author,
class identity or library provenance. No source or exact rows are added by this
review.

The earlier C2 register incorrectly included 451F30 among missing inventory
entries. It already has a reviewed 499-byte row through 452122 and remains
unchanged. Its caller relationship is real, but it is an existing unsourced
provider. A separate three-byte sequence at 452130 is outside that owner; no
function or ownership claim is inferred from adjacency.

## Source dependency order

Existing lower providers are actual FlushRenderBatch, SetStageTimer,
AdvanceStageTimer, RandomNext32 and UnregisterChainElement. The native timer
begins at transition +30 in the 44-byte allocation. EndingAuxiliary and the
dialogue/session flag view are existing storage aliases; do not replace them
with a second guessed pause global.

Reconstruct the reviewed rectangle helper 451F30/499 and cleanup 452F00/166,
then their drawing/update and release callbacks. The rectangle helper captures
the initial batch only for its flush, constructs four 20-byte stack vertices,
performs its own temporary SDK state changes, invalidates the *current* renderer
after drawing and restores four stage settings. It is distinct from the R03
buffer-backed primitive rectangle owner.

Cleanup removes update and draw chains with actual lock/removal protocols;
release callback 452960/27 then deletes the allocation. The initializer/factory
must use these actual providers and all nine native mode destinations. Track
further transitive obligations explicitly; existing neighbor 452140/517 still
needs its own role/reference review. Scoped source integration, complete exact
codegen, native-product closure and runtime equivalence remain separate.

## Actual cleanup and auxiliary release

The 44-byte SceneTransitionView retains the observed chain, alpha/value and
embedded timer offsets. Its constructor clears the timer's lazy-init bit as
seen before the factory's full clear; no original nominal class is claimed.
The actual destructor and auxiliary release callback now have maintained source.

| Owner | Native bytes | Linked fields | Complete cold result |
| --- | ---: | ---: | --- |
| Destructor 452F00..452FA5 | 166 | 19 | Exact, zero differences |
| Release callback 452960..45297A | 27 | 2 | Exact, zero differences |

Cleanup samples update element and current manager before its first null test,
conditionally locks through the live runtime flag, removes through the actual
chain owner and rereads the flag before unlocking. It then independently reloads
the draw element and global manager for the second removal. It does not clear
the dying object's chain-pointer cells. No unconditional RAII unlock or extra
pointer reset is introduced.

The actual fastcall release callback deletes a nonnull context through this
destructor and real CRT delete, then returns native zero. Null context is accepted
by the delete expression. The cold producer includes actual chain removal and
dispatch plus genuine lifetime/auxiliary-installation operations. Native EAX
destructor receiver/RET and ECX callback receiver emerge naturally; no forced
register declaration or unused ABI argument is added.

Both complete primary-source PE/MAP/PDB contributions, current cold producer
provenance, every linked field and fixed local destination replay exactly.
Target-attested read-only review independently retains both complete boundaries,
zero external interior references and following padding. Origin remains
indeterminate. Only these two full results enter matches.csv.

The real-CRT driver uses actual insertion, removal, dispatch and Win32 critical
section zero. Both locking modes cover absent/update-only/draw-only/both chains,
unowned elements whose link/callback cells can be inspected, and the original
uncleared transition cells through raw storage after destruction. The live
auxiliary path returns code seven from the main callback, invokes actual release
under the dispatcher lock and removes/frees both owned elements and their owner.
Nested locking returns depth to zero, lists become empty and dispatch returns
one. No owned lifetime/chain provider is replaced or anchor executable run.

```bash
scripts/repo-python scripts/build-match-unit.py --unit destroy-scene-transition --unit release-scene-transition-callback
scripts/repo-python scripts/compare-linked-function.py --unit destroy-scene-transition
scripts/repo-python scripts/compare-linked-function.py --unit release-scene-transition-callback
scripts/repo-python scripts/test-scene-transition-lifetime.py
```

The rectangle helper and drawing/update callbacks remain next before the actual
initializer/factory/Stage source gate. Generated families are disposable; use
selected cold rebuilds after cleanup.
