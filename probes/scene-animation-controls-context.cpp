#include "SceneAnimationControls.hpp"

extern "C" int __stdcall SceneAnimationControlsProbe(int operation, SceneAnimationInstructionView *vm, float scale)
{
    switch (operation)
    {
    case 0: SetSceneAnimationScaleX(vm, scale); break;
    case 1: SetSceneAnimationScaleY(vm, scale); break;
    default: return vm->HasInstruction();
    }
    return 0;
}
