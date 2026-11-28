#pragma once
#include "CameraVector.hpp"

int __stdcall ClassifySecondaryContact(const CameraVector *position,float radius);
int __stdcall ClassifyRotatedSecondaryContact(const CameraVector *position,
    float angle,float width,float length);
