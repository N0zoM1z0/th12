#include "AnimationVmBindings.hpp"

namespace
{
__forceinline void PositionVm(AnimationVmView *vm, const CameraVector *position)
{
    CameraVector &destination = reinterpret_cast<AnimationBindingVmView *>(vm)->offset;
    destination.x = static_cast<float>(position->x + 32.0 + 192.0);
    destination.y = static_cast<float>(position->y + 16.0);
    destination.z = position->z;
}
}

// Distinct complete native entries; their original naming distinction is open.
void __stdcall CopyAnimationVmOffsetA(AnimationVmId id, const CameraVector *position)
{
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, id);
    if (vm)
        reinterpret_cast<AnimationBindingVmView *>(vm)->offset = *position;
}

void __stdcall CopyAnimationVmOffsetB(AnimationVmId id, const CameraVector *position)
{
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, id);
    if (vm)
        reinterpret_cast<AnimationBindingVmView *>(vm)->offset = *position;
}

void __stdcall PositionSecondaryAnimation(AnimationVmId id, const CameraVector *position)
{
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, id);
    if (vm) PositionVm(vm, position);
}

void __stdcall PositionSecondaryAnimationVm(AnimationVmView *vm, const CameraVector *position)
{
    PositionVm(vm, position);
}

CameraVector *__stdcall GetAnimationVmOffset(RenderBatchView *renderer, AnimationVmId id)
{
    AnimationVmView *vm = FindAnimationVmById(renderer, id);
    if (vm)
        return &reinterpret_cast<AnimationBindingVmView *>(vm)->offset;
    return 0;
}
