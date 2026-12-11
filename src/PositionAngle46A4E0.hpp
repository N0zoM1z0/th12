#pragma once

struct CameraVector;

// Physical XY-angle copy; the original nominal owner is not established.
float __stdcall PositionAngle46A4E0(const CameraVector *origin, const CameraVector *target);
