#include "RuntimeFog.hpp"
#include "RenderBatch.hpp"

extern "C" HRESULT __stdcall RuntimeFogProbe(MainRuntimeView *first,
    MainRuntimeView *second, RenderBatchView *batch)
{
    FlushRenderBatch(batch);
    HRESULT result = DisableRuntimeFog(first);
    result |= DisableRuntimeFog(second);
    FlushRenderBatch(batch);
    return result;
}
