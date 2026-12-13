#pragma once
#include "CameraVector.hpp"

struct SessionVmOwner43c4View;
void __stdcall DamageSecondaryActorsInRectangle(const CameraVector *center,
    const CameraVector *size, int emitItems);
int __stdcall CleanupSessionActorRecordsInRectangle(const CameraVector *center,
    const CameraVector *size, int emitItems);
int __stdcall SweepSessionOwner43c4Rectangle(SessionVmOwner43c4View *owner);
