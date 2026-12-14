# Independent replay timestamp capture

The native 10-byte owner at 0043C9A0 forwards the supplied 64-bit time
pointer to `_time64` (0046D5B7), including the native CRT return.
The 44-byte owner at 0043BBE0 captures the global replay owner before
calling the same CRT function with the payload timestamp at +0Ch. It
then reloads the captured owner's payload pointer and publishes variant
at +68h: selection +7 for nonzero selection, otherwise the current
`g_StageVariant`. It returns zero without a new error branch.

Both complete extents and adjacent INT3 boundaries were reviewed;
absolute DWORD and executable E8/E9 scans find no entry or interior
references. The private EAX timestamp and EDI selection conventions
arise from ordinary C++ functions and independent LTCG callers. The
original standalone callers, nominal declarations and provenance remain
unverified. No inline assembly or padding is used.

Both independent cold pinned VC9 primary PE/MAP/PDB owners compare
strictly exact: 10/10 and 44/44, with one and three exhaustively bound
native linked fields. The separate real CRT fixture checks writing a
timestamp, forwarding a null time pointer, five selections including
the zero/global path, and full payload preservation apart from the
observed timestamp and variant. The test observes real wall-clock bounds,
not an original-game runtime scenario; the comparison images are not run.

    scripts/repo-python scripts/build-match-unit.py --unit write-replay-timestamp
    scripts/repo-python scripts/compare-linked-function.py --unit write-replay-timestamp
    scripts/repo-python scripts/build-match-unit.py --unit capture-replay-save-timestamp
    scripts/repo-python scripts/compare-linked-function.py --unit capture-replay-save-timestamp
    scripts/repo-python scripts/test-replay-timestamp.py
