#include "SecondaryScriptInterpreter.hpp"

void SecondaryScriptPolarPair::SetPolar(float angle, float magnitude)
{
    // Native paired x87 primitive: one FSINCOS reduction, extended products
    // and two independent float stores through the receiver.
    __asm
    {
        mov eax, this
        fld angle
        fsincos
        fmul magnitude
        fstp dword ptr [eax]
        fmul magnitude
        fstp dword ptr [eax + 4]
    }
}
