#include "SecondaryEndingControllerAngle.hpp"

extern "C" float __stdcall SecondaryEndingControllerAngleProbe(
    const SecondaryEndingControllerView *controller, const CameraVector *position)
{
    return SecondaryEndingControllerAwayAngle(controller, position);
}
