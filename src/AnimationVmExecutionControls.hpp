#pragma once
#include "SceneAnimationVm.hpp"

// Independent operations on the reviewed execution flags word at +47Ch.
void __stdcall ClearAnimationVmExecutionBit(SceneAnimationVmView *vm);
void __stdcall SetAnimationVmModeOne(SceneAnimationVmView *vm);
