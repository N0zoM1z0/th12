#pragma once
#include "SceneAnimationVm.hpp"
#include "StageTween.hpp"

struct SecondaryRibbonEmitterView
{
    CameraVector position;
    StageTimerView time;
    float offsets[2],speeds[2];
};
typedef char SecondaryRibbonEmitterLayout[(
    offsetof(SecondaryRibbonEmitterView,time)==0xc &&
    offsetof(SecondaryRibbonEmitterView,offsets)==0x20 &&
    offsetof(SecondaryRibbonEmitterView,speeds)==0x28 &&
    sizeof(SecondaryRibbonEmitterView)==0x30)?1:-1];

int __fastcall InitializeSecondaryRibbonEmitter(SceneAnimationVmView *vm,const CameraVector *position);
int __fastcall UpdateSecondaryRibbonEmitter(SceneAnimationVmView *vm);
int __fastcall DrawSecondaryRibbonEmitter(SceneAnimationVmView *vm);
int __fastcall ReleaseSecondaryRibbonEmitter(SceneAnimationVmView *vm);
int __fastcall HandleSecondaryRibbonEmitterEvent(AnimationEventVmView *vm,int event);
