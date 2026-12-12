#pragma once
#include "CameraVector.hpp"

struct SecondaryContactExtent
{
    float width, height;
};
int ClassifySecondaryContactRectangle(const CameraVector *position,
    const SecondaryContactExtent *extent);
