#pragma once

struct SecondaryMotionPair;

// Separate physical entries. The nominal owner types and incoming calls
// have not been established.
float __stdcall SecondaryPairAngle4088F0(const SecondaryMotionPair *pair);
float __stdcall SecondaryPairAngle439380(const SecondaryMotionPair *pair);
float *__stdcall StoreSecondaryPairAngle4393A0(float *output,
    const SecondaryMotionPair *pair);
