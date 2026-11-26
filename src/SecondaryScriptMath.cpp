#include "SecondaryScriptInterpreter.hpp"
#include <math.h>
#pragma intrinsic(sin, cos, sqrt, atan2)

float __stdcall SecondaryScriptSine(float value)
{
    __declspec(align(8)) float rounded = static_cast<float>(sin(static_cast<double>(value)));
    return rounded;
}
float __stdcall SecondaryScriptCosine(float value)
{
    __declspec(align(8)) float rounded = static_cast<float>(cos(static_cast<double>(value)));
    return rounded;
}
float __stdcall SecondaryScriptSquareRoot(float value)
{
    __declspec(align(8)) float rounded = static_cast<float>(sqrt(static_cast<double>(value)));
    return rounded;
}
float __stdcall SecondaryScriptAtan2(float y, float x)
{
    __declspec(align(8)) float rounded = static_cast<float>(atan2(y, x));
    return rounded;
}
float __stdcall SecondaryScriptAngleDifference(float target, float current)
{
    if (target - current > static_cast<double>(3.1415927f))
        return static_cast<float>(target - (current + static_cast<double>(6.2831855f)));
    if (current - target > static_cast<double>(3.1415927f))
        return static_cast<float>(target - (current - static_cast<double>(6.2831855f)));
    return target - current;
}
