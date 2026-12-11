#include "PauseRecordFrameTiming.hpp"
#include "FrameClock.hpp"

extern "C" double __stdcall PauseRecordFrameTimingProbe(int operation)
{
    if (operation) return GetFrameClockSeconds();
    return UpdatePauseRecordFrameTiming();
}
