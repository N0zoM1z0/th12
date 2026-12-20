#pragma once

#include "SceneAnimationFactory.hpp"
#include "SceneAnimationVm.hpp"

// The title fixtures each provide their own factory observer. Route the
// typed entry through it so both forms exercise the same file and ID checks.
AnimationVmId SceneAnimationFileView::CreateVmId(int script,
    const CameraVector *position, int layer, unsigned int flags)
{
    return CreateSceneAnimationVmId(this, script, layer, position, flags);
}
