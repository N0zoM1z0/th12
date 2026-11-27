#pragma once
#include "SceneTransition.hpp"
#include "CameraVector.hpp"

struct SceneTransitionRectangle {float left,top,right,bottom;};
struct SceneTransitionVertex
{
    CameraVector position;
    float rhw;
    unsigned int color;
};
typedef char SceneTransitionVertexSize[(sizeof(SceneTransitionVertex)==20)?1:-1];

void __stdcall DrawSceneTransitionRectangle(const SceneTransitionRectangle *,unsigned int color);
int __fastcall DrawSceneTransitionViewportCallback(void *context);
int __fastcall DrawSceneTransitionInsetCallback(void *context);
int __fastcall DrawSceneTransitionFullscreenCallback(void *context);
int __fastcall DrawSceneTransitionInsetSecondaryCallback(void *context);
int __fastcall DrawSceneTransitionAlternateCallback(void *context);
