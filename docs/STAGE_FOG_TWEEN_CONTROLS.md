# Independent Stage fog tween controls

Four previously unlisted independent native entries operate on the
existing StageFogTween layout. Its duration and mode are signed fields
at +84h and +88h, independently established by the larger fog step
and easing-factor owners. The complete straight-line extents end in
RET with adjacent INT3 bytes. Full mapped executable E8/E9 and raw
whole-image absolute scans found no external entry/interior reference
candidates; original standalone callers and nominal declarations remain
unknown. No existing inline site is replaced by an unsupported call.

| Address | Operation | Cold candidate/native | Result |
| --- | --- | --- | --- |
| 00405F80 | Set fog tween mode | 7/7 | Exact |
| 00405FC0 | Set fog tween duration | 7/7 | Nonexact (one byte) |
| 00406010 | Get fog tween duration | 7/7 | Exact |
| 00406080 | Clear fog tween duration | 11/11 | Exact |

The dynamic producer keeps the real StageFogTween pointer and signed
value inputs. Three complete primary PDB contributions replay with
zero differences and no linked fields. The duration setter still uses
ECX for the tween and EAX for the value, exchanged relative to native;
strict comparison rejects the one ModRM difference. A combined natural
mode/duration call path did not change that allocation and is not
selected. No register declaration, dummy argument, or padding is used.

The real VC9 CRT fixture checks all 36 pairs of signed minimum, -1,
zero, one, seven and signed maximum. It verifies the four operations,
idempotent clearing, and every other byte in the full fog tween.
This is source protocol evidence, not original-game runtime equivalence.

```bash
scripts/repo-python scripts/build-match-unit.py --unit set-stage-fog-tween-mode
scripts/repo-python scripts/compare-linked-function.py --unit set-stage-fog-tween-mode
scripts/repo-python scripts/compare-linked-function.py --unit set-stage-fog-tween-duration
scripts/repo-python scripts/compare-linked-function.py --unit get-stage-fog-tween-duration
scripts/repo-python scripts/compare-linked-function.py --unit clear-stage-fog-tween-duration
scripts/repo-python scripts/test-stage-fog-tween-controls.py
```
