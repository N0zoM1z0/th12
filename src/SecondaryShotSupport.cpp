#include "SecondaryShots.hpp"
#include <math.h>

int __fastcall InitializeSecondaryShotTracking(SecondaryActorReferencesView *,
    SecondaryShotView *shot,int)
{
    shot->trackedActor=NULL;
    shot->trackedSerial=0;
    return 0;
}

void SecondaryShotOffset::Set(float angle,float radius)
{
    x=static_cast<float>(cos(static_cast<double>(angle))*radius);
    y=static_cast<float>(sin(static_cast<double>(angle))*radius);
}
