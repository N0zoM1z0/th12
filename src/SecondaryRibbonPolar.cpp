#include "SecondaryRibbonMath.hpp"

void SecondaryRibbonPair::SetPolar(float angle, float radius)
{
    // Preserve the native paired x87 operation and multiply before float stores.
    // Ordinary sin/cos select independent CRT operations under this profile.
    __asm
    {
        mov eax, this
        fld angle
        fsincos
        fmul radius
        fstp dword ptr [eax]
        fmul radius
        fstp dword ptr [eax + 4]
    }
}
