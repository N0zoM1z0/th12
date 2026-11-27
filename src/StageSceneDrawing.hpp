#pragma once
#include "StageSceneLifecycle.hpp"
#include "Camera.hpp"
#include "MainRuntime.hpp"
#include "RenderBatch.hpp"

// Independent physical projections; the existing Stage construction extent is unchanged.
struct StagePerspectiveCameraView
{
    CameraView view;
    CameraVector updateOffset;
    float fogStart, fogEnd;
    unsigned char unknown104[0x10];
    unsigned int fogColor;
};
struct StageCameraVectorsView
{
    CameraVector position, targetOffset, up, direction, right, eyeOffset;
    float fieldOfView;
};
struct StagePresentationView
{
    unsigned char unknown000[0x2770];
    unsigned int drawCount, tint;
    int accent;
};
struct StageRuntimeView
{
    unsigned char unknown000[0x204];
    StagePerspectiveCameraView cameras[3];
    CameraView *activeCamera;
    int activeCameraIndex;
    unsigned char unknown554[0x990-0x554];
    int fogEnabled;
};
struct StageRenderTintView
{
    unsigned char unknown000[0x88ed4c];
    unsigned int tint;
    int enabled;
};
typedef char StagePerspectiveLayout[(sizeof(StagePerspectiveCameraView)==0x118 &&
    sizeof(StageCameraVectorsView)==0x4c && offsetof(StagePerspectiveCameraView,fogColor)==0x114 &&
    offsetof(StageRuntimeView,activeCamera)==0x54c && offsetof(StageRuntimeView,fogEnabled)==0x990 &&
    offsetof(StageRenderTintView,enabled)==0x88ed50) ? 1 : -1];
static __forceinline StageRuntimeView &StageRuntime(MainRuntimeView *self)
{ return *reinterpret_cast<StageRuntimeView *>(self); }
static __forceinline StagePerspectiveCameraView &StageCamera(StageSceneStorageView *self)
{ return *reinterpret_cast<StagePerspectiveCameraView *>(&self->camera); }
static __forceinline StagePresentationView &StagePresentation(StageSceneStorageView *self)
{ return *reinterpret_cast<StagePresentationView *>(self); }

void __stdcall ApplyStagePerspectiveCamera(StagePerspectiveCameraView *self);
void __stdcall SelectRuntimeCamera(MainRuntimeView *self,int index);
void __stdcall AddStageTimerOffset(StageTimerView *self,float amount);
int __stdcall DrawSceneAnimationLayer(RenderBatchView *renderer,int layer);
// Observed VM, Stage-layer and transition service interfaces.
int __stdcall DrawSceneAnimationVm(RenderBatchView *,SceneAnimationVmView *);
int __stdcall DrawStageSceneLayer(StageSceneStorageView *,int layer);
void *__stdcall CreateStageTransition(int kind,int duration,int value0,int value1,int value2,int priority);
extern "C" CameraVector *WINAPI D3DXVec3Normalize(CameraVector *,const CameraVector *);
