#include "SecondarySpecialDamage.hpp"

// Independent real inputs preserve all three actual subowners. Never run this
// diagnostic address-anchor image as a game or as a source-semantic test.
extern "C" int __stdcall SecondarySpecialDamageProbe(int operation,
    const SecondarySpecialDamageView *self,const CameraVector *position,
    const CameraVector *size)
{
    switch(operation)
    {
    case 0: return self->RectangleDamage(position,size);
    case 1: return self->SweepDamage(position);
    default: return SecondaryNonnegativeYDamage(position);
    }
}
