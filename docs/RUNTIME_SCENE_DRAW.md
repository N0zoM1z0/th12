# Runtime scene draw callbacks

The eight actual draw callbacks registered by42F8C0 now have natural
C++ bodies in RuntimeSceneDraw.cpp. Six formerly untracked entry extents
were reviewed against the complete decoded returns, adjacent padding
or immediate next entry, actual registration pointers and exterior
interior direct/absolute references. The raw interior match for42F0B0
at file10A6 is an unaligned byte window spanning instructions, not a
pointer operand. Original nominal identity and authorship remain open.

The initial draw owner clears the entire buffer white when the primary
surface exists, selects the primary target, and clears the real runtime
region at500h with the runtime clear color; otherwise clear the entire
buffer directly. Reset the actual cached renderer state/offsets and
tint, select camera1 and apply its perspective/view/viewport. The two
region-target callbacks flush the actual batch, select secondary or
primary surface, and clear the original rectangle and depth. The back
buffer callback flushes, selects the back buffer and clears the whole
area. The two composites set blend operation ADD, draw the respective
VM and layer28/29, flush, and call the optional native code pointer
(if nonzero) from the existing transition cell. Overlay draws its VM,
then restores its color to all ones and flushes. Finish flushes and
clears camera0 offsets. All return1, retain the actual primary-surface
gate and unchecked COM results.

| Owner | Native/cold bytes | Result |
| --- | ---: | --- |
| PrepareRuntimeSceneDraw | 321/317 | Extent rejection |
| SelectSecondaryRuntimeTarget | 141/141 | Exact, 11 fields |
| SelectPrimaryRuntimeTarget | 141/141 | Exact, 11 fields |
| RestoreRuntimeBackBuffer | 90/90 | Exact, 7 fields |
| FinishRuntimeSceneDraw | 33/33 | Exact, 4 fields |
| DrawRuntimePrimaryComposite | 96/94 | Extent rejection |
| DrawRuntimeSecondaryComposite | 96/94 | Extent rejection |
| DrawRuntimeOverlayComposite | 60/59 | Extent rejection |

A shared fresh selected cold graph retains real render-batch flush, VM
drawing, layer drawing and camera perspective providers. The four exact
callbacks pass strict complete extent and external field comparisons.
The other callbacks are not credited as exact. Deeper diagnostic anchors
are not runnable graphics services. No live D3D or original-game runtime
claim; no assembly or artificial padding.
