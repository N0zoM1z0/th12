#include "Camera.hpp"
#include <math.h>

float __stdcall CameraTangent(float angle)
{
    __declspec(align(8)) float rounded = static_cast<float>(tan(static_cast<double>(angle)));
    return rounded;
}
