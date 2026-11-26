# TH12 fogged animation drawing

Target: original Japanese TH12 1.00b, the pinned private executable.
TH11 `AnimationImmediateDraw.cpp`, `AnimationVmRendererOwner.cpp` and their
partial camera/fog/renderer views supply reference structure. The complete
TH12 owners, camera selection, field offsets, tint/color protocol, return
conventions and surrounding x87 instructions were independently reviewed.
Original class names, authorship and production TUs remain indeterminate.

| Address | Complete extent | Maintained owner | Native interface |
| --- | --- | --- | --- |
| `45B610` | 791 bytes | `DrawFoggedBillboardAnimationVm` | EDI renderer, ESI VM; EAX status; RET |
| `45BAC0` | 534 bytes | `DrawFoggedProjectedAnimationVm` | Stack renderer/VM; EAX submission status; RET8 |

Both complete contiguous extents have reachable instructions throughout, no
external interior entries and no inline tables. Following CC padding is
excluded. Their only reviewed game caller is the scene VM dispatcher; the
actual Stage layer caller is also rebuilt in the selected drawing graph.
Read-only Ghidra span reviews remain under `.analysis/projected-vm-draw/`;
current independent CFG/operand reviews are under `.analysis/fogged-vm-draw/`.

## Corrected conversion interpretation

The previous projected-drawing notes described the color FISTP operations as
current-mode rounding. That was incorrect: reviewing FISTP without the full
surrounding sequence omitted the deliberate change of rounding control.
Billboard has four and projected has three complete conversion sequences:
FNSTCW saves the original word, OR `0C00` sets both RC bits, FLDCW loads that
temporary word, FISTP truncates toward zero, and FLDCW restores the saved word.
The color-byte store can occur before the restore. The original incoming RC
does not select the integer rounding behavior of these conversions.

Natural VC9 casts directly to unsigned char generate the corresponding inline
save/chop/FISTP/restore protocol. Billboard's separate explicit casts of fog
channel floats to int use `__ftol2_sse`. The source preserves both conversion
stages and byte subtraction. Projected mixing instead subtracts the full fog
channel float before converting the product. No new rounding helper, inline
assembly or intermediate `_frnd`/double conversion is introduced.

This distinction is observable with ordinary fractional fog values. With base
RGB 60/40/20, fog RGB 45.75/25.5/5.75 and factor 0.75, billboard RGB becomes
49/29/9, while projected RGB becomes 50/30/10. Starting alpha 80 becomes 20 in
the billboard path and remains 80 in the projected path.

## Billboard color and rejection

The actual billboard builder runs first. Any nonzero result returns -1 without
fog-color writes or submission. After it succeeds, the active camera supplies
the float-rounded `fogStart - fogEnd` range and the distance eye. VM translation
is formed as float-rounded offset + position, then float-rounded extra offset
+ that sum. Delta XYZ and the squared-distance argument are rounded to float
before the existing exact square-root service. The resulting distance is
rounded to float again.

Bit `10000` selects alternate color. Renderer tint at `88ED4C`, enabled by
`88ED50`, scales and saturates red, green, blue and alpha in that order using
`min((channel * tint) >> 7, 255)`. This happens before fog threshold selection.
Distance ordered greater than the global fog start enters mixing; equality,
lower distance and unordered distance retain the selected tinted color.

Factor is float-rounded `(globalStart - distance) / capturedRange`. Ordered
factor >= 1 rejects with -1, leaving the old quad colors but retaining geometry
already produced by the builder. A partial factor mixes RGB toward the
int-truncated global fog channels and converts `alpha * (1-factor)` to a byte.
The first quad color receives its byte writes, then its word is copied to the
remaining three vertices. Flags 2 are passed to the real drawing interface and
its status is returned. This owner does not restore RHW after submission.

## Projected vertex colors

The actual `PrepareProjectedAnimationVmTransform` runs before range/color
capture. It writes the renderer world matrix at `4B5140`; it does not populate
the screen quad. Four 20-byte local XYZ/UV records at `4B5650` are transformed
through that live world matrix with D3DXVec3Transform into four 16-byte outputs.
Distance uses XYZ without dividing by W. The distance eye is the first runtime
camera's position at global runtime +204, independently of the active camera
used for the captured range. Deltas and squared distance are rounded to float.

Each transform call precedes fresh global eye/fog reads. Base/alternate color
is captured once after transform preparation; later VM color/flag changes do
not replace that captured value. No renderer tint is applied in this owner.
Below/equal/unordered distance writes the captured base color. Partial fog
mixes RGB using fractional global channels and retains captured alpha. Full
fog reads the *current* active camera's packed color and overwrites its alpha
with captured alpha, independently of the earlier captured range.

Only quad colors are produced by this owner; XYZ/UV/RHW remain available from
the preceding pipeline until submission. The drawing interface receives flags
2. Its status is preserved while all four RHWs are reset to one afterward,
including when submission reports failure. Fixed ADD offsets `4B5650` at
`45BB0E` and `4B5140` at `45BB18` remain byte-compared receiver offsets, not
image-pointer bindings. The native color-pointer loop sentinel `4D486B` is a
reviewed quad-relative pointer and retains its full addend.

## Verification scope

`scripts/repo-python scripts/test-fogged-vm-drawing.py` builds the actual two
fog owners, billboard geometry, projected matrix preparation and square root
with real VC9 i386 CRT. D3DX and final submission are explicit controlled
services. Cases cover fractional channels, color selection, tint saturation,
alpha, full-fog/geometry rejection, nonzero extra offset, distance NaN fallback,
separate camera eyes, captured range/color versus live eye/full-fog camera,
post-preparation color changes, unchanged projected quad attributes, ignored W,
submission status and different RHW cleanup. Four incoming x87 RC modes check
truncation and restoration. Original D3DX numerics, unmasked FP exceptions,
out-of-range conversions and original-game runtime equivalence remain open.

The two new owners, actual dispatcher/strip/fan/position context and actual
Stage layer are selected for complete cold native comparison. Other canonical
producer contexts are unchanged; no unrelated historical cohort is replayed.
Normal square-root and angle support TUs keep their actual stack interfaces.
Superseded snapshots were pruned for handoff; source/recipe history is in Git.
Current reports and configured producer families remain local; see
[artifact retention](RE_ARTIFACTS.md).
Diagnostic address-anchor images are never executed.

## Complete cold results

Both new primary owners and all five selected existing owners have current
cold PE/MAP/PDB families and source/tool/producer receipts. Every candidate
field inventory is complete. No new exact credit is added.

| Owner | Candidate / native bytes | Candidate fields | Strict result |
| --- | --- | --- | --- |
| Fogged billboard | 794 / 791 | 20 | Complete-size rejection |
| Fogged projected | 548 / 534 | 19 | Complete-size rejection |
| Existing strip | 309 / 294 | 11 | Complete-size rejection |
| Existing fan | 246 / 246 | 10 | Exact retained, zero differences |
| Dispatcher | 1396 / 1264 | 57 | Complete-size rejection |
| Position | 91 / 115 | 0 | Complete-size rejection |
| Stage layer | 724 / 728 | 29 | Complete-size rejection |

The owned-source driver passes under real VC9 i386 CRT, including all four
incoming RC modes and control restoration. The early normal-COFF probes had
four/eight/four FISTP/FLDCW/FNSTCW operations for billboard and three/six/three
for projected, consistent with the independently reviewed native conversion
structure. Equal operation counts alone grant no byte-match credit. Current
full reports and the frozen ownership/field summary remain in the private
analysis directory.
