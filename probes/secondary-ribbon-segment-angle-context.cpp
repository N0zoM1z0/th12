#include "SecondaryRibbonMath.hpp"

extern "C" float __stdcall SecondaryRibbonSegmentAngleProbe(float target, float current)
{
    return SecondaryRibbonSegmentAngleDifference(target, current);
}
