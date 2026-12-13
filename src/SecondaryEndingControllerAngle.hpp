#pragma once
#include "CameraVector.hpp"

struct SecondaryEndingControllerView;

// Direction from the controller's validated actor towards the given point.
float __stdcall SecondaryEndingControllerAwayAngle(
    const SecondaryEndingControllerView *controller, const CameraVector *position);
