#include "AnimationVmPositionQueries.hpp"
#include "AnimationVmRelatedScript.hpp"
#include "SceneAnimationVm.hpp"

void __stdcall CopyAnimationVmOffsetFromIdB(const unsigned int *id, const CameraVector *position)
{
    AnimationBindingVmView *vm = reinterpret_cast<AnimationBindingVmView *>(
        FindAnimationVmById(g_RenderBatch, AnimationVmId(*id)));
    if (vm)
        vm->offset = *position;
}

void __stdcall PositionSecondaryAnimationVmB(AnimationVmView *vm, const CameraVector *position)
{
    CameraVector &destination = reinterpret_cast<AnimationBindingVmView *>(vm)->offset;
    destination.x = static_cast<float>(position->x + 32.0 + 192.0);
    destination.y = static_cast<float>(position->y + 16.0);
    destination.z = position->z;
}

SceneAnimationVmView *__stdcall FindRelatedAnimationVmFromId(unsigned int *id, int script)
{
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch, AnimationVmId(*id)));
    if (!vm) *id = 0;
    // The native wrapper calls the related-list owner even after clearing
    // a missing ID. A valid root is a precondition of that lower owner.
    return FindRelatedAnimationVmByScript(vm, script);
}
