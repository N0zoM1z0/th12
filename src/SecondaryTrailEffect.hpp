#pragma once
#include "SceneAnimationVm.hpp"
#include "StageTween.hpp"
#include "AnimationDrawingViews.hpp"

struct SecondaryTrailPoint
{
    float x,y;
    void Set(float angle,float radius);
};
struct SecondaryTrailEffectView
{
    SecondaryTrailPoint points[16];
    AnimationQuadColor colors[16];
    float angle;
    StageTimerView time;
};
typedef char SecondaryTrailEffectLayout[(
    sizeof(SecondaryTrailPoint)==8 &&
    sizeof(AnimationQuadColor)==4 &&
    offsetof(SecondaryTrailEffectView,colors)==0x80 &&
    offsetof(SecondaryTrailEffectView,angle)==0xc0 &&
    offsetof(SecondaryTrailEffectView,time)==0xc4 &&
    sizeof(SecondaryTrailEffectView)==0xd8)?1:-1];

typedef int (__fastcall *SecondaryEffectInitializer)(SceneAnimationVmView *,const CameraVector *);
int __fastcall InitializeSecondaryTrailEffect(SceneAnimationVmView *vm,const CameraVector *position);
int __fastcall UpdateSecondaryTrailEffect(SceneAnimationVmView *vm);
