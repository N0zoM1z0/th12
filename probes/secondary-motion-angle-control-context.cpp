#include "SecondaryMotionAngleControl.hpp"

extern "C" float __stdcall SecondaryMotionAngleControlProbe(SecondaryMotionView *motion, float delta)
{
    AddSecondaryMotionAngle(motion, delta);
    return motion->angle;
}
