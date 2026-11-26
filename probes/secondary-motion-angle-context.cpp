#include "SecondaryMotion.hpp"

extern "C" float __stdcall SecondaryMotionAngleProbe(float target, float current)
{
    return SecondaryMotionAngleDifference(target, current);
}
