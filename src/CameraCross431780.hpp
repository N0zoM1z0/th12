#pragma once
#include "CameraVector.hpp"

// Separate physical cross-product owner; nominal source type is unknown.
CameraVector *__stdcall CameraCross431780(CameraVector *output,
    const CameraVector *left, const CameraVector *right);
