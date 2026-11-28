#pragma once
#include "SecondaryActorConstruction.hpp"
#include "SecondaryDropDistribution.hpp"

// Projection of construction's existing opaque twelve-byte state member.
struct SecondaryActorEndingSettings
{
    int sound,script,fileIndex;
};
typedef int (__thiscall *SecondaryActorEndingHook)(SecondaryActorConstructionView *);
typedef char SecondaryActorEndingLayout[(
    sizeof(SecondaryActorEndingSettings)==sizeof(((SecondaryActorConstructionState *)0)->unknown1678) &&
    offsetof(SecondaryActorConstructionState,unknown1678)==0x1678 &&
    offsetof(SecondaryActorConstructionState,effect)==0x1620 &&
    sizeof(SecondaryDropDistributionView)==sizeof(SecondaryConstructionEffect) &&
    offsetof(SecondaryActorConstructionView,unknown103c)==0x103c &&
    offsetof(SecondaryActorConstructionState,world)==0x34)?1:-1];

int __stdcall EndSecondaryActor(SecondaryActorConstructionView *self);
