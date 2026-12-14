#pragma once
#include "SceneAnimationVm.hpp"

// Independent per-axis writes to the existing rotation vector.
void __stdcall SetSceneAnimationRotationX(SceneAnimationVmView *vm, float value);
void __stdcall SetSceneAnimationRotationY(SceneAnimationVmView *vm, float value);
void __stdcall SetSceneAnimationRotationZ(SceneAnimationVmView *vm, float value);
typedef char SceneAnimationRotationControlLayout[
    (offsetof(SceneAnimationVmView, rotation) == 0x24 &&
     offsetof(SceneAnimationVmView, flags) == 0x47c) ? 1 : -1];
