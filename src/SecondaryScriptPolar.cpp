#include "SecondaryScriptInterpreter.hpp"
#include <math.h>
#pragma intrinsic(sin, cos)

void SecondaryScriptPolarPair::SetPolar(float angle, float magnitude)
{
    x = static_cast<float>(cos(static_cast<double>(angle)) * magnitude);
    y = static_cast<float>(sin(static_cast<double>(angle)) * magnitude);
}
