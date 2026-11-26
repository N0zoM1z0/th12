#pragma once
#include "SceneAnimationVm.hpp"

struct ChainElement;
struct VmBindingBlockView;
struct StageSceneObjectView;
struct StageSceneBlobHeaderView
{
    short objectCount, vmCount;
    unsigned int instancesOffset, scriptOffset, unknown00c;
    char animationFilename[128];
};
// Complete copied camera extent; only independently observed vectors are named.
struct StageSceneCameraView
{
    CameraVector position, targetOffset, up;
    unsigned char unknown024[0x18];
    CameraVector eyeOffset;
    unsigned char unknown048[0xd0];
};
struct StageSceneStorageView
{
    unsigned int flags, unknown004;
    ChainElement *updateChain, *drawChain;
    StageSceneBlobHeaderView *data;
    StageSceneObjectView **objects;
    unsigned char *instances, *scriptBase;
    unsigned char unknown020[4];
    SceneVmTimer timer024, time;
    StageScriptInstruction *instruction;
    unsigned char unknown050[0x30];
    SceneVmTimer timer080;
    int reset094;
    unsigned char unknown098[0x34];
    SceneVmTimer timer0cc;
    int reset0e0;
    unsigned char unknown0e4[0x34];
    SceneVmTimer timer118;
    unsigned char unknown12c[0x78];
    SceneVmTimer timer1a4;
    unsigned char unknown1b8[0x0c];
    AnimationDocumentView *animation;
    SceneAnimationVmView *objectVms;
    SceneAnimationVmView scriptVms[8];
    float distanceSquared;
    unsigned char unknown2770[0x24];
    SceneAnimationVmView auxiliaryVms[3];
    CameraVector drawOffset;
    unsigned int scriptFlags;
    SceneVmTimer timer35c0;
    unsigned int variant;
    int reset35d8;
    VmBindingBlockView *bindings;
    unsigned char unknown35e0[0x20];
    ChainElement *overlayChain;
    unsigned char *source;
    unsigned int sourceSize;
    StageSceneCameraView camera;
    StageSceneStorageView();
    ~StageSceneStorageView();
};
typedef char StageSceneStorageLayout[(sizeof(StageSceneStorageView) == 0x3724 &&
    sizeof(StageSceneBlobHeaderView) == 0x90 && sizeof(StageSceneCameraView) == 0x118 &&
    offsetof(StageSceneStorageView, objectVms) == 0x1c8 &&
    offsetof(StageSceneStorageView, scriptVms) == 0x1cc &&
    offsetof(StageSceneStorageView, auxiliaryVms) == 0x2794 &&
    offsetof(StageSceneStorageView, timer35c0) == 0x35c0 &&
    offsetof(StageSceneStorageView, camera) == 0x360c) ? 1 : -1];
StageSceneStorageView *__stdcall CreateStageSceneStorage(const char *filename);
int __stdcall InitializeStageSceneStorage(StageSceneStorageView *, const char *filename);
