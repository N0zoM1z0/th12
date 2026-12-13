#include "SceneRawPrimitiveDrawing.hpp"
#include "SceneRendererConstruction.hpp"
#include "MainRuntime.hpp"

namespace
{
__forceinline IDirect3DDevice9 *Device()
{
    return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
}

template<D3DPRIMITIVETYPE Primitive>
__forceinline int DrawDiffusePrimitive(RenderBatchView *renderer, AnimationVmView *vm,
    const SceneTransitionVertex *vertices, unsigned int count)
{
    SceneRendererView *state = reinterpret_cast<SceneRendererView *>(renderer);
    if (renderer->quadCount)
        FlushRenderBatch(renderer);
    if (state->geometry != 4)
    {
        Device()->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
        state->geometry = 4;
    }
    ApplyAnimationVmDrawState(renderer, vm);
    Device()->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    Device()->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    Device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
    Device()->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
    FlushRenderBatch(g_RenderBatch);
    Device()->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
    Device()->DrawPrimitiveUP(Primitive, count - 2, vertices, sizeof(SceneTransitionVertex));
    SceneRendererView *live = reinterpret_cast<SceneRendererView *>(g_RenderBatch);
    live->geometry = 0xff;
    live->unknown4b5641 = 0xff;
    live->blend = 7;
    live->unknown4b5643 = 0xff;
    Device()->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    Device()->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    Device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    Device()->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    return 0;
}
}

int __stdcall SubmitSceneAnimationQuad(RenderBatchView *renderer,
    AnimationVmView *vm, const RenderVertex *quad)
{
    AnimationDrawVmView *self = reinterpret_cast<AnimationDrawVmView *>(vm);
    if (!(self->flags & 1)) return -1;
    if (!(self->flags & 2)) return -1;
    if (!self->color.bytes.alpha) return -1;
    SceneRendererView *state = reinterpret_cast<SceneRendererView *>(renderer);
    if (state->texture != self->sprite->texture)
    {
        state->texture = self->sprite->texture;
        FlushRenderBatch(renderer);
        Device()->SetTexture(0, state->texture->texture);
    }
    if (state->geometry != 1)
    {
        FlushRenderBatch(renderer);
        state->geometry = 1;
    }
    ApplyAnimationVmDrawState(renderer, vm);
    AppendRenderQuad(renderer, quad);
    return 0;
}

int __stdcall DrawSceneDiffuseStrip(RenderBatchView *renderer,
    AnimationVmView *vm, const SceneTransitionVertex *vertices, unsigned int count)
{
    return DrawDiffusePrimitive<D3DPT_TRIANGLESTRIP>(renderer, vm, vertices, count);
}

int __stdcall DrawSceneDiffuseFan(RenderBatchView *renderer,
    AnimationVmView *vm, const SceneTransitionVertex *vertices, unsigned int count)
{
    return DrawDiffusePrimitive<D3DPT_TRIANGLEFAN>(renderer, vm, vertices, count);
}
