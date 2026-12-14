#include "SecondaryVectorUtilities.hpp"
#include <math.h>
#pragma intrinsic(fabs)

void __stdcall CopyCameraVector(CameraVector *result, const CameraVector *source)
{
    *result = *source;
}

float __stdcall AbsoluteSecondaryFloat(float value)
{
    value = static_cast<float>(fabs(value));
    return value;
}
