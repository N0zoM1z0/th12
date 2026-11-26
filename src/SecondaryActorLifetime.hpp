#pragma once
#include "SecondaryActorConstruction.hpp"
#include "VmBindings.hpp"

struct SecondaryActorReferenceRecord
{
    SecondaryActorConstructionView *actor;
    unsigned char unknown004[0x78 - 4];
};
struct SecondaryActorReferencesView
{
    unsigned char unknown000[0xaac];
    SecondaryActorReferenceRecord records[256];
    unsigned char unknown82ac[0x8980 - 0x82ac];
    SecondaryActorConstructionView *tracked;
    unsigned char trackingLocked;
};
typedef char ActorReferenceStride[(sizeof(SecondaryActorReferenceRecord) == 0x78) ? 1 : -1];
typedef char ActorReferenceTableOffset[(offsetof(SecondaryActorReferencesView, records) == 0xaac) ? 1 : -1];
typedef char ActorReferenceTrackedOffset[(offsetof(SecondaryActorReferencesView, tracked) == 0x8980) ? 1 : -1];
typedef char ActorReferenceLockedOffset[(offsetof(SecondaryActorReferencesView, trackingLocked) == 0x8984) ? 1 : -1];
extern SecondaryActorReferencesView *g_SecondaryActorReferences;

void __stdcall DetachSecondaryActor(SecondaryActorConstructionView *self);
