#include "SecondaryVectorUtilities.hpp"

extern "C" void __stdcall SecondaryVectorUtilitiesProbe(int operation,
    CameraVector *result, const CameraVector *source, float value)
{
    if (operation)
        CopyCameraVector(result, source);
    else
        result->x = AbsoluteSecondaryFloat(value);
}
