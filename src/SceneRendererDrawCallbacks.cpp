#include "SceneRendererConstruction.hpp"
#include "StageSceneDrawing.hpp"

namespace
{
__forceinline IDirect3DDevice9 *Device()
{ return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice); }
__forceinline void SelectCamera(int index)
{
    StageRuntimeView &runtime=StageRuntime(&g_MainRuntime);
    runtime.activeCamera=&runtime.cameras[index].view;
    ApplyCamera(&runtime.cameras[index].view);
    Device()->SetViewport(&runtime.activeCamera->viewport);
    runtime.activeCameraIndex=index;
}
}
#define DRAW_LAYER_CALLBACK(layer) \
int __fastcall SceneRendererDrawLayer##layer##Callback(void *context) \
{ return DrawSceneAnimationLayer(static_cast<RenderBatchView *>(context),layer); }

DRAW_LAYER_CALLBACK(0)
DRAW_LAYER_CALLBACK(1)
DRAW_LAYER_CALLBACK(2)
DRAW_LAYER_CALLBACK(3)
DRAW_LAYER_CALLBACK(5)
DRAW_LAYER_CALLBACK(6)
DRAW_LAYER_CALLBACK(7)
DRAW_LAYER_CALLBACK(8)
DRAW_LAYER_CALLBACK(9)
DRAW_LAYER_CALLBACK(10)
DRAW_LAYER_CALLBACK(11)
DRAW_LAYER_CALLBACK(12)
DRAW_LAYER_CALLBACK(13)
DRAW_LAYER_CALLBACK(14)
DRAW_LAYER_CALLBACK(15)
DRAW_LAYER_CALLBACK(16)
DRAW_LAYER_CALLBACK(17)
DRAW_LAYER_CALLBACK(18)
DRAW_LAYER_CALLBACK(19)
DRAW_LAYER_CALLBACK(22)
DRAW_LAYER_CALLBACK(23)
DRAW_LAYER_CALLBACK(24)
DRAW_LAYER_CALLBACK(25)
#undef DRAW_LAYER_CALLBACK

int __fastcall SceneRendererDrawLayer4Callback(void *context)
{
    SelectCamera(2);
    StageRuntimeView &runtime=StageRuntime(&g_MainRuntime);
    if(runtime.fogEnabled)
    {
        FlushRenderBatch(g_RenderBatch);
        runtime.fogEnabled=0;
        Device()->SetRenderState(D3DRS_FOGENABLE,FALSE);
    }
    return DrawSceneAnimationLayer(static_cast<RenderBatchView *>(context),4);
}
int __fastcall SceneRendererDrawLayer20Callback(void *context)
{
    RenderBatchView *renderer=g_RenderBatch;
    StageRuntimeView &runtime=StageRuntime(&g_MainRuntime);
    runtime.cameras[2].view.offsetX=0.0f;runtime.cameras[2].view.offsetY=0.0f;
    renderer->cameraOffsetX=0.0f;renderer->cameraOffsetY=0.0f;
    return DrawSceneAnimationLayer(static_cast<RenderBatchView *>(context),20);
}
int __fastcall SceneRendererDrawLayer21Callback(void *context)
{
    SelectCamera(1);
    FlushRenderBatch(g_RenderBatch);
    Device()->SetRenderState(D3DRS_ZWRITEENABLE,FALSE);
    FlushRenderBatch(g_RenderBatch);
    Device()->SetRenderState(D3DRS_ZFUNC,D3DCMP_ALWAYS);
    return DrawSceneAnimationLayer(static_cast<RenderBatchView *>(context),21);
}
int __fastcall SceneRendererDrawLayer30Callback(void *context)
{
    SelectCamera(1);
    return DrawSceneAnimationLayer(static_cast<RenderBatchView *>(context),30);
}
int __fastcall SceneRendererDrawLayer31Callback(void *context)
{
    SelectCamera(0);
    int result=DrawSceneAnimationLayer(static_cast<RenderBatchView *>(context),31);
    SelectCamera(1);
    return result;
}
