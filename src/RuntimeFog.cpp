#include "RuntimeFog.hpp"
#include "RenderBatch.hpp"
#include <d3d9.h>
#include <stddef.h>

struct RuntimeFogView
{
    unsigned char unknown000[0x990];
    int fogEnabled;
};
typedef char RuntimeFogFlagOffset[(offsetof(RuntimeFogView, fogEnabled) == 0x990) ? 1 : -1];

HRESULT __stdcall DisableRuntimeFog(MainRuntimeView *self)
{
    RuntimeFogView &runtime = *reinterpret_cast<RuntimeFogView *>(self);
    if (runtime.fogEnabled)
    {
        FlushRenderBatch(g_RenderBatch);
        runtime.fogEnabled = 0;
        return static_cast<IDirect3DDevice9 *>(self->d3dDevice)->SetRenderState(D3DRS_FOGENABLE, FALSE);
    }
    return 0;
}
