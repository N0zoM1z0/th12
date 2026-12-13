#pragma once
#include "SessionActorFilesLifetime.hpp"

// Independent reviewed native record query. It tests the four corners,
// not general rectangle/circle overlap.
int __stdcall CountSessionActorCornersInCircle(SessionActorFilesStorageView *owner,
    const CameraVector *center, float radius);
