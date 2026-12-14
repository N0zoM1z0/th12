#pragma once
#include "RenderBatch.hpp"

// Standalone writes to the already identified live renderer and animation scale.
void __stdcall EnableSceneLayerRenderFlag();
void __fastcall EnableSceneRendererTint(unsigned int color);
void __stdcall SetSharedAnimationTimeScale(float scale);
