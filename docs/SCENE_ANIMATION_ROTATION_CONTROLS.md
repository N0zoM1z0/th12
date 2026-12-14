# Independent scene animation rotation controls

The complete native entries 004620E0, 00462100 and 00462120 write the
X, Y and Z rotation lanes of the existing SceneAnimationVmView at
+24h, +28h and +2Ch and set bit 2 of the flags at +47Ch. Each entry
uses an EAX receiver, one stacked float and RET4. All three have
adjacent INT3 boundaries. Mapped executable E8/E9 and raw whole-image
absolute scans found no entry/interior references. Original callers,
nominal names and provenance remain unknown. The later three duplicate
bodies at 00462140/60/80 are not claimed as separate source owners.

The selected pinned VC9 cold graph retains independent complete
primary PE/MAP/PDB owners for each axis. All three match all 17
bytes, with no linked fields and zero differences. No artificial
register binding, padding or assembly is introduced.

The real VC9 CRT fixture checks all three axes, nine floating payloads
(including signed zero, quiet NaNs, infinities and subnormal), five
unrelated flag patterns and unchanged bytes throughout the VM and
adjacent guards (135 examples). This is source behavior evidence,
not original-game runtime equivalence.

```sh
scripts/repo-python scripts/build-match-unit.py --unit set-scene-animation-rotation-x --unit set-scene-animation-rotation-y --unit set-scene-animation-rotation-z
scripts/repo-python scripts/compare-linked-function.py --unit set-scene-animation-rotation-x
scripts/repo-python scripts/test-scene-animation-rotation-controls.py
```
