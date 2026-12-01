#include "SecondaryQuantizedReferencePosition.hpp"
#include "SecondaryReferenceState.hpp"

void __stdcall SetQuantizedSecondaryReferencePosition(const SecondaryQuantizedReferencePosition *position)
{
    SecondaryReferenceStateView *self =
        reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences);
    self->quantizedX = position->x;
    self->quantizedY = position->y;
    self->position.x = static_cast<float>(static_cast<double>(self->quantizedX) * 0.0078125);
    self->position.y = static_cast<float>(static_cast<double>(self->quantizedY) * 0.0078125);
    self->refresh0 = 1;
    self->refresh1 = 1;
    self->refresh2 = 1;
    self->refresh3 = 1;
    self->refresh4 = 1;
    self->refresh5 = 1;
    self->refresh6 = 1;
    self->refresh7 = 1;
}
