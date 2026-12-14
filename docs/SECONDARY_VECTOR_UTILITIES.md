# Independent raw vector copy and absolute float owners

Two previously unlisted standalone owners have natural C++ source using
the existing CameraVector layout and the standard floating absolute-value
operation. Their complete straight-line native extents end in RET between
INT3 bytes. Mapped executable E8/E9 and whole-image raw absolute scans
found no external entry/interior reference candidates. Original standalone
callers, nominal declarations and provenance remain indeterminate. No
existing inline site is replaced by an unsupported call.

| Entry | Physical operation | Cold candidate/native | Result |
| --- | --- | --- | --- |
| 00408610 | Copy three raw vector words | 17/17 | Exact |
| 00408770 | Rounded float absolute value | 17/17 | Exact |

The ordinary aggregate assignment preserves all three component payloads
without floating conversion. The native absolute owner computes FABS,
stores the rounded value in its incoming float slot and reloads it before
returning. A natural assignment to the float parameter preserves that
boundary. Both complete primary PE/MAP/PDB contributions replay with zero
linked fields and zero differences. No assembly, register forcing or
padding is added.

The real VC9 CRT fixture checks raw negative zero, signaling-NaN and
infinity words, independent and self copy, neighboring guard words,
and nine absolute-value cases covering finite values, signed zero,
infinities, signed quiet NaNs and a subnormal. These are source behavior
examples, not target-runtime equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit copy-camera-vector
scripts/repo-python scripts/compare-linked-function.py --unit copy-camera-vector
scripts/repo-python scripts/compare-linked-function.py --unit absolute-secondary-float
scripts/repo-python scripts/test-secondary-vector-utilities.py
```
