#include "AnimationGeometryMode.hpp"

// Independent output arrays and scratch-quad wrappers model the two actual
// native output layouts (XYZ stride 12, RenderVertex stride 28).
extern "C" int __stdcall AnimationGeometryDispatchProbe(int operation,
    RenderBatchView *renderer, AnimationVmView *vm, CameraVector *corners,
    unsigned int flags, const RenderVertex *quad, AnimationFloatPair *uv)
{
    switch (operation)
    {
    case 0: BuildAnimationQuadForMode(vm, corners); break;
    case 1: return DrawUnrotatedAnimationVm(renderer, vm);
    case 2: return DrawUnroundedAnimationVm(renderer, vm);
    case 3: return reinterpret_cast<AnimationVmDrawRendererView *>(renderer)->DrawAnimationVm(vm, static_cast<unsigned char>(flags));
    case 4: ApplyAnimationVmDrawState(renderer, vm); break;
    case 5: return AppendRenderQuad(renderer, quad);
    case 6: SetAnimationUv(uv, corners); break;
    }
    return 0;
}

extern "C" __declspec(dllexport) float __stdcall GeometryDispatchFloorProbe(float value)
{
    return FloorAnimationCoordinate(value);
}
