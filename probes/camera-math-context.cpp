#include "Camera.hpp"

extern "C" float __stdcall CameraMathProbe(float angle)
{
    return CameraTangent(angle);
}
