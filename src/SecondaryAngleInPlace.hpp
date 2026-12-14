#pragma once
#include "SecondaryAngleValues.hpp"

// Independent in-place operations on the same physical single-float angle.
SecondaryAngleValue *__stdcall SubtractNormalizedSecondaryAngle(SecondaryAngleValue *value, float offset);
SecondaryAngleValue *__stdcall AddNormalizedSecondaryAngle(SecondaryAngleValue *value, float offset);
