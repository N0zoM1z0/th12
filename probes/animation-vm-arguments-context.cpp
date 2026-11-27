#include "AnimationVmArguments.hpp"

extern "C" int __stdcall AnimationVmArgumentsProbe(int operation,
    AnimationVmArgumentView *vm, float *real, int *integer)
{
    switch (operation)
    {
    case 0: *real = ReadAnimationFloatArgument(vm, *real); break;
    case 1: *integer = ReadAnimationIntArgument(vm, *integer); break;
    case 2: *real = *AnimationFloatDestination(vm, real); break;
    case 3: *integer = *AnimationIntDestination(vm, integer); break;
    }
    return 0;
}
