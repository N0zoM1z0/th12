#pragma once
#include "StageSceneScript.hpp"
#include "SceneAnimationFactory.hpp"

struct StageMeshRuntimeView
{
    unsigned char unknown000[0x1ac];
    int enabled;
    unsigned char unknown1b0[0x588-0x1b0];
    void *animationFile;
};
struct StageMeshVmView
{
    unsigned char unknown000[0x3fc];
    int pointCount;
    unsigned char unknown400[0x78];
    RenderVertex *vertices;
    unsigned int flags;
    unsigned char unknown480[0x0c];
    int (__fastcall *callback)(SceneAnimationVmView *);
    unsigned char unknown490[8];
    StageMeshView *mesh;
};
typedef char StageMeshConstructionLayout[(
    offsetof(StageMeshRuntimeView, enabled)==0x1ac &&
    offsetof(StageMeshRuntimeView, animationFile)==0x588 &&
    offsetof(StageMeshVmView, vertices)==0x478 &&
    offsetof(StageMeshVmView, flags)==0x47c &&
    offsetof(StageMeshVmView, callback)==0x48c &&
    offsetof(StageMeshVmView, mesh)==0x498) ? 1 : -1];
static __forceinline StageMeshRuntimeView &StageMeshRuntime()
{ return *reinterpret_cast<StageMeshRuntimeView *>(&g_MainRuntime); }
static __forceinline StageMeshVmView &StageMeshVm(SceneAnimationVmView *vm)
{ return *reinterpret_cast<StageMeshVmView *>(vm); }
AnimationVmId __stdcall CreateStageMeshRow(int columns);
int __fastcall StageMeshVmCallback(SceneAnimationVmView *vm);
