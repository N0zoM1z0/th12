#pragma once
#include "CameraVector.hpp"

struct SessionActorFilesStorageView;

// The native sweep uses an X interval and a one-sided Y cutoff. The
// record and secondary-actor continuations have distinct FP predicates.
void __stdcall DamageSecondaryActorsAboveLine(const CameraVector *center,
    float halfWidth, int emitItems);
int __stdcall CleanupSessionActorRecordsAboveLine(SessionActorFilesStorageView *owner,
    const CameraVector *center, float halfWidth, int emitItems, int filter);
