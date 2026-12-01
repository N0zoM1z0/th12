#include "AsciiSceneCallbacks.hpp"
#include "StageSceneDrawing.hpp"

// Actual callback plus independent camera and batch receivers. This address-
// anchor diagnostic image is never executed.
extern "C" int __stdcall AsciiTextOverlayProbe(AsciiSceneView *scene,
    StagePerspectiveCameraView *camera, RenderBatchView *renderer)
{
    FlushRenderBatch(renderer);
    ApplyStagePerspectiveCamera(camera);
    return AsciiTextOverlayDrawCallback(scene);
}
