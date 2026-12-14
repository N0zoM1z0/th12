# Independent normalized angle value owners

Two previously unlisted complete native entries produce a normalized
single-float angle and return its output pointer. The second reads
the source angle, adds the incoming offset in wide precision, rounds
once to a float word, then calls the real NormalizeAngle owner. Its
source can alias the output. Each extent ends in RET4 between INT3
bytes. Mapped executable E8/E9 and whole-image raw absolute scans
find no external entry/interior reference candidates. The nominal
angle class, original declaration and standalone callers remain
unverified; no existing inline site is replaced by a speculative call.

| Entry | Physical operation | Cold candidate/native | Result |
| --- | --- | --- | --- |
| 00408730 | Normalize incoming float and return destination | 20/20 | Exact |
| 00408750 | Add offset to source angle, normalize and return destination | 30/30 | Exact |

The natural pointer-return interfaces preserve ESI as the result
receiver; the second takes the source in EAX. Both receive a stacked
float and call the actual normal-COFF NormalizeAngle provider at the
native field offsets +9 and +19. Both complete primary PE/MAP/PDB
contributions replay with zero differences.

The real VC9 CRT fixture checks nine normalized inputs, including
signed zero, large finite values and signed quiet NaNs, and six
angle-offset cases with independent and aliased destinations. Result
identity, original source preservation, single rounding and adjacent
guard words are checked. These are source behavior examples, not
original-game runtime equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit set-normalized-secondary-angle
scripts/repo-python scripts/compare-linked-function.py --unit set-normalized-secondary-angle
scripts/repo-python scripts/compare-linked-function.py --unit offset-normalized-secondary-angle
scripts/repo-python scripts/test-secondary-angle-values.py
```
