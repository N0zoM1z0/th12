#include "CameraVector.hpp"

// Secondary-actor copy of the playfield-outside test (compare 0040D560);
// called twice by the actor update at 004151F0.
int __fastcall IsSecondaryActorPositionOutside(const CameraVector *position,
    float halfWidth, float halfHeight)
{
    if (position->x + halfWidth <= -192.0 || position->x - halfWidth >= 192.0 ||
        position->y + halfHeight <= 0.0 || position->y - halfHeight >= 448.0)
        return 1;
    return 0;
}
