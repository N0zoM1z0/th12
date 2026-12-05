#pragma once

struct SecondaryMotionPair;

// Native XY length with a float-rounded squared length before the root.
float __stdcall SecondaryActorPairLength(const SecondaryMotionPair *pair);
