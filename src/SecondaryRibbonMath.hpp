#pragma once

// Independent ribbon-local owners. Original nominal classes remain unknown.
float __stdcall SecondaryRibbonSegmentAngleDifference(float target, float current);
float __stdcall SecondaryRibbonReflectionAngleDifference(float target, float current);
struct SecondaryRibbonPair
{
    float x, y;
    void SetPolar(float angle, float radius);
};
typedef char SecondaryRibbonPairSize[(sizeof(SecondaryRibbonPair) == 8) ? 1 : -1];
