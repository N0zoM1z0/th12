#include "AnimationVmSpriteById.hpp"
#include "AnimationSpriteBinding.hpp"

void __stdcall BindAnimationVmSpriteFromId(const unsigned int *id, int sprite)
{
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, *reinterpret_cast<const AnimationVmId *>(id));
    if (vm)
    {
        AnimationSpriteBindingVmView *binding = reinterpret_cast<AnimationSpriteBindingVmView *>(vm);
        binding->file->BindSprite(vm, sprite);
    }
}
