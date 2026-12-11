# Runtime scene drawing callbacks

Eight complete callback owners registered by actual initializer42F8C0
are recovered in RuntimeSceneDraw.cpp. Six were missing from the reviewed
function inventory. Native extents and complete decoded returns, actual
registration pointers, neighboring boundary bytes and raw interior
references were checked. For42F0B0 the single raw interior value42F0C1
at file offset10A6 is an overlapping instruction encoding (81 C1 F0 42
00 00), not a pointer operand. The remaining newly bounded bodies have
no raw interior reference. Adjacent96-byte composites abut at RET/next
prologue; actual separate callback addresses prove those boundaries.
Original nominal declaration and authorship remain open.

Preparation clears the original render target/rectangle when an
offscreen primary surface exists, otherwise clears the back buffer.
Reset the actual renderer camera offsets, state sentinels and tint,
select camera1 on the real context, apply its perspective camera and
viewport. The two target selectors guard on primary surface, flush
the actual render batch, set the secondary/primary target and clear
the observed rectangle. Back-buffer restore performs a full clear.
Primary and secondary composites configure blend-op ADD, draw the
actual embedded VM, draw layers28/29, flush, and call the optional
transition code pointer if nonzero. Overlay draws, restores VM color
FFFFFFFFh and flushes. Finish flushes and zeros camera0 offsets. All
callbacks return1. Native unchecked COM and callback behavior retained.

| Owner | Native/cold bytes | Fields | Result |
| --- | ---: | ---: | --- |
| PrepareRuntimeSceneDraw | 321/317 | 13 | Nonexact (307 positions) |
| SelectSecondaryRuntimeTarget | 141/141 | 11 | Exact |
| SelectPrimaryRuntimeTarget | 141/141 | 11 | Exact |
| RestoreRuntimeBackBuffer | 90/90 | 7 | Exact |
| FinishRuntimeSceneDraw | 33/33 | 4 | Exact |
| DrawRuntimePrimaryComposite | 96/94 | 10 | Nonexact (69 positions) |
| DrawRuntimeSecondaryComposite | 96/94 | 10 | Nonexact (69 positions) |
| DrawRuntimeOverlayComposite | 60/59 | 7 | Nonexact (35 positions) |

The single selected cold graph contains actual batch flush, VM draw,
layer drawing and perspective camera providers. All73 candidate fields
role-bind against73 native fields. The four exact callbacks pass the
strict complete PE/MAP/PDB extent and every linked field; others reject
extent. No live D3D or original game execution; deeper diagnostic anchors
are not runnable providers. No assembly or artificial padding.
