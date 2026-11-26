#include "SceneAnimationWorld.hpp"
// Actual dynamic services and independent submission flags retain real inputs.
// This diagnostic address-anchor image is never executed.
extern "C" int __stdcall WorldVmDrawingProbe(int operation,RenderBatchView *renderer,
    AnimationVmView *vm,unsigned char flags)
{
    switch(operation)
    {
    case 0:renderer->ApplyAnimationVmWorldState(vm);break;
    case 1:return DrawWorldAnimationVm(renderer,vm);
    case 2:return DrawAdaptiveAnimationVm(renderer,vm);
    case 3:return DrawAdaptiveUnroundedAnimationVm(renderer,vm);
    case 4:return DrawBillboardAnimationVm(renderer,vm);
    case 5:return DrawProjectedAnimationVm(renderer,vm);
    case 6:return reinterpret_cast<AnimationVmDrawRendererView *>(renderer)->DrawAnimationVm(vm,flags);
    case 7:return DrawSceneAnimationVm(renderer,reinterpret_cast<SceneAnimationVmView *>(vm));
    }
    return 0;
}
