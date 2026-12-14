#pragma once
#include "CameraVector.hpp"

// Independently observed vector normalization and component scaling.
void __stdcall NormalizeAndScaleCameraVector(CameraVector *result,
    const CameraVector *source, float factor);
float __stdcall GetCameraVectorZ(const CameraVector *source);
