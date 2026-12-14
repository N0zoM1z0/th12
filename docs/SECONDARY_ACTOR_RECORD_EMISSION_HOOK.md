# Periodic secondary actor record emission hook

The previously unlisted native owner at 0041B0B0–0041B18E is a complete
223-byte routine taking the actor state in EDI and returning zero. It
tests the signed remainder of the current actor frame divided by script
integer 1. On a matching frame, it traverses exactly 2000 records from
the live actor-files owner (stride 9F8h). It selects records with flag 1,
state 1, and descriptor script 161.

For each match it publishes the record position plus the second actor
offset vector to the second emission request. It sets the host minimum
distance squared from state +16C8h, calls the actual EmitSessionActorRecords
producer, reloads the global host, and clears the threshold. The original
record traversal cursor survives the host reload. The native division is
unchecked, as is the descriptor index. No original nominal name or caller
is asserted.

The selected cold VC9 linked contribution is 223/223 bytes and contains
all four native external linkage roles, at candidate offsets 15, 86, 182,
190 versus native 15, 81, 176, 184. Strict comparison rejects the field
layout, so this is nonexact. Its private emitter uses a stacked request
instead of the native ESI request (also observed in the dispatcher graph).
A diagnostic removing the direct probe-to-emitter edge leaves the layout
unchanged. Two split cursor projections produce 213 bytes with all four
roles (15, 79, 165, 173); neither improves the selected extent and overall
field-offset deviation. Retain the simpler complete-record projection.

The real-CRT fixture executes the maintained hook and emission producer
with controlled record-creation, angle and sound boundaries. It checks the
frame gate, all three record predicates, first/last record selection,
exclusion of record 2000, second-request position and threshold publication,
full record preservation, and a host replacement during the first
emission. The fixture verifies that the original scan continues and the
reloaded host is cleared, not the previous host. It is a bounded source
test, not original-game runtime equivalence.

```sh
scripts/repo-python scripts/build-match-unit.py --unit emit-secondary-records-from-matching-actors
scripts/repo-python scripts/compare-linked-function.py --unit emit-secondary-records-from-matching-actors
scripts/repo-python scripts/test-secondary-actor-record-emission-hook.py
```
