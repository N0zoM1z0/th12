#pragma once
#include "AnimationVmId.hpp"

struct SceneAnimationFileView;

// Native actor-instruction factory: no position or route flag arguments.
AnimationVmId __stdcall CreateActorAnimationVmId(SceneAnimationFileView *file,
    int script, int layer);
