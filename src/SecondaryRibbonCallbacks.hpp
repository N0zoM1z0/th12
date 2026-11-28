#pragma once
#include "SceneAnimationVm.hpp"

int __fastcall DrawSecondaryRibbonEffect(SceneAnimationVmView *vm);
int __fastcall ReleaseSecondaryRibbonEffect(SceneAnimationVmView *vm);
int __fastcall HandleSecondaryRibbonEvent(AnimationEventVmView *vm, int event);
int __fastcall DrawSecondaryRibbonEmitter(SceneAnimationVmView *vm);
int __fastcall ReleaseSecondaryRibbonEmitter(SceneAnimationVmView *vm);
int __fastcall HandleSecondaryRibbonEmitterEvent(AnimationEventVmView *vm, int event);
