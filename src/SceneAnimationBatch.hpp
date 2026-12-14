#pragma once
#include "SceneAnimationVm.hpp"

void __stdcall NotifySceneAnimationBatch(SceneAnimationVmView *first,
    unsigned int count, short event);
void __stdcall ExecuteSceneAnimationBatch(SceneAnimationVmView *first,
    unsigned int count);
void __stdcall BindSceneAnimationBatch(SceneAnimationVmView *first,
    int firstScript, SceneAnimationFileView *file, unsigned int count);
