# Independent replay presentation queries

The 9-byte native owner 0043AE40 reads the current rate at +34h through
g_PauseRecordTiming and returns the float in ST(0). The rate field is
already established by UpdatePauseRecordFrameTiming and the complete
PauseRecordTimingView. There is no null guard.

The 53-byte owner 0043BAE0 tests for a present runtime session, replay mode
1 and current input bit 200h, then returns 6 for a nonzero signed
frameCounter % 6 and 1 otherwise. This is distinct from the registered
auxiliary callback 0043C530: the independent owner does not read the
runtime flags at +60h. In the null-global path the replay receiver is not
accessed. No replay, timing, session or input storage is written.

The complete 3- and 15-instruction spans are bounded by INT3 on both sides.
Raw full-file DWORD windows and executable E8/E9 scans find no entry or
interior references. Original standalone callers, nominal declarations
and production provenance remain indeterminate. The ordinary C++ probe
retains the native private EAX receiver for the interval owner without
inventing a callback address consumer.

Both cold pinned VC9 /GL primary PE/MAP/PDB contributions compare strictly
exact at 9/9 and 53/53 bytes, with one and two exhaustively bound linked
fields. A separate real CRT fixture checks seven finite float payloads
(including negative zero), null-session short-circuit and 900 combinations
of replay modes, signed frame counts, current input and runtime flags,
with complete guard/storage preservation. The flags intentionally include
the registered callback's suppression bit to distinguish the two owners.

    scripts/repo-python scripts/build-match-unit.py --unit get-pause-record-timing-rate --unit get-replay-update-interval
    scripts/repo-python scripts/compare-linked-function.py --unit get-pause-record-timing-rate
    scripts/repo-python scripts/compare-linked-function.py --unit get-replay-update-interval
    scripts/repo-python scripts/test-replay-independent-presentation.py
