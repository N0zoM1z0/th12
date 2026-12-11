#include "SessionDistortionTimingCode.hpp"

extern "C" int __stdcall SessionDistortionTimingCodeProbe(int operation,
    SessionDistortionTimingCodeView *owner, int first, int second)
{
    if (operation == 0) return IsDistortionTimingCodeInvalid(owner);
    SetDistortionTimingCode(first, second, owner);
    return owner->encoded;
}
