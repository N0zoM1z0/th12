#pragma once
#include "AnimationVmId.hpp"
#include "CameraVector.hpp"

// Reviewed 004615A0 boundary: native layer/position registers plus file,
// hidden ID result, script and flags on the stack. Keep all five real source
// inputs; the production LTCG register assignment remains unresolved.
AnimationVmId __stdcall CreateSceneAnimationVmId(void *file, int script,
    int layer, const CameraVector *position, unsigned int flags);
