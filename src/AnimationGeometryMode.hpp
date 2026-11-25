#pragma once
#include "AnimationDrawing.hpp"

void __stdcall BuildRotatedAnimationVmQuad(AnimationVmView *vm, CameraVector *first,
    CameraVector *second, CameraVector *third, CameraVector *fourth);
void __stdcall BuildAnimationQuadForMode(AnimationVmView *vm, CameraVector *corners);
