#include "AnimationVmOffsetById.hpp"
#include "AnimationVmBindings.hpp"

void __stdcall CopyAnimationVmOffsetFromId(const unsigned int *id, const CameraVector *position)
{
    AnimationBindingVmView *vm = reinterpret_cast<AnimationBindingVmView *>(
        FindAnimationVmById(g_RenderBatch, AnimationVmId(*id)));
    if (vm)
        vm->offset = *position;
}
