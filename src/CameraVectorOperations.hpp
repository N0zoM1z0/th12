#pragma once
#include "CameraVector.hpp"

CameraVector *__stdcall AddCameraVectors(CameraVector *result, const CameraVector *first, const CameraVector *second);
CameraVector *__stdcall DivideCameraVector(CameraVector *result, const CameraVector *source, float divisor);
float __stdcall CameraVectorLengthSquared(const CameraVector *source);
void __stdcall SetCameraVectorComponents(CameraVector *result, float x, float y, float z);
void __stdcall AccumulateCameraVector(CameraVector *result, const CameraVector *source);
void __stdcall MultiplyCameraVectorInPlace(CameraVector *result, float factor);
