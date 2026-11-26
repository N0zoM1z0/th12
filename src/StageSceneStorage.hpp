#pragma once
#include "SceneAnimationVm.hpp"

// Independent complete allocation view for the reviewed construction owner.
// Stage loading, destruction and nominal original class remain open.
struct StageSceneStorageView
{
    unsigned int flags;
    unsigned char unknown004[0x20];
    SceneVmTimer timer024, time;
    unsigned char unknown04c[0x34];
    SceneVmTimer timer080;
    unsigned char unknown094[0x38];
    SceneVmTimer timer0cc;
    unsigned char unknown0e0[0x38];
    SceneVmTimer timer118;
    unsigned char unknown12c[0x78];
    SceneVmTimer timer1a4;
    unsigned char unknown1b8[0x14];
    SceneAnimationVmView scriptVms[8];
    unsigned char unknown276c[0x28];
    SceneAnimationVmView auxiliaryVms[3];
    unsigned char unknown35b0[0x10];
    SceneVmTimer timer35c0;
    unsigned char unknown35d4[0x150];
    StageSceneStorageView();
    ~StageSceneStorageView();
};
typedef char StageSceneStorageLayout[(sizeof(StageSceneStorageView) == 0x3724 &&
    offsetof(StageSceneStorageView, scriptVms) == 0x1cc &&
    offsetof(StageSceneStorageView, auxiliaryVms) == 0x2794 &&
    offsetof(StageSceneStorageView, timer35c0) == 0x35c0) ? 1 : -1];
StageSceneStorageView *__stdcall CreateStageSceneStorage(const char *filename);
// Native 00402A40; the loading/registration implementation remains external.
int __stdcall InitializeStageSceneStorage(StageSceneStorageView *, const char *filename);
