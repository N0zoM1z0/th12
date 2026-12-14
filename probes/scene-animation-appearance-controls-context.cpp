#include "SceneAnimationAppearanceControls.hpp"

extern "C" unsigned int __stdcall SceneAnimationAppearanceControlsProbe(
    int operation, unsigned int value, SceneAnimationAppearanceView *vm,
    float width, float height)
{
    switch (operation)
    {
    case 0: vm->SetAlpha(static_cast<unsigned char>(value)); break;
    case 1: vm->SetColor(value); break;
    case 2: return reinterpret_cast<unsigned int>(GetSceneAnimationSprite(vm));
    default: SetSceneAnimationDimensions(vm, width, height); break;
    }
    return 0;
}
