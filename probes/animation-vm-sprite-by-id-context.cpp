#include "AnimationVmSpriteById.hpp"
#include "AnimationSpriteBinding.hpp"

// The native menu caller passes an ID result slot and sprite index. Keep the
// lookup's renderer and the sprite provider's file/VM inputs independent.
extern "C" int __stdcall AnimationVmSpriteByIdProbe(int kind,
    RenderBatchView *renderer, AnimationDocumentView *file, AnimationVmView *vm,
    const unsigned int *id, int sprite)
{
    if (kind == 0)
        return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(*id)));
    if (kind == 1)
        return file->BindSprite(vm, sprite);
    BindAnimationVmSpriteFromId(*reinterpret_cast<const AnimationVmId *>(id), sprite);
    return 0;
}
