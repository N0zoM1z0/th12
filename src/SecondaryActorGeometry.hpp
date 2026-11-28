#pragma once
#include "SecondaryMotion.hpp"

float __stdcall SecondaryActorDistanceXY(const CameraVector *position,const CameraVector *reference);
float __stdcall SecondaryActorVelocityAngle(const SecondaryMotionView *motion);
float __stdcall SecondaryActorReferenceAngle(const CameraVector *position);
