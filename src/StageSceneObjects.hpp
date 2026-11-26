#pragma once
#include "StageSceneDrawing.hpp"
#include "VmBindings.hpp"
#include "Random.hpp"

struct StageSceneObjectView
{
    short unknown000;
    signed char layer;
    unsigned char flags;
    CameraVector position, extents;
};
struct StageScenePrimitiveView
{
    short kind, byteSize, scriptId, vmIndex;
    CameraVector offset;
    float scaleX, scaleY;
};
struct StageSceneInstanceView
{
    short objectIndex;
    unsigned short flags;
    CameraVector offset;
};
struct StageSceneCountersView
{
    unsigned int acceptedObjects, rejectedObjects, drawnPrimitives;
};
struct StageMeshView
{
    int rows, columns;
    unsigned int *ids;
    SceneAnimationVmView **rowVms;
    RenderVertex *vertices;
    CameraVector *positions;
};
struct StageDistortionView
{
    unsigned char unknown000[0x35e0];
    float minimumRadius, radius;
    unsigned int unknown35e8;
    float phaseX, phaseY;
    int mode;
};
struct StageDistortionGateView
{
    unsigned char unknown000[0x7c];
    unsigned char flags;
};
struct StageLayerRenderFlagView
{
    unsigned char unknown000[0x4b5644];
    unsigned char enabled;
};
typedef char StageObjectLayouts[(sizeof(StageSceneObjectView)==0x1c &&
    offsetof(StageScenePrimitiveView,vmIndex)==6 && sizeof(StageScenePrimitiveView)==0x1c &&
    sizeof(StageSceneInstanceView)==0x10 && sizeof(StageMeshView)==sizeof(VmBindingBlockView) &&
    offsetof(StageDistortionView,phaseX)==0x35ec && offsetof(StageDistortionView,mode)==0x35f4) ? 1 : -1];
static __forceinline StageMeshView *StageMesh(StageSceneStorageView *self)
{ return reinterpret_cast<StageMeshView *>(self->bindings); }
static __forceinline StageDistortionView &StageDistortion(StageSceneStorageView *self)
{ return *reinterpret_cast<StageDistortionView *>(self); }
static __forceinline StageSceneCountersView &StageCounters(StageSceneStorageView *self)
{ return *reinterpret_cast<StageSceneCountersView *>(&self->drawOffset); }
extern StageDistortionGateView *g_StageDistortionGate;
extern RandomStateView g_TextRandomState;
int __stdcall UpdateStageSceneObjects(StageSceneStorageView *self);
void __stdcall ResetStageMesh(StageMeshView *,float x,float y,float width,float height);
// Observed logical inputs of still-open services, including culling's camera.
int __stdcall ExecuteStageSceneScript(StageSceneStorageView *);
int __stdcall CullStageSceneObject(const StageSceneObjectView *,const CameraVector *,
    float distanceSquared,const StagePerspectiveCameraView *);
void __stdcall PublishStageMesh(StageMeshView *);
