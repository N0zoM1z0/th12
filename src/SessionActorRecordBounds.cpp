#include "CameraVector.hpp"

// Extent-aware playfield tests of the record update family. The first allows
// a 64-unit band above the field (caller 004099E0); the second is used by the
// homing/laser controls (0040C000, 0040C0B0, 0040C480).
int __fastcall IsSessionActorRectangleOutsideExtended(const CameraVector *position,
    float width, float height)
{
    if (position->x + width * 0.5 <= -192.0 || position->x - width * 0.5 >= 192.0 ||
        position->y + height * 0.5 <= -64.0 || position->y - height * 0.5 >= 448.0)
        return 1;
    return 0;
}

int __fastcall IsSessionActorRectangleOutside(const CameraVector *position,
    float width, float height)
{
    if (position->x + width * 0.5 <= -192.0 || position->x - width * 0.5 >= 192.0 ||
        position->y + height * 0.5 <= 0.0 || position->y - height * 0.5 >= 448.0)
        return 1;
    return 0;
}
