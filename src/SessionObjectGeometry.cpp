#include "SessionObjectGeometry.hpp"

int __fastcall IsSessionObjectPositionOutside(const CameraVector *position,
    float halfWidth, float halfHeight)
{
    if (position->x + halfWidth <= -192.0 || position->x - halfWidth >= 192.0 ||
        position->y + halfHeight <= 0.0 || position->y - halfHeight >= 448.0)
        return 1;
    return 0;
}
