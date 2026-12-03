# Runtime-session worker entry and launch

The omitted worker entry422280/5 and complete launcher430500/134 now have ordinary
source and cold zero-difference comparisons. The entry uses normal COFF with its
one actual relocation; the launcher uses a four-TU primary PE/MAP/PDB producer
and all18 exhaustive fields. Outer421CD0 has its own complete nonexact
[source checkpoint](RUNTIME_SESSION_START_REVIEW.md); these exact worker results
do not make it exact or close native product/runtime behavior.

| Owner | Native extent | Linked fields / relocations | Comparison |
| --- | --- | ---: | --- |
| RuntimeSessionWorkerEntry | 422280..422284 /5 | 1 normal-COFF REL32 | exact |
| LaunchRuntimeSessionWorker | 430500..430585 /134 | 18 linked fields | exact |

## Independent entry boundary and origin

The read-only target-attested Ghidra span and independent canonical-byte decode
both find one complete tail JMP from422280 to421CD0. Four preceding and eleven
following INT3 bytes separate it from reviewed neighbors421CD0..42227B and
422290..4226FE. No analyzer function was created or mapped target mutated.

Whole-PE raw pointer searches find exactly two references to the entry: fields
430532 and430540. The launcher's actual instructions430531/43053A respectively
pass it to the CRT and store it in the worker. No pointer references target any
of its four interior bytes. Whole-text fixed relative call/jump/conditional/short
branch scans find no incoming control candidate to this span, and687 neighboring
canonical instructions supply the adjacent-owner context. Ghidra likewise finds
zero external interior references. This closes the previously omitted extent,
not other gaps in the inventory.

Both input and return behavior belong to the actual outer owner. Its complete
review observes no explicit arguments and0/-1 in EAX with plain RET. The entry
adds no stack protocol or side effects and transfers the result unchanged.
Ordinary `return StartRuntimeSession()` emits the complete five-byte function;
the single relocation binds exactly to421CD0. No target bytes or assembly were
inserted into source.

The original callback declaration, source class, original authorship and TU
organization remain unknown. Origin stays indeterminate. Do not infer an unused
thread argument solely from the CRT's nominal function-pointer type or reclassify
the wrapper as authored. Outer source presence is recorded independently.

## Launcher and actual worker lifetime

The launcher uses the existing MainRuntime object, with a physical worker view
at7F0. Its fields map to thread7F4, threadId7F8, stopRequested7FC, active800 and
entry808. Critical section6 is at8A0; depth byte6 is at936. These are projections
of the existing object, not additional singleton data or invented storage.

If runtime flags590 mask8000 is set, it enters section6 and increments its depth.
It calls actual RuntimeWorkerView::Stop464C40 on this worker before publication.
Stop waits for and closes an existing handle, then clears thread and entry.
The launcher publishes entry422280, active=1 and stopRequested=0, then calls
actual CRT beginthreadex46E54B with null security, zero stack size, this entry,
null context, zero flags and the real threadId address. The returned handle is
stored after the call, including a null failure result. Return status remains0;
there is no invented launch-failure rollback.

The ordinary CRT declaration is retained with an explicit pointer conversion
at this observed publication boundary. The separate entry body keeps its
observed no-input transfer. No register annotation or fabricated argument changes
its native bytes. The reconstructed thread itself has not been run as gameplay.

The flags word is read again after the CRT call. Only a still-set mask8000 causes
LeaveCriticalSection and depth decrement. A callback clearing the mask leaves
the lock held. Exceptions likewise propagate with the completed Stop/publication
prefix and no fabricated lock guard. The real Stop and actual entry providers
are included in the four-TU launcher graph. The outer target, although now
sourced separately, remains an external diagnostic binding in this selected
graph, as do CRT/Win32 services. No historical unchanged
Stop cohort is replayed for new credit.

## Verification scope

The normal-COFF unit owns exactly five bytes and all of its one REL32 relocation.
The launcher's primary PE/MAP/PDB owns all134 bytes; all18 decoded linked fields
and every byte compare with zero differences. Its existing individual boundary
review covers28 instructions with no unexplained extent bytes or interior entry;
its origin remains indeterminate. Neither result is a masked size-only match.

All14 four-TU real-CRT protocol cases pass. The fixture uses the actual launcher,
entry and Stop implementation.
The beginthreadex boundary is an explicit observation spy that checks all six
actual inputs and publication order; it does not execute the worker. Real Win32
critical sections and signaled event handles exercise Stop's wait/close behavior.
Cases cover both lock paths, absent/existing handles, successful/failed thread
creation, callback-cleared flags and exceptions. Complete worker snapshots retain
vtable/unknown bytes and thread IDs on failure. The fixture repairs intentionally
retained locks only after observing source behavior. Original-game runtime
semantics, CRT callback ABI portability and full product closure remain open.

```bash
scripts/repo-python scripts/build-match-unit.py --unit runtime-session-worker-entry
scripts/repo-python scripts/compare-coff-function.py --unit runtime-session-worker-entry --json
scripts/repo-python scripts/build-match-unit.py --unit launch-runtime-session-worker
scripts/repo-python scripts/compare-linked-function.py --unit launch-runtime-session-worker
scripts/repo-python scripts/test-runtime-session-worker.py
```

Next converge the complete1452-byte outer StartRuntimeSession421CD0 using its
[full branch review](RUNTIME_SESSION_START_REVIEW.md). Its direct recurring
[emitter refresh](REFERENCE_EMITTER_REFRESH.md) now has source but a retained
codegen frontier. No unchanged historical compilation cohort needs replay.
