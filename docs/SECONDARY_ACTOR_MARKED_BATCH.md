# Marked secondary actor batch operations

Three previously unlisted native owners (0041AD00, 0041AD90, 0041ADD0)
walk the existing master list at +68h, read the next node before changing
the actor state, and process only actors with state flag 400h. All return
zero, retain the list, and use the existing actor state at +1040h.

* Subtract 99999 from the counter, including the scaled/baseline variant.
  The inline arithmetic has the same signed division and 32-bit wrapping
  semantics as the independently maintained SecondaryCounterView::Subtract.
* Publish 1 in script integer slot 1, at actor-state +240h, using the
  existing SecondaryActorVariables projection.
* Clear flag 400h and set flag 100h without disturbing other flags.

The complete cold VC9 primary PE/MAP/PDB contributions match 132, 54 and
67 bytes respectively with zero differences. Each has the one native
master pointer linkage at offset 1. No original nominal declaration or
standalone caller is asserted. Complete RET extents and adjacent INT3
boundaries were reviewed.

The real VC9 CRT fixture compares the inlined subtraction to the actual
counter owner for scaled and unscaled values, negative and overflow cases,
and repeated traversals. It checks whole-actor byte preservation, an empty
list, skipped actors, the precise integer slot, unrelated flags, list links,
and idempotence after transition. No original-game runtime equivalence is
claimed.

```sh
scripts/repo-python scripts/build-match-unit.py --unit subtract-marked-secondary-actor-counters --unit request-marked-secondary-actor-state --unit transition-marked-secondary-actors
scripts/repo-python scripts/compare-linked-function.py --unit subtract-marked-secondary-actor-counters
scripts/repo-python scripts/test-secondary-actor-marked-batch.py
```
