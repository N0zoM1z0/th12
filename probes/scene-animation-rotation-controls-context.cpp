#include "SceneAnimationRotationControls.hpp"

extern "C" void __stdcall SceneAnimationRotationControlsProbe(int axis,
    SceneAnimationVmView *vm, float value)
{
    switch (axis)
    {
    case 0: SetSceneAnimationRotationX(vm, value); break;
    case 1: SetSceneAnimationRotationY(vm, value); break;
    default: SetSceneAnimationRotationZ(vm, value); break;
    }
}
