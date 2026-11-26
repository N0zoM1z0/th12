#include "StageSceneMeshConstruction.hpp"
#include <stdlib.h>

AnimationVmId __stdcall CreateStageMeshRow(int columns)
{
    AnimationVmId id=CreateSceneAnimationVmId(StageMeshRuntime().animationFile,0x51,0x1c,0,0);
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,id));
    if(!vm) id.value=0;
    StageMeshVmView &row=StageMeshVm(vm);
    row.vertices=static_cast<RenderVertex *>(malloc(static_cast<size_t>(columns)*2*sizeof(RenderVertex)));
    if(columns>2)
    {
        row.flags=(row.flags&0xf67fffffu)|0x06000000u;
        row.pointCount=columns;
        RenderVertex *vertex=row.vertices;
        int count=static_cast<int>(static_cast<unsigned int>(columns)*2);
        if(count>0)
        {
            do
            {
                vertex->z=0.0f;
                vertex->rhw=1.0f;
                vertex->color=0xffffffff;
                ++vertex;
            } while(--count);
        }
    }
    else row.flags&=0xf07fffffu;
    return id;
}
