#pragma once
#include "SceneAnimationVm.hpp"

// Independent controls on the reviewed live scene animation VM layout.
void __stdcall SetSceneAnimationScaleX(SceneAnimationVmView *vm, float scale);
void __stdcall SetSceneAnimationScaleY(SceneAnimationVmView *vm, float scale);
struct SceneAnimationInstructionView : SceneAnimationVmView
{
    int HasInstruction() const;
};
typedef char SceneAnimationControlLayout[
    (offsetof(SceneAnimationVmView, scaleX) == 0x40 &&
     offsetof(SceneAnimationVmView, scaleY) == 0x44 &&
     offsetof(SceneAnimationVmView, instruction) == 0x3f0 &&
     offsetof(SceneAnimationVmView, flags) == 0x47c &&
     sizeof(SceneAnimationInstructionView) == sizeof(SceneAnimationVmView)) ? 1 : -1];
