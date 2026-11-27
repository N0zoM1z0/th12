#include "RuntimeSurfaceCapture.hpp"

void __stdcall CaptureRuntimeSurfaces(RuntimeSurfaceCaptureView *runtime)
{
    if(!runtime->primarySurface)
    {
        runtime->animation->textures[2].texture->GetSurfaceLevel(0,&runtime->primarySurface);
        runtime->animation->BindScript(runtime->primaryVm,81);
        if(!runtime->primarySurface)runtime->cameras[2]=runtime->cameras[0];
        runtime->animation->textures[3].texture->GetSurfaceLevel(0,&runtime->secondarySurface);
        runtime->animation->BindScript(runtime->secondaryVm,82);
        runtime->animation->BindScript(runtime->overlayVm,81);
        runtime->device->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,&runtime->backBuffer);
    }
}
