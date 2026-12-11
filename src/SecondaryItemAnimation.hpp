#pragma once
#include "SecondaryItemFactory.hpp"

void __stdcall BindSecondaryItemVm(SceneAnimationVmView *vm, SceneAnimationFileView *file, int script);
int __stdcall ResetSecondaryItemPrimaryAnimation(SecondaryItemView *item);
