#include "AnimationVmPositionTweenSetup.hpp"

// Actual music-comment callers use the VM's existing position as an endpoint.
// A second independent endpoint context retains all genuine input roles.
extern "C" void __stdcall AnimationVmPositionTweenSetupProbe(AnimationVmExecutionView *vm,
    int duration, unsigned char mode, const CameraVector *initial, const CameraVector *target, int fromPosition)
{
    if (fromPosition)
        ConfigureAnimationPositionTween(vm, duration, mode, &vm->position, target);
    else
        ConfigureAnimationPositionTween(vm, duration, mode, initial, target);
}
