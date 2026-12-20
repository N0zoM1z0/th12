#pragma once
#include "SceneAnimationVm.hpp"
#include "SceneAnimationFactory.hpp"

int __fastcall SceneAnimationPrimaryUpdateCallback(void *context);
int __fastcall SceneAnimationSecondaryUpdateCallback(void *context);
int __stdcall UpdateSceneAnimationPrimary(SceneVmRegistryView *renderer);
int __stdcall UpdateSceneAnimationSecondary(SceneVmRegistryView *renderer);
int __stdcall RemoveSceneAnimationVm(SceneVmRegistryView *renderer, SceneAnimationVmView *vm);
AnimationVmId __stdcall CreateRelatedSceneAnimationVmInternal(SceneAnimationFileView *file,
    int script, SceneAnimationVmView *parent, unsigned int flags);

AnimationVmId __stdcall CreateRelatedSceneAnimationVmId(SceneAnimationFileView *file,
    int script, SceneAnimationVmView *parent, unsigned int flags);
AnimationVmId __stdcall CreateInheritedSceneAnimationVmId(SceneAnimationFileView *file,
    int script, const SceneAnimationVmView *source);
