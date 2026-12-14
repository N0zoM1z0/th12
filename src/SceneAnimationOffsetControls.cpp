#include "SceneAnimationOffsetControls.hpp"

void __stdcall SetSceneAnimationOffsetX(SceneAnimationVmView *vm, float value)
{
    vm->offset.x = value;
}

void __stdcall SetSceneAnimationOffsetY(SceneAnimationVmView *vm, float value)
{
    vm->offset.y = value;
}
