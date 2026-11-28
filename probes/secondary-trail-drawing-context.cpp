#include "SecondaryTrailCallbacks.hpp"
#include "ScenePrimitives.hpp"

extern "C" int __stdcall SecondaryTrailDrawingProbe(int operation,SceneAnimationVmView *vm,
    RenderBatchView *renderer,const ScenePrimitivePoint *points,const unsigned int *colors,int count,
    int (__fastcall **draw)(SceneAnimationVmView *))
{
    if(operation==1) { renderer->ApplyAnimationVmWorldState(reinterpret_cast<AnimationVmView *>(vm));return 0; }
    if(operation==2) return DrawScenePolyline(points,colors,count);
    if(operation==3) { FlushRenderBatch(renderer);return 0; }
    if(operation==4) { *draw=DrawSecondaryTrailEffect;return 0; }
    return DrawSecondaryTrailEffect(vm);
}
