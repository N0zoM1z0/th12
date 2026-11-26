#include "FoggedAnimation.hpp"
// Genuine drawing inputs; this diagnostic address-anchor image is never run.
extern "C" int __stdcall FoggedVmDrawingProbe(int operation,RenderBatchView *renderer,AnimationVmView *vm)
{
    if(operation==0)return DrawFoggedBillboardAnimationVm(renderer,vm);
    if(operation==1)return DrawFoggedProjectedAnimationVm(renderer,vm);
    return DrawSceneAnimationVm(renderer,reinterpret_cast<SceneAnimationVmView *>(vm));
}
