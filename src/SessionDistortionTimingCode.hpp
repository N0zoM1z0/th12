#pragma once
#include <stddef.h>

// The timing word stored in the distortion gate and replay records.
struct SessionDistortionTimingCodeView
{
    unsigned char unknown000[0xa8];
    int encoded;
};
typedef char SessionDistortionTimingCodeLayout[(offsetof(SessionDistortionTimingCodeView, encoded) == 0xa8) ? 1 : -1];
int __stdcall IsDistortionTimingCodeInvalid(const SessionDistortionTimingCodeView *owner);
void __stdcall SetDistortionTimingCode(int first, int second, SessionDistortionTimingCodeView *owner);
