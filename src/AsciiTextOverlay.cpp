#include "AsciiSceneCallbacks.hpp"
#include "StageSceneDrawing.hpp"

int __stdcall DrawAsciiTextOverlay(AsciiSceneView *self)
{
    FlushRenderBatch(g_RenderBatch);
    DrawAsciiTextPass(self, 1);
    FlushRenderBatch(g_RenderBatch);

    StageRuntimeView &runtime = StageRuntime(&g_MainRuntime);
    StagePerspectiveCameraView *camera = &runtime.cameras[1];
    runtime.activeCamera = &camera->view;
    ApplyStagePerspectiveCamera(camera);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetViewport(
        &runtime.activeCamera->viewport);
    runtime.activeCameraIndex = 1;
    return 1;
}
