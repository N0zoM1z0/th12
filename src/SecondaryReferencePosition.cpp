#include "SecondaryReferenceState.hpp"

void __stdcall SetSecondaryReferenceRefreshFlags(SecondaryReferenceStateView *self)
{
    self->refresh0 = 1;
    self->refresh1 = 1;
    self->refresh2 = 1;
    self->refresh3 = 1;
    self->refresh4 = 1;
    self->refresh5 = 1;
    self->refresh6 = 1;
    self->refresh7 = 1;
}

void __stdcall QuantizeSecondaryReferencePosition(const CameraVector *position)
{
    SecondaryReferenceStateView *self =
        reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences);
    self->quantizedX = static_cast<int>(static_cast<double>(position->x) * 128.0);
    self->quantizedY = static_cast<int>(static_cast<double>(position->y) * 128.0);
    self->position.x = static_cast<float>(static_cast<double>(self->quantizedX) * 0.0078125);
    self->position.y = static_cast<float>(static_cast<double>(self->quantizedY) * 0.0078125);
    // The native quantizer contains these stores directly; it does not call
    // the independent refresh helper.
    self->refresh0 = 1;
    self->refresh1 = 1;
    self->refresh2 = 1;
    self->refresh3 = 1;
    self->refresh4 = 1;
    self->refresh5 = 1;
    self->refresh6 = 1;
    self->refresh7 = 1;
}
