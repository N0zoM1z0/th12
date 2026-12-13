#include "SessionActorCornerCount.hpp"

extern "C" int __stdcall SessionActorCornerCountProbe(SessionActorFilesStorageView *owner,
    const CameraVector *center, float radius)
{
    return CountSessionActorCornersInCircle(owner, center, radius);
}
