#include "RuntimeSurfaces.hpp"

void __cdecl ReleaseRuntimeSurfaces()
{
    RuntimeSurfaceOwnerView &runtime = *reinterpret_cast<RuntimeSurfaceOwnerView *>(&g_MainRuntime);
    if (runtime.primarySurface)
    {
        runtime.primarySurface->Release();
        runtime.primarySurface = 0;
    }
    if (runtime.secondarySurface)
    {
        runtime.secondarySurface->Release();
        runtime.secondarySurface = 0;
    }
    if (runtime.backBuffer)
    {
        runtime.backBuffer->Release();
        runtime.backBuffer = 0;
    }
    runtime.primarySurface = 0;
}
