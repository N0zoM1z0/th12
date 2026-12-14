#include "FrameClockIndependent.hpp"

extern "C" double __stdcall FrameClockIndependentProbe(int operation)
{
    if (operation)
        RestoreFrameClockPowerSettings();
    return GetUnlockedFrameClockSeconds();
}
