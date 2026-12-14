#include "AnimationVmExecutionControls.hpp"

void __stdcall ClearAnimationVmExecutionBit(SceneAnimationVmView *vm)
{
    vm->flags.value &= ~1u;
}

void __stdcall SetAnimationVmModeOne(SceneAnimationVmView *vm)
{
    vm->flags.value = (vm->flags.value & ~0xc0u) | 0x20u;
}
