#include "SceneAnimationControls.hpp"

void __stdcall SetSceneAnimationScaleX(SceneAnimationVmView *vm, float scale)
{
    vm->flags.value |= 8u;
    vm->scaleX = scale;
}

void __stdcall SetSceneAnimationScaleY(SceneAnimationVmView *vm, float scale)
{
    vm->flags.value |= 8u;
    vm->scaleY = scale;
}

int SceneAnimationInstructionView::HasInstruction() const
{
    return instruction != NULL;
}
