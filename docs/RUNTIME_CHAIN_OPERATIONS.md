# Independent runtime chain allocation and shutdown operations

Three adjacent independently emitted complete native owners use the reviewed
ChainElement, ChainManagerView and runtime worker layouts. Each ends in RET
or RET 4 and has adjacent INT3. Mapped executable E8/E9 and whole-image
absolute reference scans find four direct entry calls to the allocator
(00462932, 00462952, 00462972, 00462992) and no entry/interior references
to the other two. Their nominal declarations and provenance remain unknown.

The allocator calls the real scalar operator new for 24h bytes, constructs
the priority, flag bit zero, callback fields and self-linked node, then
sets the ownership bit and installs the supplied callback. The remaining
flag bits and context are not initialized by this owner. Native allocation
failure behavior is not replaced by a new defensive protocol. The locked
unregister skips a null element; otherwise it conditionally enters the
first runtime critical section, updates the corresponding byte depth,
calls the actual unregister body, and samples the flag again before
leaving and decrementing the depth.

The independent stop-and-clear owner stops the actual runtime worker,
sets updatesPaused to one, executes the paused update chain, and clears
the update and draw lists through the existing ClearRuntimeChainList.
Unlike the larger destructor at 0044F200, it does not clear head callback
fields. The current global chain manager does not replace its explicit
manager receiver.

| Native entry | Complete candidate/native | Strict status |
| --- | --- | --- |
| 004627B0 | 46/46 | Nonexact; all five linked fields, four differing instruction bytes |
| 004627E0 | 82/82 | Exact; one actual scalar operator new linked field |
| 00462840 | 76/76 | Exact; all nine linked fields and zero differing bytes |

The selected pinned VC9 cold linked graph retains the actual worker,
chain dispatcher, list-clear and unregister source bodies. The allocator
matches its full PDB contribution and linked field with zero differences.
The first wrapper source incorrectly interpreted the native ESI value
as the manager and the stack value as the element. Re-reading the
actual 00462890 lower unregister body proves ECX is the element and
EDX the manager, consistent with its node comparison and head offsets.
The wrapper tests ESI and then copies ESI to ECX: its null guard must
therefore test the element, not the manager. Correcting this semantic
error naturally yields the native ESI element, stacked manager and
ECX/EDX lower call. The selected full cold graph matches all 76 bytes
and nine fields with zero differences; the 82-byte allocator regresses
exact. The independent accepted unregister context is unchanged.
A null manager with a nonnull element is not a supported native
guard path; the fixture no longer invents one.
The stop-and-clear owner originally retained five native roles but used EDI
for its manager. The recovered exact update executor now selects native EBX
and restores the 46-byte extent and all five field offsets. Only four bytes
at +34..37 differ, because the second head-address calculation and push
are scheduled in opposite order. No exact promotion.

The real VC9 CRT fixture uses real heap allocation/deallocation and
Win32 critical sections in both locking modes. It checks initialized
fields, heap-owned and externally retained elements, middle removal,
null-element/absent inputs, actual signaled worker handle shutdown, paused
auxiliary callbacks before list removal, both list heads and an unrelated
global manager, repeated cleanup and depth balance. It does not execute
the comparison image or original game.

```sh
scripts/repo-python scripts/build-match-unit.py --unit stop-and-clear-runtime-chains --unit allocate-runtime-chain-element --unit remove-runtime-chain-element-locked
scripts/repo-python scripts/compare-linked-function.py --unit allocate-runtime-chain-element
scripts/repo-python scripts/test-runtime-chain-operations.py
```
