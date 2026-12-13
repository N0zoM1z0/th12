#include "RuntimeDepthWrite.hpp"
#include "RenderBatch.hpp"

extern "C" HRESULT __stdcall RuntimeDepthWriteProbe(MainRuntimeView *first,
    MainRuntimeView *second, RenderBatchView *batch, D3DRENDERSTATETYPE state,
    DWORD value, int operation)
{
    FlushRenderBatch(batch);
    HRESULT result;
    if (operation == 0)
    {
        result = EnableRuntimeDepthWrite(first);
        result |= EnableRuntimeDepthWrite(second);
    }
    else if (operation == 1)
    {
        result = DisableRuntimeDepthWrite(first);
        result |= DisableRuntimeDepthWrite(second);
    }
    else
        result = FlushAndSetRuntimeRenderState(first, state, value);
    FlushRenderBatch(batch);
    return result;
}
