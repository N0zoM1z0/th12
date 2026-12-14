#pragma once
#include "SecondaryMotion.hpp"

void __stdcall SetSecondaryMotionRadialVelocity(SecondaryMotionView *self, float value);
void __stdcall SetSecondaryMotionRadius(SecondaryMotionView *self, float value);
void __stdcall EnableSecondaryMotionRadialMode(SecondaryMotionView *self);
void __stdcall SetSecondaryMotionSpeed(SecondaryMotionView *self, float value);
void __stdcall AddSecondaryMotionRadius(SecondaryMotionView *self, float value);

void __stdcall SetSecondaryMotionVelocityVector(SecondaryMotionView *self, const CameraVector *value);
void __stdcall ClearSecondaryMotionPolarFlags(SecondaryMotionView *self);
