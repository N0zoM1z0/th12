#pragma once
#include "AnimationVmExecutionState.hpp"

void __stdcall ConfigureAnimationPositionTween(AnimationVmExecutionView *vm,
    int duration, unsigned char mode, const CameraVector *initial, const CameraVector *target);
