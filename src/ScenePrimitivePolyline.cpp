#include "ScenePrimitives.hpp"
using namespace ScenePrimitives;

int __stdcall DrawScenePolyline(const ScenePrimitivePoint *points,const unsigned int *colors,int count)
{
    RenderBatchView *renderer=g_RenderBatch;
    ScenePrimitiveRendererView *buffer=Buffer(renderer);
    ScenePrimitiveVertex *v=buffer->next;
    if(v+count+1<reinterpret_cast<ScenePrimitiveVertex *>(&buffer->next))
    {
        for(int i=0;i<count;++i)
        {
            v[i].position.x=points[i].x;v[i].position.y=points[i].y;
            v[i].z=0;v[i].rhw=1;v[i].color=colors[i];
        }
        SelectDiffuse(renderer);
        Device()->DrawPrimitiveUP(D3DPT_LINESTRIP,count-1,buffer->next,sizeof(ScenePrimitiveVertex));
        buffer->next+=count;
        ++renderer->drawCalls;
    }
    return 0;
}
