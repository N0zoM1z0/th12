#include "SessionDistortionTiming.hpp"
#include "SessionDistortionTimingCode.hpp"
#include "FrameClock.hpp"

extern "C" double __stdcall SessionDistortionTimingProbe(int operation,
    SessionDistortionTimingCodeView *owner, int first, int second)
{
    switch (operation)
    {
    case 0: UpdateSessionDistortionTiming(); return 0.0;
    case 1: return IsDistortionTimingCodeInvalid(owner);
    case 2: SetDistortionTimingCode(first, second, owner); return owner->encoded;
    default: return GetFrameClockSeconds();
    }
}
