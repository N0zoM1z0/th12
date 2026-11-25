#include "DeviceInitialization.hpp"
#include "RenderBatch.hpp"

extern "C" void __stdcall DeviceRenderProbe(RenderBatchView *batch)
{
    FlushRenderBatch(batch);
    ResetMainViewport();
    PrimeDeviceBackBuffers();
    FlushRenderBatch(batch);
}
