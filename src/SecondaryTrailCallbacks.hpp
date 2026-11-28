#pragma once
#include "SecondaryTrailEffect.hpp"

int __fastcall DrawSecondaryTrailEffect(SceneAnimationVmView *vm);
int __fastcall ReleaseSecondaryTrailEffect(SceneAnimationVmView *vm);
int __fastcall HandleSecondaryTrailEvent(AnimationEventVmView *vm,int event);
