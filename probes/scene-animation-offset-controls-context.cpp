#include "SceneAnimationOffsetControls.hpp"

extern "C" void __stdcall SceneAnimationOffsetControlsProbe(
    int axis, SceneAnimationVmView *vm, float value)
{
    if (axis)
        SetSceneAnimationOffsetY(vm, value);
    else
        SetSceneAnimationOffsetX(vm, value);
}
