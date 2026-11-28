#include "SessionActorEmission.hpp"

void SessionActorRecordPolarPair::SetPolar(float angle, float magnitude)
{
    // The paired x87 primitive shares one reduction and retains extended
    // products before the two independent stores, as in the actual owner.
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
