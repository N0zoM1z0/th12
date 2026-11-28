#include "SecondaryDropMath.hpp"

void SecondaryDropEllipse::Set(float angle,float width,float height)
{
    // Native paired x87 primitive: one FSINCOS reduction, extended products
    // and two independent float stores through the receiver.
    __asm
    {
        mov eax, this
        fld angle
        fsincos
        fmul width
        fstp dword ptr [eax]
        fmul height
        fstp dword ptr [eax + 4]
    }
}

void SecondaryItemVelocity::Set(float angle,float speed)
{
    // Native paired x87 primitive: one FSINCOS reduction, extended products
    // and two independent float stores through the receiver.
    __asm
    {
        mov eax, this
        fld angle
        fsincos
        fmul speed
        fstp dword ptr [eax]
        fmul speed
        fstp dword ptr [eax + 4]
    }
}
