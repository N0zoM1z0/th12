#include "GeneratedAnimation.hpp"

void AnimationVmPolarPair::SetPolar(float angle, float radius)
{
    // Native i386 primitive: one x87 reduction, then multiplication before stores.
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
