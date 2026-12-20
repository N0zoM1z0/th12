#pragma once
#include "AnimationVmId.hpp"
#include "CameraVector.hpp"

struct SceneAnimationVmView;

// Compatibility entry for callers not yet using the typed file member.
// The factory body itself is SceneAnimationFileView::CreateVmId.
AnimationVmId __stdcall CreateSceneAnimationVmId(void *file, int script,
    int layer, const CameraVector *position, unsigned int flags);
SceneAnimationVmView *__cdecl AllocateSceneAnimationVm();
AnimationVmId __stdcall PublishSceneVmPrimaryBack(SceneAnimationVmView *);
AnimationVmId __stdcall PublishSceneVmPrimaryFront(SceneAnimationVmView *);
AnimationVmId __stdcall PublishSceneVmSecondaryBack(SceneAnimationVmView *);
AnimationVmId __stdcall PublishSceneVmSecondaryFront(SceneAnimationVmView *);
