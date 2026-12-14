#pragma once
#include "SecondaryMotion.hpp"

CameraVector *__stdcall ScaleCameraVector(CameraVector *result, const CameraVector *source, float factor);
float __stdcall SecondaryMotionPairLengthSquared(const SecondaryMotionPair *self);
