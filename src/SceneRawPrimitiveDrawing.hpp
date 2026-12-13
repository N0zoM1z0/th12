#pragma once
#include "AnimationDrawingViews.hpp"
#include "SceneTransitionDrawing.hpp"

int __stdcall SubmitSceneAnimationQuad(RenderBatchView *renderer,
    AnimationVmView *vm, const RenderVertex *quad);
int __stdcall DrawSceneDiffuseStrip(RenderBatchView *renderer,
    AnimationVmView *vm, const SceneTransitionVertex *vertices, unsigned int count);
int __stdcall DrawSceneDiffuseFan(RenderBatchView *renderer,
    AnimationVmView *vm, const SceneTransitionVertex *vertices, unsigned int count);
