#include "SceneAnimationRotationControls.hpp"

void __stdcall SetSceneAnimationRotationX(SceneAnimationVmView *vm, float value)
{
    vm->flags.value |= 4u;
    vm->rotation.x = value;
}

void __stdcall SetSceneAnimationRotationY(SceneAnimationVmView *vm, float value)
{
    vm->flags.value |= 4u;
    vm->rotation.y = value;
}

void __stdcall SetSceneAnimationRotationZ(SceneAnimationVmView *vm, float value)
{
    vm->flags.value |= 4u;
    vm->rotation.z = value;
}
