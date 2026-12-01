#include "CameraVector.hpp"

int __fastcall IsPositionOutsideCenteredRectangle(const CameraVector *position,
    float centerX, float centerY, float width, float height)
{
    if (position->x < centerX - width * 0.5 ||
        position->x > centerX + width * 0.5 ||
        position->y < centerY - height * 0.5 ||
        position->y > centerY + height * 0.5)
        return 1;
    return 0;
}
