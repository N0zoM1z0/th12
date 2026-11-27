#pragma once
#include "SceneAnimationVm.hpp"
#include "StageSceneDrawing.hpp"
#include <d3d9.h>

// Receiver projection; it aliases existing runtime storage, not a second root.
struct RuntimeSurfaceCaptureView
{
    unsigned char unknown000[8];
    IDirect3DDevice9 *device;
    unsigned char unknown00c[0x1ac-0xc];
    IDirect3DSurface9 *primarySurface,*secondarySurface,*backBuffer;
    unsigned char unknown1b8[4];
    SceneAnimationVmView *primaryVm,*secondaryVm,*overlayVm;
    unsigned char unknown1c8[0x204-0x1c8];
    StagePerspectiveCameraView cameras[3];
    unsigned char unknown54c[0x588-0x54c];
    SceneAnimationFileView *animation;
};
typedef char RuntimeSurfaceCaptureLayout[(
    offsetof(RuntimeSurfaceCaptureView,device)==8 &&
    offsetof(RuntimeSurfaceCaptureView,primarySurface)==0x1ac &&
    offsetof(RuntimeSurfaceCaptureView,primaryVm)==0x1bc &&
    offsetof(RuntimeSurfaceCaptureView,cameras)==0x204 &&
    offsetof(RuntimeSurfaceCaptureView,animation)==0x588)?1:-1];

void __stdcall CaptureRuntimeSurfaces(RuntimeSurfaceCaptureView *runtime);
