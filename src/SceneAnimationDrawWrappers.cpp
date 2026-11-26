#include "SceneAnimationWorld.hpp"

namespace
{
__forceinline CameraVector *Corner(int index){return reinterpret_cast<CameraVector *>(&g_AnimationQuad[index].x);}
}
int __stdcall DrawAdaptiveAnimationVm(RenderBatchView *renderer,AnimationVmView *vm)
{
    BuildRotatedAnimationVmQuad(vm,Corner(0),Corner(1),Corner(2),Corner(3));
    return reinterpret_cast<AnimationVmDrawRendererView *>(renderer)->DrawAnimationVm(vm,0);
}
int __stdcall DrawAdaptiveUnroundedAnimationVm(RenderBatchView *renderer,AnimationVmView *vm)
{
    BuildRotatedAnimationVmQuad(vm,Corner(0),Corner(1),Corner(2),Corner(3));
    return reinterpret_cast<AnimationVmDrawRendererView *>(renderer)->DrawAnimationVm(vm,0);
}
int __stdcall DrawBillboardAnimationVm(RenderBatchView *renderer,AnimationVmView *vm)
{
    if(BuildBillboardAnimationVmQuad(vm))return -1;
    return reinterpret_cast<AnimationVmDrawRendererView *>(renderer)->DrawAnimationVm(vm,0);
}
int __stdcall DrawProjectedAnimationVm(RenderBatchView *renderer,AnimationVmView *vm)
{
    PrepareProjectedAnimationVmTransform(renderer,vm);
    int result=reinterpret_cast<AnimationVmDrawRendererView *>(renderer)->DrawAnimationVm(vm,0);
    g_AnimationQuad[0].rhw=g_AnimationQuad[1].rhw=g_AnimationQuad[2].rhw=g_AnimationQuad[3].rhw=1.0f;
    return result;
}
