#pragma once
#include "SecondaryMasterScheduling.hpp"
#include "SecondaryActorConstruction.hpp"

// These callbacks receive the state in ECX, rather than the enclosing actor.
typedef int (__thiscall *SecondaryStateUpdateHook)(SecondaryActorConstructionState *);
typedef int (__thiscall *SecondaryStateDamageHook)(SecondaryActorConstructionState *);
typedef void (__thiscall *SecondaryStateContactHook)(SecondaryActorConstructionState *);

// Additional roles in construction's opaque animation storage. The last two
// IDs are not traversed by the fourteen-animation placement loop.
struct SecondaryStateAnimationOffsets
{
    CameraVector positions[16];
};
typedef char SecondaryStateUpdateLayout[(
    sizeof(SecondaryStateAnimationOffsets)==sizeof(((SecondaryActorConstructionState *)0)->unknown120) &&
    offsetof(SecondaryActorConstructionState,world)==0x34 &&
    offsetof(SecondaryActorConstructionState,offset)==0x9c &&
    offsetof(SecondaryActorConstructionState,localTween)==0x28c &&
    offsetof(SecondaryActorConstructionState,pairTweens)==0x324 &&
    offsetof(SecondaryActorConstructionState,hitWidth)==0x15ec &&
    offsetof(SecondaryActorConstructionState,flashFrames)==0x1684 &&
    offsetof(SecondaryActorConstructionState,timer1690)==0x1690 &&
    offsetof(SecondaryActorConstructionState,timer16a4)==0x16a4 &&
    offsetof(SecondaryActorConstructionState,mesh)==0x1750 &&
    offsetof(SecondaryActorConstructionState,hook1768)==0x1768 &&
    offsetof(SecondaryActorConstructionState,hook1770)==0x1770)?1:-1];
