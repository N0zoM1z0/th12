#pragma once
#include "AnimationVmBindings.hpp"

int __cdecl SecondaryActorDistortionStatus();
void __stdcall PositionSecondaryAnimationById(const unsigned int *id, const CameraVector *position);
void __stdcall RebindSecondaryAnimation(const unsigned int *id, int script);
