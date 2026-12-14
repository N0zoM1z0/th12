# Independent render batch cursor and vertex color operations

Three independently emitted complete entries operate on the established
render batch and scene animation VM layouts. The quad counter is at
+4B56A0h and the live vertex cursor at +8356A4h; a quad reserves six
28-byte vertices. The reservation returns the previous cursor, increments
the count, and advances the cursor. Its inverse decrements the unsigned
count and moves back six vertices. Neither operation clears the vertices,
touches the batch start, or performs a capacity check; the caller owns
those preconditions.

The color helper returns zero, skips all accesses for a nonpositive signed
count, and otherwise copies the live VM primary color (+3BCh) to the
color member (+10h) of each successive 28-byte vertex. No other vertex or
VM fields are changed. The recovered source retains the repeated live
color reads instead of introducing an unsupported cached color.

| Native entry | Operation | Cold candidate/native | Result |
| --- | --- | --- | --- |
| 0045A530 | Reserve six vertices and one quad | 25/25 | Exact |
| 0045A550 | Undo quad reservation | 17/17 | Exact |
| 0045C370 | Fill vertex colors | 36/36 | Exact |

All three complete native extents end in RET with adjacent INT3. Mapped
executable E8/E9 and whole-image absolute scans found no entry/interior
reference candidates. The standalone callers, original nominal
declarations and provenance remain unknown. No existing inline path is
replaced speculatively. The pinned VC9 cold linked graph reproduces the
three full primary PDB contributions with zero differing bytes and no
linked fields.

The actual VC9 CRT source fixture checks full renderer storage after
three reservations and their inverses for four cursor/count pairs
(including unsigned wrap and an end-of-array cursor), all 28 count/color
combinations including nonpositive counts, and unchanged surrounding
vertices and VM words. Nonpositive counts are also exercised with null
inputs. This is bounded source behavior evidence, not original-game
execution.

```sh
scripts/repo-python scripts/build-match-unit.py --unit reserve-render-quad --unit undo-render-quad-reservation --unit fill-scene-animation-vertex-colors
scripts/repo-python scripts/compare-linked-function.py --unit reserve-render-quad
scripts/repo-python scripts/compare-linked-function.py --unit undo-render-quad-reservation
scripts/repo-python scripts/compare-linked-function.py --unit fill-scene-animation-vertex-colors
scripts/repo-python scripts/test-render-batch-cursor.py
```
