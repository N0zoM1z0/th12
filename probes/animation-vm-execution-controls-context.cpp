#include "AnimationVmExecutionControls.hpp"

extern "C" void __stdcall AnimationVmExecutionControlsProbe(int operation, SceneAnimationVmView *vm)
{
    if (operation == 0) ClearAnimationVmExecutionBit(vm);
    else SetAnimationVmModeOne(vm);
}
