#pragma once
#include "SceneAnimationVm.hpp"
#include "AnimationDrawingViews.hpp"
#include "StageTween.hpp"

struct SecondaryPulseEffectView
{
    CameraVector position;
    StageTimerView time;
    float radius;
    AnimationQuadColor center,edge;
};
typedef char SecondaryPulseEffectLayout[(
    offsetof(SecondaryPulseEffectView,time)==0xc &&
    offsetof(SecondaryPulseEffectView,radius)==0x20 &&
    offsetof(SecondaryPulseEffectView,edge)==0x28 &&
    sizeof(SecondaryPulseEffectView)==0x2c)?1:-1];

int __fastcall InitializeSecondaryPulseEffect(SceneAnimationVmView *vm,const CameraVector *position);
int __fastcall UpdateSecondaryPulseEffect(SceneAnimationVmView *vm);
int __fastcall DrawSecondaryPulseEffect(SceneAnimationVmView *vm);
int __fastcall ReleaseSecondaryPulseEffect(SceneAnimationVmView *vm);
int __fastcall HandleSecondaryPulseEvent(AnimationEventVmView *vm,int event);
