# Independent vector arithmetic owners

Two previously unlisted standalone entries have natural C++ source using
the existing three-float CameraVector and two-float SecondaryMotionPair
layouts. Each contiguous native extent ends in RET between INT3 bytes.
Mapped executable E8/E9 and whole-image raw absolute scans found no external
entry or interior reference candidates. Original standalone callers, nominal
declarations and provenance remain unknown. No existing inline site is
replaced by an unsupported call.

| Entry | Physical operation | Cold candidate/native | Result |
| --- | --- | --- | --- |
| 00406150 | Scale three components and return output pointer | 31/31 | Exact |
| 004065F0 | Rounded squared length of two components | 22/22 | Exact |

The scale owner writes each component in order, retains the input scale
through all three multiplications, and returns the destination in EAX.
The pair owner retains the wide x87 products and sum, then publishes and
reloads one float result. The ordinary local float return recovers the
rounding boundary. Both complete cold primary PE/MAP/PDB contributions
replay with zero fields and zero differences.

The real VC9 CRT fixture tests independent and aliased scale outputs,
pointer returns, positive and negative scale and signed zero, plus squared
lengths with positive/negative values and single-rounding discriminators
4097 squared plus one in both component orders. These are source behavior
examples, not target-runtime equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit scale-camera-vector
scripts/repo-python scripts/compare-linked-function.py --unit scale-camera-vector
scripts/repo-python scripts/compare-linked-function.py --unit secondary-motion-pair-length-squared
scripts/repo-python scripts/test-secondary-vector-arithmetic.py
```
