#include "RuntimeCameraReset.hpp"
#include "StageSceneDrawing.hpp"

namespace
{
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
    StageCameraVectorsView &middleVectors =
        *reinterpret_cast<StageCameraVectorsView *>(&middle.view);
    middle.view.unknown0e4 = 1;
    {
        CameraVector position = {0.0f, 0.0f, 0.0f};
        middleVectors.position = position;
        CameraVector target = {0.0f, 0.0f, 0.0f};
        middleVectors.targetOffset = target;
        CameraVector up = {0.0f, 1.0f, 0.0f};
        middleVectors.up = up;
        middleVectors.fieldOfView = 0.5235987901687622f;
        middle.view.viewport.MinZ = 0.0f;
        middle.view.viewport.MaxZ = 1.0f;
        CameraVector eye = {0.0f, 0.0f, 0.0f};
        middleVectors.eyeOffset = eye;
    }

    StagePerspectiveCameraView &first = runtime.cameras[0];
    StageCameraVectorsView &firstVectors =
        *reinterpret_cast<StageCameraVectorsView *>(&first.view);
    {
        CameraVector position = {0.0f, 0.0f, 0.0f};
        firstVectors.position = position;
        CameraVector target = {0.0f, 0.0f, 0.0f};
        firstVectors.targetOffset = target;
        ResetViewport(middle.view);
        CameraVector up = {0.0f, 1.0f, 0.0f};
        firstVectors.up = up;
        firstVectors.fieldOfView = 0.5235987901687622f;
        first.view.viewport.MinZ = 0.0f;
        first.view.viewport.MaxZ = 1.0f;
        ResetViewport(first.view);
        CameraVector eye = {0.0f, 0.0f, 0.0f};
        firstVectors.eyeOffset = eye;
        first.view.unknown0e4 = 0;
    }

    StagePerspectiveCameraView &last = runtime.cameras[2];
    StageCameraVectorsView &lastVectors =
        *reinterpret_cast<StageCameraVectorsView *>(&last.view);
    {
        CameraVector position = {0.0f, 0.0f, 1000.0f};
        lastVectors.position = position;
        CameraVector target = {0.0f, 0.0f, 0.0f};
        lastVectors.targetOffset = target;
        CameraVector up = {0.0f, 1.0f, 0.0f};
        lastVectors.up = up;
        lastVectors.fieldOfView = 0.5235987901687622f;
        last.view.viewport.MinZ = 0.0f;
        last.view.viewport.MaxZ = 1.0f;
        ResetViewport(last.view);
        last.view.unknown0e4 = 0;
        CameraVector eye = {0.0f, 0.0f, 0.0f};
        lastVectors.eyeOffset = eye;
    }
}
