#include "SecondaryShots.hpp"

int __fastcall InitializeSecondaryShotTracking(SecondaryActorReferencesView *,
    SecondaryShotView *shot,int)
{
    shot->trackedActor=NULL;
    shot->trackedSerial=0;
    return 0;
}

void SecondaryShotOffset::Set(float angle,float radius)
{
    // Native paired x87 primitive: one FSINCOS reduction, extended products
    // and two independent float stores through the receiver.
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
