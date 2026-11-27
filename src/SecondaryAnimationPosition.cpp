#include "SecondaryActorServices.hpp"

void __stdcall PositionSecondaryAnimationById(const unsigned int *id, const CameraVector *position)
{
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, AnimationVmId(*id));
    if (vm)
    {
        CameraVector &destination = reinterpret_cast<AnimationBindingVmView *>(vm)->offset;
        destination.x = static_cast<float>(position->x + 32.0 + 192.0);
        destination.y = static_cast<float>(position->y + 16.0);
        destination.z = position->z;
    }
}
