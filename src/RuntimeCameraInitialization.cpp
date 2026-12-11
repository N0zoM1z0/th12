#include "RuntimeSceneStartup.hpp"
#include "StageSceneDrawing.hpp"

namespace
{
__forceinline void InitializeVectors(StagePerspectiveCameraView &camera, float z)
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
}

void __stdcall InitializeRuntimeCameras(MainRuntimeView *runtime)
{
    // Native camera storage is global; only the flag test uses the receiver.
    StageRuntimeView &storage = StageRuntime(&g_MainRuntime);
    StagePerspectiveCameraView &middle = storage.cameras[1];
    middle.view.viewport.Height = 480;
    InitializeVectors(middle, 0.0f);
    StagePerspectiveCameraView &first = storage.cameras[0];
    InitializeVectors(first, 1000.0f);
    middle.view.viewport.X = 0;
    middle.view.viewport.Y = 0;
    middle.view.viewport.Width = 640;
    middle.view.unknown0e4 = 1;
    first.view.unknown0e4 = 0;
    if (runtime->flags & 0x4000)
    {
        first.view.viewport.X = 32;
        first.view.viewport.Y = 16;
        first.view.viewport.Width = 384;
        first.view.viewport.Height = 448;
    }
    else
    {
        first.view.viewport.X = 0;
        first.view.viewport.Y = 0;
        first.view.viewport.Width = 640;
        first.view.viewport.Height = 480;
    }
    StagePerspectiveCameraView &last = storage.cameras[2];
    InitializeVectors(last, 1000.0f);
    last.view.unknown0e4 = 0;
    last.view.viewport.Y = 0;
    if (runtime->flags & 0x4000)
    {
        last.view.viewport.X = 13;
        last.view.viewport.Width = 422;
        last.view.viewport.Height = 480;
    }
    else
    {
        last.view.viewport.X = 0;
        last.view.viewport.Width = 512;
        last.view.viewport.Height = 512;
    }
}
