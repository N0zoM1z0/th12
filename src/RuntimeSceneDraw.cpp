#include "RuntimeSceneDraw.hpp"
#include "RuntimeSurfaceCapture.hpp"
#include "SceneRendererConstruction.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "DeviceInitialization.hpp"

namespace
{
struct RuntimeClearRectangle
{
    unsigned char unknown000[0x500];
    LONG x, y, width, height;
};
typedef char RuntimeClearRectangleLayout[(offsetof(RuntimeClearRectangle,x)==0x500)?1:-1];
__forceinline RuntimeSurfaceCaptureView &Surfaces()
{ return *reinterpret_cast<RuntimeSurfaceCaptureView *>(&g_MainRuntime); }
__forceinline unsigned int ClearColor()
{ return reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->clearColor; }
__forceinline IDirect3DDevice9 *Device()
{ return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice); }
__forceinline void ClearRuntimeRegion()
{
    RuntimeClearRectangle &bounds = *reinterpret_cast<RuntimeClearRectangle *>(&g_MainRuntime);
    D3DRECT rect;
    rect.x1 = bounds.x;
    rect.y1 = bounds.y;
    rect.x2 = bounds.x + bounds.width;
    rect.y2 = bounds.y + bounds.height;
    Device()->Clear(1, &rect, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, ClearColor(), 1.0f, 0);
}
}

int __fastcall PrepareRuntimeSceneDraw(void *context)
{
    MainRuntimeView *self = static_cast<MainRuntimeView *>(context);
    if (Surfaces().primarySurface)
    {
        Device()->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0xffffffffu, 1.0f, 0);
        Device()->SetRenderTarget(0, Surfaces().primarySurface);
        ClearRuntimeRegion();
    }
    else
        Device()->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, ClearColor(), 1.0f, 0);
    RenderBatchView *batch = g_RenderBatch;
    SceneRendererView *renderer = reinterpret_cast<SceneRendererView *>(batch);
    batch->cameraOffsetY = 0.0f;
    batch->cameraOffsetX = 0.0f;
    renderer->unknown4b5648 = 0;
    renderer->texture = 0;
    renderer->tintEnabled = 0;
    renderer->unknown4b5641 = 0xff;
    renderer->blend = 7;
    renderer->unknown4b5643 = 0xff;
    renderer->unknown4b5644 = 0xff;
    renderer->tint = 0x80808080;
    renderer->pointFilter = 0xff;
    renderer->textureStageMode = 0xff;
    renderer->geometry = 0xff;
    StageRuntimeView &runtime = StageRuntime(self);
    runtime.activeCamera = &runtime.cameras[1].view;
    ApplyStagePerspectiveCamera(&runtime.cameras[1]);
    static_cast<IDirect3DDevice9 *>(self->d3dDevice)->SetViewport(&runtime.activeCamera->viewport);
    runtime.activeCameraIndex = 1;
    return 1;
}

int __fastcall SelectSecondaryRuntimeTarget(void *)
{
    if (Surfaces().primarySurface)
    {
        FlushRenderBatch(g_RenderBatch);
        Device()->SetRenderTarget(0, Surfaces().secondarySurface);
        ClearRuntimeRegion();
    }
    return 1;
}

int __fastcall SelectPrimaryRuntimeTarget(void *)
{
    if (Surfaces().primarySurface)
    {
        FlushRenderBatch(g_RenderBatch);
        Device()->SetRenderTarget(0, Surfaces().primarySurface);
        ClearRuntimeRegion();
    }
    return 1;
}

int __fastcall RestoreRuntimeBackBuffer(void *)
{
    if (Surfaces().primarySurface)
    {
        FlushRenderBatch(g_RenderBatch);
        Device()->SetRenderTarget(0, Surfaces().backBuffer);
        Device()->Clear(0, 0, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, ClearColor(), 1.0f, 0);
    }
    return 1;
}

int __fastcall DrawRuntimePrimaryComposite(void *)
{
    if (Surfaces().primarySurface)
    {
        Device()->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        DrawSceneAnimationVm(g_RenderBatch, Surfaces().primaryVm);
        DrawSceneAnimationLayer(g_RenderBatch, 28);
        FlushRenderBatch(g_RenderBatch);
        // This cell is used as an optional code pointer by the native draw owner.
        if (g_SessionTransitionValue0) reinterpret_cast<void (__cdecl *)()>(g_SessionTransitionValue0)();
    }
    return 1;
}

int __fastcall DrawRuntimeSecondaryComposite(void *)
{
    if (Surfaces().primarySurface)
    {
        Device()->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
        DrawSceneAnimationVm(g_RenderBatch, Surfaces().secondaryVm);
        DrawSceneAnimationLayer(g_RenderBatch, 29);
        FlushRenderBatch(g_RenderBatch);
        if (g_SessionTransitionValue1) reinterpret_cast<void (__cdecl *)()>(g_SessionTransitionValue1)();
    }
    return 1;
}

int __fastcall DrawRuntimeOverlayComposite(void *)
{
    if (Surfaces().primarySurface)
    {
        DrawSceneAnimationVm(g_RenderBatch, Surfaces().overlayVm);
        Surfaces().overlayVm->color = 0xffffffffu;
        FlushRenderBatch(g_RenderBatch);
    }
    return 1;
}

int __fastcall FinishRuntimeSceneDraw(void *)
{
    FlushRenderBatch(g_RenderBatch);
    StageRuntime(&g_MainRuntime).cameras[0].view.offsetX = 0.0f;
    StageRuntime(&g_MainRuntime).cameras[0].view.offsetY = 0.0f;
    return 1;
}
