# Independent secondary motion controls

Five previously unlisted independent native owners operate on the
existing 34h SecondaryMotionView physical layout. The field identities
are independently established by AdvanceSecondaryMotion and
ComposeSecondaryMotion. Each complete straight-line extent ends in
RET between adjacent INT3 bytes. Mapped executable E8/E9 and whole-image
raw absolute scans found no external entry or interior reference
candidates. Original standalone callers and nominal declarations remain
indeterminate. No existing inline site is replaced by an unsupported call.

| Entry | Physical operation | Cold candidate/native | Result |
| --- | --- | --- | --- |
| 00408630 | Set radial velocity at +24h | 10/10 | Exact |
| 00408640 | Set radius at +20h | 10/10 | Exact |
| 00408650 | Enable radial mode (flags bit 0) | 5/5 | Exact |
| 004088B0 | Set speed at +18h | 10/10 | Exact |
| 00408970 | Add float to radius at +20h | 13/13 | Exact |

The actual typed pointer and float inputs recover the native EAX
receiver and stack float argument in the dynamic LTCG context. Ordinary
assignments retain the x87 load/store boundary; radius addition retains
the single final rounding. Enabling radial mode preserves every other
flag bit. All five complete primary PE/MAP/PDB contributions replay
with zero linked fields and zero differences.

The real VC9 CRT fixture covers all three float setters with signed
zero, finite values, infinities and a quiet NaN, all 32 individual mode
bit patterns and repeated enable, and five radius increments including
two single-rounding boundary cases. Every other motion byte is compared.
This is source behavior evidence, not original-game runtime equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit set-secondary-motion-radial-velocity
scripts/repo-python scripts/compare-linked-function.py --unit set-secondary-motion-radial-velocity
scripts/repo-python scripts/compare-linked-function.py --unit set-secondary-motion-radius
scripts/repo-python scripts/compare-linked-function.py --unit enable-secondary-motion-radial-mode
scripts/repo-python scripts/compare-linked-function.py --unit set-secondary-motion-speed
scripts/repo-python scripts/compare-linked-function.py --unit add-secondary-motion-radius
scripts/repo-python scripts/test-secondary-motion-controls.py
```
