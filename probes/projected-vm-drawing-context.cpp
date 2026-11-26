#include "ProjectedAnimation.hpp"
// Dynamic VM, renderer and camera inputs exercise genuine service interfaces.
// This address-anchor diagnostic image is never executed.
extern "C" int __stdcall ProjectedVmDrawingProbe(int operation,RenderBatchView *renderer,
    AnimationVmView *vm,CameraView *camera)
{
    StageRuntime(&g_MainRuntime).activeCamera=camera;
    switch(operation)
    {
    case 0:return BuildBillboardAnimationVmQuad(vm);
    case 1:return PrepareProjectedAnimationVmTransform(renderer,vm);
    case 2:return DrawBillboardAnimationVm(renderer,vm);
    case 3:return DrawProjectedAnimationVm(renderer,vm);
    case 4:return DrawSceneAnimationVm(renderer,reinterpret_cast<SceneAnimationVmView *>(vm));
    }
    return 0;
}
