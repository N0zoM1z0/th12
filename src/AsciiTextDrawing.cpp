#include "AsciiTextDrawing.hpp"
#include "StageSceneDrawing.hpp"

namespace
{
__forceinline void SelectAsciiCamera(int index)
{
    StageRuntimeView &runtime = StageRuntime(&g_MainRuntime);
    StagePerspectiveCameraView *camera = &runtime.cameras[index];
    runtime.activeCamera = &camera->view;
    ApplyStagePerspectiveCamera(camera);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetViewport(
        &runtime.activeCamera->viewport);
    runtime.activeCameraIndex = index;
}
}

int __stdcall DrawAsciiTextPass(AsciiSceneView *self, int pass)
{
    AsciiTextQueueFields *queue = reinterpret_cast<AsciiTextQueueFields *>(self);
    unsigned int cameraMode = 1;
    AsciiQueuedText *request = queue->requests;
    for (int i = 0; i < queue->count; ++i, ++request)
    {
        if (request->value128 != static_cast<unsigned int>(pass))
            continue;
        if (cameraMode != request->flags)
        {
            cameraMode = request->flags;
            FlushRenderBatch(g_RenderBatch);
            if (cameraMode)
                SelectAsciiCamera(0);
            else
                SelectAsciiCamera(1);
        }
        DrawAsciiTextRequest(self, request);
    }
    if (cameraMode)
    {
        FlushRenderBatch(g_RenderBatch);
        SelectAsciiCamera(1);
    }
    return 1;
}
