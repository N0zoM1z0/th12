#pragma once
#include "AnimationDrawingViews.hpp"

// Existing drawing projection, with independent appearance member operations.
struct SceneAnimationAppearanceView : AnimationDrawVmView
{
    void SetAlpha(unsigned char value);
    void SetColor(unsigned int value);
};
typedef char SceneAnimationAppearanceLayout[
    (sizeof(SceneAnimationAppearanceView) == sizeof(AnimationDrawVmView) &&
     offsetof(AnimationDrawVmView, color) == 0x3bc &&
     offsetof(AnimationQuadColor, bytes.alpha) == 3 &&
     offsetof(AnimationDrawVmView, sprite) == 0x3f4 &&
     offsetof(AnimationDrawVmView, width) == 0x58 &&
     offsetof(AnimationDrawVmView, height) == 0x5c &&
     offsetof(AnimationDrawVmView, flags) == 0x47c) ? 1 : -1];

AnimationSpriteView *__stdcall GetSceneAnimationSprite(const AnimationDrawVmView *vm);
void __stdcall SetSceneAnimationDimensions(AnimationDrawVmView *vm, float width, float height);
