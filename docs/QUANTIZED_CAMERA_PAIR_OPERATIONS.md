# Independent quantized coordinate pair operations

Six previously unlisted complete native owners at 00439470 through
00439542 implement operations on a two-integer coordinate projection.
Each extent ends in RET and has adjacent INT3 boundaries. Mapped
executable E8/E9 and whole-image absolute scans found no established
entry or interior references. The original nominal class and standalone
callers remain unverified. Reuse the known two-integer coordinate layout
without introducing speculative calls into other owners.

| Entry | Operation | Candidate / native bytes | Result |
| --- | --- | ---: | --- |
| 00439470 | Convert XY at 1/128, publish zero Z | 26/26 | Exact |
| 00439490 | Accumulate the offset, publish the updated pair | 23/23 | Six differing register/scheduling bytes |
| 004394B0 | Normalize the nonzero-pair predicate | 20/20 | Exact |
| 004394D0 | Subtract two coordinate pairs | 16/18 | Nonexact |
| 004394F0 | Multiply both components by an integer | 17/19 | Nonexact |
| 00439510 | Signed division of both components by 100 | 49/51 | Nonexact |

The cold VC9 linked producer binds the conversion's actual double
constant (1/128 at 004A3D40), and the predicate has no linked fields.
Both independently pass strict complete-owner comparison with zero
differences. The remaining four are complete natural C++ owners, not
accepted Exact entries. Returning the published output pointer restores
the inferred native result contract and the accumulation's private
register inputs; explicitly capture both updated components before
publishing the result. The subtract and multiply use unsigned arithmetic
to express native modulo-2^32 operations without signed overflow UB.
The divide captures both inputs before publishing either result, and
uses signed division truncating toward zero. The compiler's remaining
register allocation and instruction schedules differ from the native
bodies. No forced register declaration, assembly or padding is used.

The separate real VC9 CRT fixture passes 486 combinations of input pairs
and multipliers, including both signed integer extremes, values around
the truncation boundary, conversion rounding, zero Z, guard words and
input/output alias cases. It is bounded source-semantic evidence, not
original-game runtime equivalence.

```sh
scripts/repo-python scripts/build-match-unit.py --unit convert-quantized-camera-pair
scripts/repo-python scripts/compare-linked-function.py --unit convert-quantized-camera-pair
scripts/repo-python scripts/compare-linked-function.py --unit is-quantized-camera-pair-nonzero
scripts/repo-python scripts/test-quantized-camera-pair-operations.py
```
