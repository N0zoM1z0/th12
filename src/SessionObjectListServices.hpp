#pragma once
#include "CameraVector.hpp"

int ResetAndTransitionSessionObjects();
int __stdcall TransitionSessionObjects(int emitItems, int respectProtection);
int __stdcall ApplyAreaToSessionObjects(const CameraVector *center, float radius,
    unsigned int flags, int respectProtection);
