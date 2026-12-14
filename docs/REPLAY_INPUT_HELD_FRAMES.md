# Independent replay input held-frame query

The complete 29-byte entry at 0043CA40 tests the requested bit in the
maintained ReplayInputRepeatView current mask (+118h). A set bit returns
the corresponding heldFrames (+94h) word, otherwise the sentinel 999.
The native private EAX receiver / ECX index arises naturally from the
selected ordinary two-argument C++ function and independent LTCG caller.
No clamping or modification of input storage is introduced; the logical
index is 0 through 31.

Both return instructions and adjacent INT3 boundaries were reviewed.
Whole-image absolute DWORD windows and mapped executable E8/E9 scans
found no entry or interior references. Original standalone callers,
nominal declaration and provenance remain unverified.

The selected cold pinned VC9 primary PE/MAP/PDB contribution is 29/29
with zero differences and no linked fields. The bounded real CRT fixture
checks all 32 pressed/unpressed bit positions and whole storage/guard
preservation (64 cases). No comparison image or original game is executed.

    scripts/repo-python scripts/build-match-unit.py --unit get-replay-input-held-frames
    scripts/repo-python scripts/compare-linked-function.py --unit get-replay-input-held-frames
    scripts/repo-python scripts/test-replay-input-held-frames.py
