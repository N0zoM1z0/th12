#include "AnimationDrawing.hpp"

// Compile-only dynamic caller graph; independent arguments preserve each
// helper's observable inputs and alias relationships.
extern "C" int __stdcall AnimationDrawingProbe(int kind, RenderBatchView *renderer,
    AnimationVmView *vm, CameraVector *first, CameraVector *second,
    CameraVector *third, CameraVector *fourth, unsigned int flags,
    const RenderVertex *quad, AnimationFloatPair *uv)
{
    switch (kind)
    {
    case 0: return reinterpret_cast<AnimationVmDrawRendererView *>(renderer)->DrawAnimationVm(vm, static_cast<unsigned char>(flags));
    case 1: return DrawUnrotatedAnimationVm(renderer, vm);
    case 2: BuildUnroundedAnimationVmQuad(vm, first, second, third, fourth); break;
    case 3: return DrawUnroundedAnimationVm(renderer, vm);
    case 4: BuildAnimationVmQuad(vm, first, second, third, fourth); break;
    case 5: ApplyAnimationVmDrawState(renderer, vm); break;
    case 6: return AppendRenderQuad(renderer, quad);
    case 7: FlushRenderBatch(renderer); break;
    case 8: SetAnimationUv(uv, first); break;
    }
    return 0;
}

extern "C" __declspec(dllexport) float __stdcall AnimationDrawingFloorProbe(float value)
{
    return FloorAnimationCoordinate(value);
}

extern "C" __declspec(dllexport) unsigned int __stdcall AnimationDrawingColorProbe(
    unsigned char first, unsigned char second, unsigned char third)
{
    unsigned int result = ScaleAnimationColorChannel(first, second);
    return result ^ ScaleAnimationColorChannel(second, third);
}
