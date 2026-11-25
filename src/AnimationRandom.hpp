#pragma once
#include "Random.hpp"
float __stdcall AnimationRandomRange(RandomStateView *random, float maximum);
float __stdcall AnimationRandomSignedRange(RandomStateView *random, float maximum);
float __stdcall AnimationRandomUnit(RandomStateView *random);
float __stdcall AnimationRandomSignedUnit(RandomStateView *random);
