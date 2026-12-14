#pragma once
#include "SecondaryReferenceState.hpp"
#include "SecondaryActorConstruction.hpp"

CameraVector *__stdcall GetSecondaryReferencePosition(SecondaryReferenceStateView *self);
CameraVector *__stdcall GetSecondaryActorWorldPosition(SecondaryActorConstructionView *self);
void __stdcall SubtractCameraVectors(CameraVector *result, const CameraVector *first, const CameraVector *second);
