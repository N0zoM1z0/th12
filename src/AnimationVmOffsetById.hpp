#pragma once
#include "CameraVector.hpp"

// Unlike the by-value offset helpers, this entry consumes an existing ID slot.
void __stdcall CopyAnimationVmOffsetFromId(const unsigned int *id, const CameraVector *position);
