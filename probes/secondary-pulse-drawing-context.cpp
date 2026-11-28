#include "SecondaryPulseEffect.hpp"
#include "ScenePrimitives.hpp"

extern "C" int __stdcall SecondaryPulseDrawingProbe(int operation,SceneAnimationVmView *vm,
    RenderBatchView *renderer,unsigned int center,float x,float y,float radius,float angle,
    int count,unsigned int edge,int (__fastcall **draw)(SceneAnimationVmView *))
{
    if(operation==1) { renderer->ApplyAnimationVmWorldState(reinterpret_cast<AnimationVmView *>(vm));return 0; }
    if(operation==2) return DrawScenePrimitive15(renderer,center,x,y,radius,angle,count,edge);
    if(operation==3) { FlushRenderBatch(renderer);return 0; }
    if(operation==4) { *draw=DrawSecondaryPulseEffect;return 0; }
    return DrawSecondaryPulseEffect(vm);
}
