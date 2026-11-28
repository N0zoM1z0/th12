#pragma once
#include "CameraVector.hpp"
#include <stddef.h>

// Projection of the existing 58h construction effect prefix. Nineteen stored
// counts are cleared, but the producer visits only the first eighteen.
struct SecondaryDropDistributionView
{
    int primaryType, counts[19];
    float width,height;
};
typedef char SecondaryDropDistributionLayout[(
    sizeof(SecondaryDropDistributionView)==0x58 &&
    offsetof(SecondaryDropDistributionView,counts)==4 &&
    offsetof(SecondaryDropDistributionView,width)==0x50 &&
    offsetof(SecondaryDropDistributionView,height)==0x54)?1:-1];

void __stdcall DistributeSecondaryDrops(SecondaryDropDistributionView *drops,
    const CameraVector *position);
