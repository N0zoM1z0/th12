# Independent score recording cleanup

Three standalone native owners use the established eight-byte workspace
prefix from GameplaySceneLifetime.hpp. 0043D020 conditionally frees each
of the header and decoded payload and nulls the corresponding pointer.
0043D0B0 captures the global workspace at 004B451C, releases the two
buffers if the workspace exists, deletes the allocation, and clears the
global even when it was already null. 0043D100 releases the same buffers,
calls operator delete, and returns the original workspace address in EAX.
There is no null-receiver guard on the two independent pointer owners.

The bodies have 15, 24, and 19 instructions in complete 45, 76, and 56-byte
extents. The preceding bytes are INT3, the previous factory RET, and INT3
respectively; all following bytes are INT3. Full-file raw DWORD windows
and external executable E8/E9 scans find no entry or interior references.
Original standalone callers, nominal declarations and origin remain
indeterminate. The existing inline gameplay cleanup is an observed
semantic corroboration, not an invented caller for these standalone owners.

All three pinned VC9 cold primary PE/MAP/PDB contributions compare
strictly exact, with 2, 5 and 3 exhaustively bound native fields
respectively, through actual CRT free and operator delete. The ordinary
C++ helper is inlined into the three owners, without assembly or padding.

A separate real CRT fixture covers all four combinations of buffer
presence for each entry, idempotent buffer release and global destruction,
null global destruction, guard preservation, pointer identity and global
publication order at the deletion boundary. It executes owned heap
allocations, not original game code or diagnostic link anchors.

    scripts/repo-python scripts/build-match-unit.py --unit release-score-recording-buffers --unit destroy-score-recording-workspace --unit delete-score-recording-workspace
    scripts/repo-python scripts/compare-linked-function.py --unit release-score-recording-buffers
    scripts/repo-python scripts/compare-linked-function.py --unit destroy-score-recording-workspace
    scripts/repo-python scripts/compare-linked-function.py --unit delete-score-recording-workspace
    scripts/repo-python scripts/test-score-recording-cleanup.py
