#pragma once
#include "CameraVector.hpp"

struct SessionActorFilesStorageView;

// Distinct native circle pair at 0040CE20 and 00415340.
int __stdcall CleanupSessionActorRecordsInOwnedCircle(SessionActorFilesStorageView *owner,
    const CameraVector *center, float radius, int emitItems, int filter);
void __stdcall DamageSecondaryActorsInOwnedCircle(const CameraVector *center,
    float radius, int emitItems);
