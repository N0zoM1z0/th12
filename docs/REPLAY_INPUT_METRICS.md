# Independent replay input metrics and frame cursor snapshots

Six previously unlisted native entries use the maintained
ReplayInputChunkView and ReplayFrameCursorView physical layouts. The
metrics derive the sample-byte count from the sample cursor, the record
count from the six-byte record cursor, the record byte count, and their
combined byte count. No clamping or buffer mutation is introduced.
The two cursor operations copy the current frame and offset to their
saved fields and set +14h to zero or all ones, respectively. They
preserve the other cursor and intrusive-link fields.

| Native entry | Operation | Complete cold candidate/native |
| --- | --- | --- |
| 0043C8E0 | Save current frame and offset, reset index | 19/19 exact |
| 0043C920 | Sample byte count | 14/14 exact |
| 0043C930 | Record byte count | 28/28 exact |
| 0043C950 | Record count | 23/23 exact |
| 0043C970 | Combined record and sample bytes | 42/42 exact |
| 0043CAA0 | Save frame and offset, pre-start index | 19/19 exact |

All six native extents end in RET and have adjacent INT3. Mapped
executable E8/E9 and whole-image absolute scans found no entry or
interior reference candidates. The original standalone callers,
nominal declarations and provenance remain unknown. Existing inline
record and sample calculations in the save owner are not replaced by
speculative external calls.

The pinned VC9 cold linked graph reproduces all six complete primary
PDB contributions with zero differences and no linked fields. The real
CRT fixture uses the maintained chunk and cursor layouts and lifetime
constructors. It checks 30 record/sample combinations (including full
record capacity and the sample storage endpoint), 25 frame/offset
word pairs with both snapshot modes, and full storage/guard
preservation. This is bounded source behavior evidence, not a whole
game replay test.

```sh
scripts/repo-python scripts/build-match-unit.py --unit get-replay-input-sample-bytes --unit get-replay-input-record-bytes --unit get-replay-input-record-count --unit get-replay-input-total-bytes --unit save-replay-frame-cursor --unit save-replay-frame-cursor-before-start
scripts/repo-python scripts/compare-linked-function.py --unit get-replay-input-total-bytes
scripts/repo-python scripts/test-replay-input-metrics.py
```
