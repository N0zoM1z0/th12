# Independent replay input chunk deleting owner

The native 0043CC90 entry follows the independent unlink at 0043CC50
and ends at the RET immediately before the 0043CCD0 channel clear.
All 64 bytes are owned by this function; executable E8/E9 and whole-image
absolute DWORD scans of the entry and interior found no references.
Original standalone callers and nominal deleting-method provenance remain
unknown. The receiver must be a non-null allocated input chunk.

The actual ReplayInputChunkView destructor destroys its intrusive link:
repair the next node's previous pointer, repair the previous node's next
pointer, and clear both owned link pointers. Then release the chunk through
the actual CRT operator delete (0046CA4F), and return its former address
without dereferencing it. No allocation or unrelated storage is changed.

Cold VC9 primary PE/MAP/PDB comparison is 64/64 exact with the single
native linked field at +36h and zero differences. The real CRT fixture
covers all four neighbor combinations, verifies full input storage and
both redzones at the deletion boundary, checks neighbor rewiring and
observes exactly one deallocation of the original storage each time.
The returned address is compared only as an integer. The fixture does
not execute the original game or the diagnostic anchor image.

    scripts/repo-python scripts/build-match-unit.py --unit delete-replay-input-chunk
    scripts/repo-python scripts/compare-linked-function.py --unit delete-replay-input-chunk
    scripts/repo-python scripts/test-replay-input-chunk-deletion.py
