#pragma once
#include "SecondaryShotFactory.hpp"
#include "SecondaryShotBurstUpdate.hpp"

// The original writable descriptor at 4B3358 is reused by all six emissions.
// Its angle is published by the hit callback, not copied into a local template.
extern SecondaryShotDescriptor g_SecondaryBurstShotDescriptor;
int __fastcall EmitSecondaryShotHitBurst(SecondaryActorReferencesView *owner,
    SecondaryShotView *shot,const CameraVector *targetPosition);
