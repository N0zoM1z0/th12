#include "SecondaryInstructionPresentation.hpp"
#include "StageSceneObjects.hpp"
#include "AngleMath.hpp"

void __stdcall SelectActorInstructionCamera(MainRuntimeView *self, int index)
{
    StageRuntimeView &runtime = StageRuntime(self);
    runtime.activeCamera = &runtime.cameras[index].view;
    ApplyStagePerspectiveCamera(&runtime.cameras[index]);
    static_cast<IDirect3DDevice9 *>(self->d3dDevice)->SetViewport(&runtime.activeCamera->viewport);
    runtime.activeCameraIndex = index;
}

void __stdcall DeleteActorInstructionMesh(VmBindingBlockView *mesh)
{
    delete mesh;
}

ActorInstructionAngle::ActorInstructionAngle(float angle)
{
    value = NormalizeAngle(angle);
}

void __stdcall SetActorInstructionMotionAngle(SecondaryMotionView *motion, float angle)
{
    motion->angle = NormalizeAngle(NormalizeAngle(angle));
}

float __cdecl ActorInstructionRandomAngle()
{
    float unit = static_cast<float>(static_cast<float>(RandomNext32(&g_TextRandomState)) *
        (1.0 / 2147483648.0) - 1.0);
    return static_cast<float>(unit * static_cast<double>(3.14159265358979323846f));
}
