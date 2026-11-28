#pragma once

// Physical pair used by the actual session-object transition callers. The
// original nominal math type remains unproved.
struct SessionObjectPolarPair
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};
typedef char SessionObjectPolarPairSize[(sizeof(SessionObjectPolarPair) == 8) ? 1 : -1];
