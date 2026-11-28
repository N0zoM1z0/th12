#include "SessionObjectPolar.hpp"

void SessionObjectPolarPair::SetPolar(float angle, float magnitude)
{
    // Preserve the genuine paired x87 primitive, its shared reduction and
    // extended products before the two independent float stores.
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
