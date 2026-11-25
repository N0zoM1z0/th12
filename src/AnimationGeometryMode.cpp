#include "AnimationGeometryMode.hpp"
#include "AnimationDrawingViews.hpp"

void __stdcall BuildAnimationQuadForMode(AnimationVmView *vm, CameraVector *corners)
{
    AnimationDrawVmView *self = reinterpret_cast<AnimationDrawVmView *>(vm);
    switch ((self->flags >> 23) & 31)
    {
    case 0:
        BuildAnimationVmQuad(vm, &corners[0], &corners[1], &corners[2], &corners[3]);
        break;
    case 1:
        BuildRotatedAnimationVmQuad(vm, &corners[0], &corners[1], &corners[2], &corners[3]);
        break;
    case 2:
    case 3:
        BuildUnroundedAnimationVmQuad(vm, &corners[0], &corners[1], &corners[2], &corners[3]);
        break;
    }
}
