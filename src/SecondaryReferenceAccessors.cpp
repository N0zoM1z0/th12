#include "SecondaryReferenceState.hpp"

void __fastcall TrackSecondaryActor(SecondaryActorConstructionView *self)
{
    SecondaryReferenceStateView *references =
        reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences);
    if (!references->trackingLocked)
        references->tracked = self;
}

int __stdcall SecondaryActorReferenceStatus()
{
    SecondaryReferenceStateView *references =
        reinterpret_cast<SecondaryReferenceStateView *>(g_SecondaryActorReferences);
    if (references->status || (references->flags & 2))
        return 1;
    return 0;
}
