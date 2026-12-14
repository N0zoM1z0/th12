# Independent secondary motion accessors

Three previously unlisted straight-line owners are consistent with the
established physical 34h SecondaryMotionView: velocity at +0Ch, speed
at +18h, and angle at +1Ch. The 00408980 body is byte-identical to the
independently emitted velocity setter at 00408670, not a new alias in
the executable. All three extents end in RET and have adjacent INT3.
Mapped executable E8/E9 and raw whole-image absolute scans found no
entry/interior reference candidates. The original nominal declarations,
standalone callers and provenance remain unverified.

| Native entry | Operation | Cold candidate/native | Result |
| --- | --- | --- | --- |
| 00408790 | Load speed | 4/4 | Exact |
| 004087A0 | Return live angle address | 4/4 | Exact |
| 00408980 | Copy velocity vector | 18/18 | Exact |

The selected pinned VC9 /GL producer uses a real pointer-return,
float-return consumer and independent vector input. All three complete
primary PDB contributions replay with zero differences and no linked
fields. No register declarations, artificial padding or assembly.

The real VC9 CRT fixture covers nine float payloads including signed
zero, subnormal, infinities and quiet NaNs; pointer identity and mutation
through the returned angle address; external vector, self-alias and
position-to-velocity copies; and full motion record/adjacent guard
preservation. This is source behavior evidence, not original-game
execution.

```sh
scripts/repo-python scripts/build-match-unit.py --unit get-secondary-motion-speed --unit get-secondary-motion-angle-address --unit copy-secondary-motion-velocity
scripts/repo-python scripts/compare-linked-function.py --unit get-secondary-motion-speed
scripts/repo-python scripts/compare-linked-function.py --unit get-secondary-motion-angle-address
scripts/repo-python scripts/compare-linked-function.py --unit copy-secondary-motion-velocity
scripts/repo-python scripts/test-secondary-motion-access.py
```
