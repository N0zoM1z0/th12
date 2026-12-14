# Independent three-dimensional vector operations

Six previously unlisted entries have natural C++ source using the existing
CameraVector layout. Each complete straight-line body ends in RET or RET n,
with adjacent INT3 on both sides. Mapped executable E8/E9 and whole-image
absolute reference scans found no entry or interior reference candidates.
Original standalone callers, nominal declarations and origin are unverified.
No unsupported call is introduced into the game's other owners.

| Native entry | Operation | Complete candidate/native | Result |
| --- | --- | --- | --- |
| 00406460 | Divide by a once-rounded reciprocal | 43/43 | Exact |
| 00406490 | Squared XYZ length with final float rounding | 33/33 | Exact |
| 004064C0 | Add XYZ into an output vector | 25/25 | Nonexact, six operand register bytes |
| 004066E0 | Assign three stacked float components | 23/23 | Exact |
| 00406760 | Accumulate another vector into the receiver | 25/25 | Nonexact, two operand register bytes |
| 00406780 | Scale the receiver in place | 31/31 | Exact |

The pinned VC9 primary producer owns all six complete extents in its PDB.
The four exact owners replay without linked fields or differences. For add,
the selected caller graph uses the opposite memory operand registers for
all three sums; the first accumulate sum likewise swaps its input loads.
Commuting the source expressions did not change these discrepancies, so
keep the straightforward source and do not mark either addition exact.
Division intentionally computes a single-precision reciprocal before the
three multiplications rather than dividing the three coordinates separately.
Squared length retains the wide products and sum before its rounded return.

The real VC9 CRT fixture covers source/destination aliasing, both add inputs,
in-place accumulation including self-alias, reciprocal rounding, signed zero,
component stores, guard words, source preservation, and squared-length
rounding. This is source behavior evidence, not target-runtime equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit add-camera-vectors
scripts/repo-python scripts/compare-linked-function.py --unit divide-camera-vector
scripts/repo-python scripts/test-camera-vector-operations.py
```
