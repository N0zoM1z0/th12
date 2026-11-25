#include "AnimationDrawingViews.hpp"
#include "Camera.hpp"
#include "MainRuntime.hpp"

// Real VC9 CRT current-mode integral rounding primitive. This candidate keeps
// ordinary CRT calls; native FRNDINT lowering remains an explicit frontier.
extern "C" double __cdecl _frnd(double value);

namespace
{
struct DrawCameraRuntimeView
{
    unsigned char unknown000[0x54c];
    CameraView *camera;
};
__forceinline CameraVector *Corner(int index)
{
    return reinterpret_cast<CameraVector *>(&g_AnimationQuad[index].x);
}
}

int AnimationVmDrawRendererView::DrawAnimationVm(AnimationVmView *vm, unsigned char flags)
{
    RenderBatchView *renderer = this;
    AnimationDrawVmView *self = reinterpret_cast<AnimationDrawVmView *>(vm);
    AnimationDrawRendererView *state = reinterpret_cast<AnimationDrawRendererView *>(renderer);
    g_AnimationQuad[0].x += renderer->cameraOffsetX;
    g_AnimationQuad[0].y = renderer->cameraOffsetY + g_AnimationQuad[0].y;
    g_AnimationQuad[1].x += renderer->cameraOffsetX;
    g_AnimationQuad[1].y = renderer->cameraOffsetY + g_AnimationQuad[1].y;
    g_AnimationQuad[2].x += renderer->cameraOffsetX;
    g_AnimationQuad[2].y = renderer->cameraOffsetY + g_AnimationQuad[2].y;
    g_AnimationQuad[3].x += renderer->cameraOffsetX;
    g_AnimationQuad[3].y = renderer->cameraOffsetY + g_AnimationQuad[3].y;
    if (flags & 1)
    {
        // _frnd is an attested existing CRT primitive, not a new approximation.
        float left = static_cast<float>(_frnd(g_AnimationQuad[0].x) - 0.5f);
        float right = static_cast<float>(_frnd(g_AnimationQuad[1].x) - 0.5f);
        float top = static_cast<float>(_frnd(g_AnimationQuad[0].y) - 0.5f);
        float bottom = static_cast<float>(_frnd(g_AnimationQuad[2].y) - 0.5f);
        g_AnimationQuad[2].y = g_AnimationQuad[3].y = bottom;
        g_AnimationQuad[0].y = g_AnimationQuad[1].y = top;
        g_AnimationQuad[1].x = g_AnimationQuad[3].x = right;
        g_AnimationQuad[0].x = g_AnimationQuad[2].x = left;
    }
    self->drawnCorners[0] = *Corner(0);
    self->drawnCorners[1] = *Corner(1);
    self->drawnCorners[2] = *Corner(2);
    self->drawnCorners[3] = *Corner(3);
    g_AnimationQuad[0].u = self->corners[0].u + self->offsetU;
    g_AnimationQuad[0].v = self->corners[0].v + self->offsetV;
    g_AnimationQuad[1].u = self->corners[1].u + self->offsetU;
    g_AnimationQuad[1].v = self->corners[1].v + self->offsetV;
    g_AnimationQuad[2].u = self->corners[2].u + self->offsetU;
    g_AnimationQuad[2].v = self->corners[2].v + self->offsetV;
    g_AnimationQuad[3].u = self->corners[3].u + self->offsetU;
    g_AnimationQuad[3].v = self->corners[3].v + self->offsetV;

    float maxX = g_AnimationQuad[1].x < g_AnimationQuad[0].x ? g_AnimationQuad[0].x : g_AnimationQuad[1].x;
    if (maxX < g_AnimationQuad[2].x) maxX = g_AnimationQuad[2].x;
    if (maxX < g_AnimationQuad[3].x) maxX = g_AnimationQuad[3].x;
    float maxY = g_AnimationQuad[1].y < g_AnimationQuad[0].y ? g_AnimationQuad[0].y : g_AnimationQuad[1].y;
    if (maxY < g_AnimationQuad[2].y) maxY = g_AnimationQuad[2].y;
    if (maxY < g_AnimationQuad[3].y) maxY = g_AnimationQuad[3].y;
    float minX = g_AnimationQuad[0].x < g_AnimationQuad[1].x ? g_AnimationQuad[0].x : g_AnimationQuad[1].x;
    if (g_AnimationQuad[2].x < minX) minX = g_AnimationQuad[2].x;
    if (g_AnimationQuad[3].x < minX) minX = g_AnimationQuad[3].x;
    float minY = g_AnimationQuad[0].y < g_AnimationQuad[1].y ? g_AnimationQuad[0].y : g_AnimationQuad[1].y;
    if (g_AnimationQuad[2].y < minY) minY = g_AnimationQuad[2].y;
    if (g_AnimationQuad[3].y < minY) minY = g_AnimationQuad[3].y;
    const D3DVIEWPORT9 &viewport =
        reinterpret_cast<DrawCameraRuntimeView *>(&g_MainRuntime)->camera->viewport;
    if (static_cast<float>(viewport.X) > maxX || static_cast<float>(viewport.Y) > maxY ||
        static_cast<float>(viewport.X + viewport.Width) < minX ||
        static_cast<float>(viewport.Y + viewport.Height) < minY)
        return 0;

    if (state->texture != self->sprite->texture)
    {
        state->texture = self->sprite->texture;
        FlushRenderBatch(renderer);
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTexture(0, state->texture->texture);
    }
    if (state->geometry != 1)
    {
        FlushRenderBatch(renderer);
        state->geometry = 1;
    }
    if (!(flags & 2))
    {
        AnimationQuadColor color;
        color.value = (self->flags & 0x10000) ? self->alternateColor.value : self->color.value;
        if (state->tintEnabled)
        {
            color.bytes.red = static_cast<unsigned char>(ScaleAnimationColorChannel(color.bytes.red, state->tint.bytes.red));
            color.bytes.green = static_cast<unsigned char>(ScaleAnimationColorChannel(color.bytes.green, state->tint.bytes.green));
            color.bytes.blue = static_cast<unsigned char>(ScaleAnimationColorChannel(color.bytes.blue, state->tint.bytes.blue));
            color.bytes.alpha = static_cast<unsigned char>(ScaleAnimationColorChannel(color.bytes.alpha, state->tint.bytes.alpha));
        }
        g_AnimationQuad[0].color = color.value;
        g_AnimationQuad[1].color = color.value;
        g_AnimationQuad[2].color = color.value;
        g_AnimationQuad[3].color = color.value;
    }
    ApplyAnimationVmDrawState(renderer, vm);
    AppendRenderQuad(renderer, g_AnimationQuad);
    return 0;
}

int __stdcall DrawUnrotatedAnimationVm(RenderBatchView *renderer, AnimationVmView *vm)
{
    BuildAnimationVmQuad(vm, Corner(0), Corner(1), Corner(2), Corner(3));
    return reinterpret_cast<AnimationVmDrawRendererView *>(renderer)->DrawAnimationVm(vm, 1);
}

int __stdcall DrawUnroundedAnimationVm(RenderBatchView *renderer, AnimationVmView *vm)
{
    BuildUnroundedAnimationVmQuad(vm, Corner(0), Corner(1), Corner(2), Corner(3));
    return reinterpret_cast<AnimationVmDrawRendererView *>(renderer)->DrawAnimationVm(vm, 0);
}
