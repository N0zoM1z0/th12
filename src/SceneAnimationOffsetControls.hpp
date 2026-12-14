#pragma once
#include "SceneAnimationVm.hpp"

// Independent writes to the established VM offset lanes.
void __stdcall SetSceneAnimationOffsetX(SceneAnimationVmView *vm, float value);
void __stdcall SetSceneAnimationOffsetY(SceneAnimationVmView *vm, float value);
typedef char SceneAnimationOffsetControlLayout[
    (offsetof(SceneAnimationVmView, offset) == 0x430 &&
     offsetof(CameraVector, y) == 4) ? 1 : -1];
