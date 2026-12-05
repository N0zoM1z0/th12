#pragma once

struct CameraVector;

// Angle from origin to target, with independently rounded XY differences.
float __stdcall SecondaryActorPositionAngle(const CameraVector *origin,
    const CameraVector *target);
