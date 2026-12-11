#pragma once
#include "Random.hpp"

// Distinct four-step generator: return the first two resulting seeds as
// little-endian words, but advance the state four times.
unsigned int __stdcall RandomFourSteps(RandomStateView *self);
