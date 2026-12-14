#include "SessionLaserSteering.hpp"

extern "C" int __stdcall SessionLaserSteeringProbe(const SessionLaserSteeringInputView *input)
{
    return SteerStartupInfiniteLasers(input);
}
