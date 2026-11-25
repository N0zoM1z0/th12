#include "AnimationDrawingViews.hpp"
#include "MainRuntime.hpp"
#include <d3d9.h>

void __stdcall ApplyAnimationVmDrawState(RenderBatchView *renderer, AnimationVmView *vm)
{
    AnimationDrawRendererView *state = reinterpret_cast<AnimationDrawRendererView *>(renderer);
    AnimationDrawVmView *self = reinterpret_cast<AnimationDrawVmView *>(vm);
    if (state->blend != ((self->flags >> 5) & 7))
    {
        FlushRenderBatch(renderer);
        unsigned char blend = static_cast<unsigned char>((self->flags >> 5) & 7);
        state->blend = blend;
        switch (blend)
        {
        case 0:
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            break;
        case 1:
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
            break;
        case 2:
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ONE);
            break;
        case 3:
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
            break;
        case 4:
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_INVDESTCOLOR);
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            break;
        case 6:
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_INVSRCCOLOR);
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
            break;
        case 5:
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_DESTCOLOR);
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
            break;
        }
    }
    if (state->pointFilter != ((self->flags2 >> 1) & 1))
    {
        FlushRenderBatch(renderer);
        unsigned char pointFilter = static_cast<unsigned char>((self->flags2 >> 1) & 1);
        state->pointFilter = pointFilter;
        if (!pointFilter)
        {
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        }
        else
        {
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_POINT);
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_POINT);
        }
    }
    ++state->applications;
}

int __stdcall AppendRenderQuad(RenderBatchView *renderer, const RenderVertex *quad)
{
    renderer->nextVertex[0] = quad[0];
    renderer->nextVertex[1] = quad[1];
    renderer->nextVertex[2] = quad[2];
    renderer->nextVertex[3] = quad[1];
    renderer->nextVertex[4] = quad[2];
    renderer->nextVertex[5] = quad[3];
    renderer->nextVertex += 6;
    ++renderer->quadCount;
    return 0;
}
