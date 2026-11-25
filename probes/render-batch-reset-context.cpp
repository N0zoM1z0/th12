void __cdecl ResetRenderBatchBuffers();

extern "C" void __stdcall RenderBatchResetProbe()
{
    ResetRenderBatchBuffers();
}
