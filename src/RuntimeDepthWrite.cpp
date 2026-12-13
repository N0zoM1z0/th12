#include "RuntimeDepthWrite.hpp"
#include "RenderBatch.hpp"

HRESULT __stdcall EnableRuntimeDepthWrite(MainRuntimeView *self)
{
    RuntimeDepthWriteView &runtime = *reinterpret_cast<RuntimeDepthWriteView *>(self);
    if (runtime.depthWriteEnabled != 1)
    {
        FlushRenderBatch(g_RenderBatch);
        runtime.depthWriteEnabled = 1;
        return static_cast<IDirect3DDevice9 *>(self->d3dDevice)->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    }
    return 0;
}

HRESULT __stdcall DisableRuntimeDepthWrite(MainRuntimeView *self)
{
    RuntimeDepthWriteView &runtime = *reinterpret_cast<RuntimeDepthWriteView *>(self);
    if (runtime.depthWriteEnabled)
    {
        FlushRenderBatch(g_RenderBatch);
        runtime.depthWriteEnabled = 0;
        return static_cast<IDirect3DDevice9 *>(self->d3dDevice)->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    }
    return 0;
}

HRESULT __stdcall FlushAndSetRuntimeRenderState(MainRuntimeView *self,
    D3DRENDERSTATETYPE state, DWORD value)
{
    FlushRenderBatch(g_RenderBatch);
    return static_cast<IDirect3DDevice9 *>(self->d3dDevice)->SetRenderState(state, value);
}
