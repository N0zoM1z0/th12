#include "GeneratedAnimation.hpp"

void GeneratedAnimationPolarPair::SetPolar(float angle, float radius)
{
    // A distinct physical owner of the same native x87 pair operation.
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
