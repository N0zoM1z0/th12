#include "RuntimeCameraReset.hpp"
#include "StageSceneDrawing.hpp"

namespace
{
__forceinline void ResetVectors(StagePerspectiveCameraView &camera, float z)
{
    StageCameraVectorsView &vectors = *reinterpret_cast<StageCameraVectorsView *>(&camera.view);
    CameraVector position = {0.0f, 0.0f, z};
    vectors.position = position;
    CameraVector target = {0.0f, 0.0f, 0.0f};
    vectors.targetOffset = target;
    CameraVector up = {0.0f, 1.0f, 0.0f};
    vectors.up = up;
    vectors.fieldOfView = 0.5235987901687622f;
    camera.view.viewport.MinZ = 0.0f;
    camera.view.viewport.MaxZ = 1.0f;
    CameraVector eye = {0.0f, 0.0f, 0.0f};
    vectors.eyeOffset = eye;
}

__forceinline void ResetViewport(CameraView &camera)
{
    camera.viewport.X = 0;
    camera.viewport.Y = 0;
    camera.viewport.Width = 640;
    camera.viewport.Height = 480;
}
}

void __cdecl ResetRuntimeCameras()
{
    StageRuntimeView &runtime = StageRuntime(&g_MainRuntime);
    StagePerspectiveCameraView &middle = runtime.cameras[1];
    middle.view.unknown0e4 = 1;
    ResetVectors(middle, 0.0f);
    ResetViewport(middle.view);

    StagePerspectiveCameraView &first = runtime.cameras[0];
    ResetVectors(first, 0.0f);
    ResetViewport(first.view);
    first.view.unknown0e4 = 0;

    StagePerspectiveCameraView &last = runtime.cameras[2];
    ResetVectors(last, 1000.0f);
    ResetViewport(last.view);
    last.view.unknown0e4 = 0;
}
