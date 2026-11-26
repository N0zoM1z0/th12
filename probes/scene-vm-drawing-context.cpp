#include "SceneAnimationVmDrawing.hpp"
// Independent genuine receiver/VM/count inputs preserve helper interfaces.
// This address-anchor diagnostic image is never executed.
extern "C" int __stdcall SceneVmDrawingProbe(int operation,RenderBatchView *renderer,
    SceneAnimationVmView *vm,RenderVertex *vertices,unsigned int count,MainRuntimeView *runtime,CameraVector *position)
{
    switch(operation)
    {
    case 0:return DrawSceneAnimationVm(renderer,vm);
    case 1:return DrawSceneAnimationVertexStrip(renderer,vm,vertices,count);
    case 2:return DrawSceneAnimationVertexFan(renderer,vm,vertices,count);
    case 3:*position=GetSceneAnimationPosition(vm);break;
    case 4:return EnableRuntimeFog(runtime);
    case 5:return DisableRuntimeFog(runtime);
    case 6:return DrawSceneAnimationLayer(renderer,static_cast<int>(count));
    }
    return 0;
}
