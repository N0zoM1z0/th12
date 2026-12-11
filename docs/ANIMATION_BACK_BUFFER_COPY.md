# Animation back-buffer copy queue

Complete reviewed owners4609D0/313 and44F4B0/48 are supplied in
AnimationBackBufferCopy.cpp. The four 28h records at the start of the
renderer are file index, texture index, source x/y/width/height and
destination x/y/width/height. The flush captures the renderer and walks all
four slots; nonnegative file indices call the real copy owner and are
then reset to -1 even when the copy exits early.

The copy tests the actual texture pointer through renderer file slots
4B50C0h and document texture records120h (stride14h). Flush the actual
render batch, acquire back buffer0 and texture surface0, construct both
RECTs, and use D3DXLoadSurfaceFromSurface with filter2 and zero color key.
On exact D3D_OK mark the destination texture dirty, reloading its document
and texture index. Release the acquired destination and source in order;
if the texture acquisition fails release only the source, and if back
buffer acquisition fails release neither. Preserve the observed exact
HRESULT-zero conditions and unchecked file/texture indices.

Selected cold contributions are289/native313 and58/native48. All3/2
external fields bind to the actual render batch, device and D3DX/copy
symbols. Strict extent rejects both. The copy has the native ECX renderer,
EAX request and identical rectangle calculation, but shares its surface
release epilogue and schedules the texture reloads differently. The flush
retains the native loop and both arguments, with an extra 8-byte stack
alignment prologue/epilogue. Nested success and /EHs trials did not improve;
/Os changed the flush to39 bytes and a different private ABI, discarded.
No original runtime claim or executable closure; the D3DX diagnostic
anchor is not a live graphics API. No assembly or artificial padding.
