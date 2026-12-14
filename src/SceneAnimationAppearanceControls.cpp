#include "SceneAnimationAppearanceControls.hpp"

void SceneAnimationAppearanceView::SetAlpha(unsigned char value)
{
    color.bytes.alpha = value;
}

void SceneAnimationAppearanceView::SetColor(unsigned int value)
{
    color.value = value;
}

AnimationSpriteView *__stdcall GetSceneAnimationSprite(const AnimationDrawVmView *vm)
{
    return vm->sprite;
}

void __stdcall SetSceneAnimationDimensions(AnimationDrawVmView *vm, float width, float height)
{
    vm->flags |= 8u;
    vm->width = width;
    vm->height = height;
}
