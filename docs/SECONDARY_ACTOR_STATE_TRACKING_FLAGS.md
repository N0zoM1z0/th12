# State-relative tracking exclusion predicate

The previously unlisted 26-byte owner at 00407B30 takes a state pointer
in EAX and reads the reviewed flags word at +16B8h. It returns one when
any bit of 21h or 6000000h is set, zero otherwise. Its complete nine
instructions have two RET exits, closed local branches and adjacent INT3
bytes. Mapped executable E8/E9 and whole-image raw absolute scans found
no external entry or interior candidates. Original standalone caller,
nominal declaration and provenance remain indeterminate.

This is a separate physical owner from the actor-relative 00407B60
predicate, which reads the same field through actor+26F8h. Use the checked
SecondaryActorConstructionState layout, with an ordinary state pointer
and the two original flag tests. The independent dynamic pointer probe
recovers the native EAX receiver and the complete primary PE/MAP/PDB
contribution. All 26 bytes match with zero linked fields and zero
differences. No existing inline site is replaced by a speculative call.

The real VC9 CRT fixture checks each of the 32 individual flags, five
combined patterns and every byte of the state before and after the query.
No target-runtime equivalence is asserted.

```bash
scripts/repo-python scripts/build-match-unit.py --unit secondary-actor-state-tracking-exclusion-flags
scripts/repo-python scripts/compare-linked-function.py --unit secondary-actor-state-tracking-exclusion-flags
scripts/repo-python scripts/test-secondary-actor-state-tracking-flags.py
```
