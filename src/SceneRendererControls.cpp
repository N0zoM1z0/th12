#include "SceneRendererControls.hpp"
#include "StageSceneObjects.hpp"
#include "StageScript.hpp"

void __stdcall EnableSceneLayerRenderFlag()
{
    reinterpret_cast<StageLayerRenderFlagView *>(g_RenderBatch)->enabled = 1;
}

void __fastcall EnableSceneRendererTint(unsigned int color)
{
    StageRenderTintView *renderer = reinterpret_cast<StageRenderTintView *>(g_RenderBatch);
    renderer->enabled = 1;
    renderer->tint = color;
}

void __stdcall SetSharedAnimationTimeScale(float scale)
{
    g_AnimationTimeScale = scale;
}
