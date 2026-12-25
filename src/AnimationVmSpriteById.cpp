#include "AnimationVmSpriteById.hpp"
#include "AnimationSpriteBinding.hpp"

void __stdcall BindAnimationVmSpriteFromId(const AnimationVmId &id, int sprite)
{
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, id);
    if (vm)
    {
        AnimationSpriteBindingVmView *binding = reinterpret_cast<AnimationSpriteBindingVmView *>(vm);
        binding->file->BindSprite(vm, sprite);
    }
}
