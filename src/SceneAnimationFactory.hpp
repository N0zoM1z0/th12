#pragma once
#include "AnimationVmId.hpp"
#include "CameraVector.hpp"

struct SceneAnimationVmView;

// Five actual source inputs and a by-value ID result. Private native register
// assignment is left to the real caller/callee compiler context.
AnimationVmId __stdcall CreateSceneAnimationVmId(void *file, int script,
    int layer, const CameraVector *position, unsigned int flags);
SceneAnimationVmView *__cdecl AllocateSceneAnimationVm();
AnimationVmId __stdcall PublishSceneVmPrimaryBack(SceneAnimationVmView *);
AnimationVmId __stdcall PublishSceneVmPrimaryFront(SceneAnimationVmView *);
AnimationVmId __stdcall PublishSceneVmSecondaryBack(SceneAnimationVmView *);
AnimationVmId __stdcall PublishSceneVmSecondaryFront(SceneAnimationVmView *);
