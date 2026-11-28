# Text pixel prerequisites for dispatcher start

The concrete path40E060 ->460800 ->4606B0 ->44E660/44E8E0 reaches these two
actual pixel owners. Reuse the existing TextSurface/resources; neither helper
constructs a new buffer or substitutes a GDI/upload service.

## Alpha inversion44DC20/165

[InvertTextSurfaceAlpha](../src/TextSurfacePixels.cpp) takes signed stack rows,
returns bool in AL, RET4. Multiply the existing signed pitch by rows. Native
format21 (A8R8G8B8) inverts each fourth byte at offset3; format26 (A4R4G4B4)
XORsF0h into each second byte at offset1. RGB stays unchanged in those formats.
Format25 (A1R5G5B5) toggles8000h for each word and clears the **entire** word when
the resulting alpha is zero. Its transparent RGB is lost, so two inversions are
not generally an identity. Other formats return false without modifying pixels.
Recognized formats return true even when the signed byte count selects no work.

Do not replace the native alpha protocol with a common four-channel NOT, change
pitch into width*pixelsize, clamp rows or preserve A1 transparent RGB. Native A1
uses an expanded read/modify/write sequence; its original nominal pixel/bitfield
declaration remains unknown. Natural source uses the observed bit operations.

## Transparent RGB fill44D8B0/872

[FillTextSurfaceTransparentColors](../src/TextSurfacePixels.cpp) takes unsigned
stack rows, always returns AL=true, RET4. Only formats21/26 perform work;25 and
other formats return true without filling. For each fully transparent pixel,
consider cardinal left/right/up/down neighbors with **any nonzero alpha**.
Average their unsigned channel sums, dividing only when count>1. No contributing
neighbor produces zero RGB. There is no diagonal filtering or alpha threshold.

For32-bit pixels, write the three byte means directly, retaining zero alpha.
For16-bit pixels, average each four-bit channel and **halve each resulting mean**
with a right shift before packing, preserving the alpha nibble. This half step
is absent from the32-bit path. In-place processing does not propagate newly
filled colors because their alpha remains zero.

The current pointer advances contiguously by one pixel through each width-sized
row; it is not reset by pitch at row boundaries. Vertical neighbor displacement
uses signed pitch/4 or pitch/2 with truncation toward zero. The bottom check uses
**full surface height**, not requested rows. A one-row call can therefore read
its next unprocessed row. Width/height comparisons are unsigned. Preserve these
native lifetimes and unchecked input protocol rather than inserting new bounds.

## Complete comparisons and boundaries

| Owner | Cold normal-COFF candidate/native | All candidate/native fields | Full differing positions |
| --- | --- | --- | --- |
| Alpha inversion | 149/165 | 3/3 | 147, including16 missing |
| Transparent RGB fill | 863/872 | 12/11 | 830, including9 missing |

All actual relocations bind canonical g_TextSurface at4B0D48 plus their encoded
member addends, with no masked fields or local offset relaxation. Both complete
candidate/native extents are compared, and missing bytes count as differences.
Strict comparison rejects their unequal sizes; neither enters matches.csv.
The native A1 read/modify/write versus simpler XOR, loop layout, register saves
and cached/reloaded field placement remain explicit codegen frontiers. Next
actual GDI producer context can constrain their original TU/inlining/type choices;
do not add inert instructions or force registers to fix a length.

The165-byte owner includes the three internal loop-alignment bytes at44DCAD;
Ghidra reports162 body addresses. Keep all165 in every comparison.

Both full entries/returns, adjacent owners, native GDI callers and existing
boundary/origin classifications were reviewed. Full raw executable E8/E9 and
unaligned pointer scans find no exterior interior candidate. Existing origin
remains indeterminate; this behavior is not original authorship evidence.

## Source examples and next consumers

The actual-source VC9 i386 real-CRT driver passes guarded32/16-bit buffers,
format-specific alpha bytes, lossy A1 transparency, reversible A4/32-bit
inversion, zero/negative selected alpha work and unsupported format results.
Transparent fill examples check all four neighbors, partial alpha participation,
integer truncation and the16-bit half step, no alpha propagation, untouched
opaque pixels, one-row reads from the next unprocessed row, no contributing
neighbors, unchanged guards/metadata and zero rows with null pixels.

These tests supply synthetic pixel input, not a replacement owned provider, and
link no diagnostic anchors. They do not prove original/reconstructed runtime,
GDI drawing/upload behavior, malformed-input safety or portability. The two
scoped source dependency gates pass; exact codegen and those consumers stay open.

```bash
scripts/repo-python scripts/build-match-unit.py --unit invert-text-surface-alpha --unit fill-text-surface-transparent-colors
scripts/repo-python scripts/compare-coff-function.py --unit invert-text-surface-alpha
scripts/repo-python scripts/compare-coff-function.py --unit fill-text-surface-transparent-colors
scripts/repo-python scripts/test-text-surface-pixels.py
```

The strict comparisons intentionally fail. Completed object/test families and
raw pixel reviews are removed after retaining source/recipes/findings. Pending
GDI/sprite/formatter/start hypotheses remain for the same dependency package.
Both [GDI owners44E660/631 and44E8E0/392](TEXT_SURFACE_RENDERING.md) now have
complete source and actual Win32/D3DX/COM examples, with independent nonexact
frontiers. Next4606B0/172,460800/225, then40E060/1400. A fake text service or null sprite does
not close the start gate. See [session/distortion contracts](SESSION_DISTORTION.md).
