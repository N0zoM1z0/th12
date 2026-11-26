#include "SecondaryReferenceState.hpp"

extern "C" void __stdcall SecondaryReferencePositionProbe(int kind,
    const CameraVector *position, SecondaryReferenceStateView *self)
{
    if (kind)
        QuantizeSecondaryReferencePosition(position);
    else
        SetSecondaryReferenceRefreshFlags(self);
}
