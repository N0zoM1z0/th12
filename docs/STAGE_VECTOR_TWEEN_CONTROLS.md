# Independent Stage vector tween controls

Seven previously unlisted straight-line functions agree with the existing
StageVectorTween layout: four consecutive 12-byte vectors, followed by the
timer and signed duration/mode at +44h/+48h. All seven extents terminate
in RET with adjacent INT3. Mapped executable E8/E9 and raw whole-image
absolute scans found no entry/interior references. Original standalone
callers, nominal declarations and provenance remain unverified. These
are independent controls, not speculative replacements of inline sites.

| Native entry | Operation | Cold candidate/native | Result |
| --- | --- | --- | --- |
| 00405C80 | Get duration | 4/4 | Exact |
| 00406210 | Set second control vector | 18/18 | Exact |
| 00406230 | Set first control vector | 18/18 | Exact |
| 00406380 | Set target vector | 18/18 | Exact |
| 004063A0 | Set initial vector | 17/17 | Exact |
| 004063C0 | Set mode | 4/4 | Exact |
| 004063D0 | Set duration | 4/4 | Nonexact; one ModRM byte |

Six complete pinned VC9 primary PDB contributions replay with zero
differences and no linked fields. The natural duration setter selects
ECX receiver and EAX value instead of the native reverse assignment.
An independent diagnostic that reads duration after the write does not
change this allocation or any other owner, so the original verified
cold probe remains selected. No artificial register declarations or
padding are used.

The real VC9 CRT fixture checks all sixteen vector source/destination
member pairs and sixteen independent external copies, raw signed-zero,
NaN, infinity and subnormal payloads, thirty-six signed duration/mode
pairs, adjacent guards, and full unchanged storage. It is a source
behavior fixture, not original-game execution.

```sh
scripts/repo-python scripts/build-match-unit.py --unit set-stage-vector-tween-initial --unit set-stage-vector-tween-target --unit set-stage-vector-tween-control1 --unit set-stage-vector-tween-control2 --unit set-stage-vector-tween-mode --unit set-stage-vector-tween-duration --unit get-stage-vector-tween-duration
scripts/repo-python scripts/compare-linked-function.py --unit set-stage-vector-tween-initial
scripts/repo-python scripts/test-stage-vector-tween-controls.py
```
