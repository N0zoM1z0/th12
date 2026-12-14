# Independent replay record initialization owners

Four adjacent previously unlisted complete native entries initialize the
established replay stage, payload, metadata and input-chunk layouts.
Each extent ends in RET before adjacent INT3. Mapped executable E8/E9
and whole-image absolute scans found no entry or interior reference
candidates. Original nominal declarations, standalone callers and
provenance remain unverified.

| Native entry | Operation | Complete cold candidate/native |
| --- | --- | --- |
| 0043CB00 | Clear the A0h stage record | 19/19 exact |
| 0043CB20 | Initialize the embedded settings and clear the 70h payload | 26/26 exact |
| 0043CB40 | Initialize the 24h metadata record | 46/46 exact |
| 0043CB70 | Initialize the 18B0h input chunk | 63/63 exact |

The owners receive already supplied storage and return its address.
The payload invokes the actual ReplaySettingsSnapshotView::Initialize
at 00423250 before zeroing the complete payload, as independently
observed in the native instructions. Metadata clears the remaining
words and writes signature 72323174h, version 4 and flags 100h.
The input chunk clears the full block, sets its sample and record
cursors to their actual internal buffers, and initializes its
self-referencing intrusive node with null neighboring links.

A placement-new wrapper initially emitted an extra seven-byte
null-storage guard in all four owners. The native complete entries
operate directly on the supplied storage, so retain the actual
initialization statements and valid-storage precondition instead.
For the input chunk, direct assignment initially left nine differing
bytes at the record store/stack cleanup. Assignment through the actual
record cursor field pointer restores the native scheduling. An
independent qualified-cursor control also matched in diagnostic replay;
the simpler ordinary pointer version is selected.

The pinned VC9 cold linked graph reproduces all four distinct primary
PDB contributions, including all four actual CRT memset/settings
linked fields, with zero differences. The existing inline constructors
and their independent caller graphs are unchanged. The real CRT fixture
exercises all four owners with zero, A5h and FFh initial storage,
complete byte shadows, returned pointer identity, preserved joystick
bindings and adjacent guards. It invokes the real settings initializer.
The fixture does not execute the diagnostic comparison image or original
game, and no complete replay runtime equivalence is claimed.

```sh
scripts/repo-python scripts/build-match-unit.py --unit initialize-replay-stage-record --unit initialize-replay-payload-record --unit initialize-replay-metadata-record --unit initialize-replay-input-chunk
scripts/repo-python scripts/compare-linked-function.py --unit initialize-replay-input-chunk
scripts/repo-python scripts/test-replay-record-initialization.py
```
