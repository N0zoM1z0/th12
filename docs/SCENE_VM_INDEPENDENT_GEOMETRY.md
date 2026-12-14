# Independent scene VM geometry owners

Three standalone leaf contributions are recovered from the native scene VM
helper region, using the existing physical VM, tween and animation document
layouts. No additional original callers or nominal source declarations are
asserted.

| Native address | Recovered operation | Extent |
| --- | --- | ---: |
| 00402380 | Return document sprite by index | 13 |
| 00402480 | Initialize matrix to identity | 52 |
| 004024D0 | Clear duration of the pair-width tween record | 8 |

The sprite pointer is at document +118h and the sprite stride is 48h.
The signed index is not clamped. The matrix uses the same natural
chained assignments as the existing VM Reset identity helper: zero
off-diagonal elements, then set the four diagonal elements to 1.
The tween uses the established 20h-value SceneVmTweenView layout;
only duration (+34h) is cleared, not timer, mode or stored values.
Identical neighboring +44h and +24h leaf bodies remain unmapped
because their precise original tween instantiations are not established.

The complete native extents (4, 19 and 2 instructions respectively) end
in RET and are immediately bounded by INT3. The raw DWORD and executable
E8/E9 scans found no exterior entry or interior references to these spans.
Origin is indeterminate.

One selected cold pinned VC9 /GL build with an independent ordinary C++
caller produces all three complete primary PE/MAP/PDB contributions;
all three strict comparisons have zero differing bytes and no linked
fields. No assembly, artificial padding or forced register declarations.

The real VC9 i386 CRT fixture verifies three matrix and three tween
memory patterns with guard preservation and seven sprite indexes around
an interior base with full document/sprite storage preservation. All
examples pass; no original-game execution or out-of-range access claim.

    scripts/repo-python scripts/build-match-unit.py --unit initialize-scene-vm-matrix --unit clear-scene-vm-pair-tween --unit get-scene-vm-document-sprite
    scripts/repo-python scripts/test-scene-vm-independent-geometry.py
