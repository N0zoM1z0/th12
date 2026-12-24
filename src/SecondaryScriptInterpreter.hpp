#pragma once
#include "SecondaryScriptCalls.hpp"

float __stdcall SecondaryScriptSine(float value);
float __stdcall SecondaryScriptCosine(float value);
float __stdcall SecondaryScriptSquareRoot(float value);
float __stdcall SecondaryScriptAtan2(float y, float x);
float __stdcall SecondaryScriptAngleDifference(float target, float current);
struct SecondaryScriptPolarPair
{
    float x, y, z;
    void SetPolar(float angle, float magnitude);
};
typedef char ScriptPolarPairSize[(sizeof(SecondaryScriptPolarPair) == 12) ? 1 : -1];
