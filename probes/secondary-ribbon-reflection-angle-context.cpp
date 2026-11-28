#include "SecondaryRibbonMath.hpp"

extern "C" float __stdcall SecondaryRibbonReflectionAngleProbe(float target, float current)
{
    return SecondaryRibbonReflectionAngleDifference(target, current);
}
