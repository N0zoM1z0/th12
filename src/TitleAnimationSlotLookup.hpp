#pragma once
#include "AnimationVmId.hpp"

struct TitleSceneView;

AnimationVmId __stdcall FindTitleAnimationSlotScript(int slot, TitleSceneView *scene, int script);
