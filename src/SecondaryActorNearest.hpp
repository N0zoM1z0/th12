#pragma once

struct CameraVector;
struct SecondaryActorConstructionView;

// Find the first eligible actor at the smallest squared XY distance strictly
// inside the supplied radius. The original caller checks the master pointer.
SecondaryActorConstructionView *__stdcall FindNearestSecondaryActor(
    const CameraVector *position, float radius);
