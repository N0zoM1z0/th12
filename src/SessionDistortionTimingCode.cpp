#include "SessionDistortionTimingCode.hpp"

int __stdcall IsDistortionTimingCodeInvalid(const SessionDistortionTimingCodeView *owner)
{
    int value = owner->encoded;
    int second = value % 100;
    int first = (value / 100) % 1000;
    first = (first + 934) % 1000;
    second = (second + 67) % 100;
    return value / 100000 - 22 != first + second;
}

void __stdcall SetDistortionTimingCode(int first, int second, SessionDistortionTimingCodeView *owner)
{
    owner->encoded = ((first + second + 22) * 1000 + (first + 66) % 1000) * 100
        + (second + 33) % 100;
}
