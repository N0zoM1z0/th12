# Chain execution — R03 A1 source gate

`ChainDispatch.cpp` supplies both complete target-reviewed chain executors. Their
algorithms previously existed only in the borrowed diagnostic probe. Maintained
owners now use the actual shared MainRuntime flag, critical section 0 and depth
fields, plus the actual `ChainRemove.cpp` provider. The borrowed probe and all
independent accepted producer inputs are unchanged.

| Owner | Native extent | Candidate/native bytes | Complete result |
| --- | --- | --- | --- |
| ExecuteUpdateChain | `004624C0..0046261F` | 312/352 | Frontier; all 27 candidate fields decoded |
| ExecuteDrawChain | `00462620..0046273B` | 284/284 | Cold exact; all 24 fields and six-entry table |

Existing target-bound boundary/origin review includes the nine-entry update
switch at `004625FC` and six-entry draw switch at `00462724`. The executable
analyzer ranges omit owned alignment/table bytes; complete extents retain them.
Original authorship, nominal manager type and production TU remain indeterminate.

## Traversal and callback results

Update operates on its actual manager receiver; draw captures the global manager
before locking. Both capture the next-node pointer before invoking a callback.
Replacing the global manager during draw does not redirect removal or traversal.
A null main callback skips the element without counting it. A nonnull callback
with flags bit 1 clear is counted without invocation.

| Main callback result | Update | Draw |
| --- | --- | --- |
| 0 | Remove the current element through the actual remover; count it | Same |
| 1 / other unlisted values | Count and continue | Same |
| 2 | Retry if bit 1 is still set; reread callback/context | Same |
| 3 | Exit with result 1 | Same |
| 4 | Exit with result 0 | Same |
| 5 | Exit with result -1 | Same |
| 6 | Restart from the update head and reset count | Ordinary continue |
| 7 | Invoke auxiliary callback if present; ignore its result | Ordinary continue |
| 8 | Exit with result 0 | Ordinary continue |

Update pause selects the auxiliary path only after the main-callback/null and
flag-bit gates. Retry retains the original saved next cursor. Restart instead
reloads the manager head and resets the accumulated count. No cycle guards or
new malformed-list semantics are introduced.

Each main callback runs after conditional chain-lock release and before
conditional reacquisition. Auxiliary callbacks run under the current lock.
Every lock operation rereads the live runtime flag. Clearing that flag inside an
auxiliary callback can suppress the native exit release and leave depth one;
there is no unconditional RAII cleanup. Callback mutation is handled in the
observed order, without inventing another event or callback ABI.

## Complete comparison and validation

The cold `execute-update-chain` / `execute-draw-chain` producer uses the actual
remover and an independent logical-input probe. Complete primary PE/MAP/PDB
ownership, current producer provenance and exhaustive fields are checked.
Draw passes all 284 bytes with zero differences, including every table cell,
fixed local destination, global/lock addend, import and remover binding. No
masked bytes, size-only credit or support-object ownership waiver is used.

Update remains 312/352 with 27 candidate versus 26 native fields. Its current
producer uses a stack manager and RET4, versus native EBX manager and RET. Count/
next-register allocation, lock import reuse and control-flow layout also differ.
Actual frame callers in the later R03 presentation group are the next meaningful
private-ABI context. No fake convention or unused argument is added to obtain it.

The VC9 i386 real-CRT driver uses actual dispatch/removal and Win32 critical
section operations. Synthetic callback inputs cover all nine update codes, all
six draw codes, negative/out-of-range defaults, enabled-bit changes during retry,
null/disabled callbacks, pause/auxiliary behavior, restart counts, saved next
links, independent receiver/global managers and live lock-flag changes. It checks
main callbacks run outside the lock and the held-lock auxiliary exit exception.
There is no owned dispatcher/remover fixture or diagnostic anchor execution.

```bash
scripts/repo-python scripts/build-match-unit.py --unit execute-update-chain --unit execute-draw-chain
scripts/repo-python scripts/compare-linked-function.py --unit execute-update-chain
scripts/repo-python scripts/compare-linked-function.py --unit execute-draw-chain
scripts/repo-python scripts/test-chain-execution.py
```

Update's strict comparison returns nonzero. Generated families are disposable;
cold-build selected units before replay after cleanup. R03 A1's source gate
passes. R03 A2 now integrates renderer state/buffers and lifecycle/callbacks with
the actual chain and R02 VM owners. This does not close the native product or
original/reconstructed runtime comparison.
