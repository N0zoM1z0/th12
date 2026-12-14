#include "SecondaryMotionAccess.hpp"

extern "C" float *__stdcall SecondaryMotionAccessProbe(int operation,
    SecondaryMotionView *self, const CameraVector *value, float *speed)
{
    switch (operation)
    {
    case 0: *speed = GetSecondaryMotionSpeed(self); break;
    case 1: return GetSecondaryMotionAngleAddress(self);
    default: CopySecondaryMotionVelocity(self, value); break;
    }
    return 0;
}
