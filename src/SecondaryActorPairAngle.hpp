#pragma once

struct SecondaryMotionPair;

// The input is the physical two-float XY pair; nominal original type is open.
float __stdcall SecondaryActorPairAngle(const SecondaryMotionPair *pair);
