#include "RuntimeSceneStartup.hpp"
#include "StageSceneDrawing.hpp"

namespace
{
__forceinline void InitializeVectors(StagePerspectiveCameraView &camera, float z, bool initializeHeight, CameraView *completeViewport)
{
    StageCameraVectorsView &vectors = *reinterpret_cast<StageCameraVectorsView *>(&camera.view);
    CameraVector position = {0.0f, 0.0f, z};
    if (initializeHeight) camera.view.viewport.Height = 480;
    vectors.position = position;
    CameraVector target = {0.0f, 0.0f, 0.0f};
    vectors.targetOffset = target;
    // The native first-camera setup completes the middle viewport here.
    if (completeViewport)
    {
        completeViewport->viewport.X = 0;
        completeViewport->viewport.Y = 0;
        completeViewport->viewport.Width = 640;
        completeViewport->unknown0e4 = 1;
    }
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
    InitializeVectors(middle, 0.0f, true, 0);
    StagePerspectiveCameraView &first = storage.cameras[0];
    InitializeVectors(first, 1000.0f, false, &middle.view);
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
    InitializeVectors(last, 1000.0f, false, 0);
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
