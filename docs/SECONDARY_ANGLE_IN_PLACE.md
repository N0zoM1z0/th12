# Independent in-place normalized angles

The complete 30-byte entries 00406630 and 00406650 subtract and add a
stacked float, respectively, to the float at the supplied receiver.
The sum or difference is rounded to single precision before the actual
NormalizeAngle call at 004646E0, then stored back to the same receiver.
EAX returns the receiver and RET4 consumes the offset. Both entries
have adjacent INT3 boundaries. Mapped executable E8/E9 and whole-image
absolute scans found no entry/interior reference candidates. The original
nominal declaration, caller and authorship remain unverified.

The pinned VC9 cold linked graph uses the actual normal-COFF normalizer
and independent argument-producing probe. Both primary PDB contributions
match all 30 bytes with one linked field at offset 19. Both strict replays
report zero differences. No synthetic register binding or padding is used.

The independent real VC9 CRT fixture checks positive/negative wrap,
single-precision rounding near 2^24, signed zero, large angle correction
budget, pointer identity, and neighboring guard words. It tests the source
contract and does not establish original-game runtime equivalence.

```sh
scripts/repo-python scripts/build-match-unit.py --unit subtract-normalized-secondary-angle --unit add-normalized-secondary-angle
scripts/repo-python scripts/compare-linked-function.py --unit subtract-normalized-secondary-angle
scripts/repo-python scripts/compare-linked-function.py --unit add-normalized-secondary-angle
scripts/repo-python scripts/test-secondary-angle-in-place.py
```
