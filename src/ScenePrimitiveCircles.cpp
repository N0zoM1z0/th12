#include "ScenePrimitives.hpp"
using namespace ScenePrimitives;

int __stdcall DrawScenePrimitive15(RenderBatchView *renderer,unsigned int center,float x,float y,float radius,float angle,int count,unsigned int edge)
{
    ScenePrimitiveVertex *v=Buffer(renderer)->next;
    v->position.x=x;v->position.y=y;v->color=center;v->z=0;v->rhw=1;
    ++v;
    float step=static_cast<float>(static_cast<double>(6.28318530717958647692f)/count);
    for(int remaining=count+1;remaining>0;--remaining,++v)
    {
        v->position.SetPolar(angle,radius);
        v->color=edge;
        v->position.x=v->position.x+x;v->position.y=y+v->position.y;
        v->z=0;v->rhw=1;
        angle=AddAngles(angle,step);
    }
    FlushRenderBatch(g_RenderBatch);
    Device()->SetRenderState(D3DRS_ZWRITEENABLE,FALSE);
    SelectDiffuse(renderer);
    Device()->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,count,Buffer(renderer)->next,sizeof(ScenePrimitiveVertex));
    ++renderer->drawCalls;
    Buffer(renderer)->next+=count+2;
    return 0;
}

int __stdcall DrawScenePrimitive16(RenderBatchView *renderer,float x,float y,float radius,float angle,int count,unsigned int color)
{
    ScenePrimitiveRendererView *buffer=Buffer(renderer);
    ScenePrimitiveVertex *v=buffer->next;
    if(v+count+1<reinterpret_cast<ScenePrimitiveVertex *>(&buffer->next))
    {
        // Preserve the original submission count and a separate live angle.
        float currentAngle=angle;
        float step=static_cast<float>(static_cast<double>(6.28318530717958647692f)/count);
        int remaining=count+1;
        if(remaining>0)
        {
            do
            {
                v->position.SetPolar(currentAngle,radius);
                v->color=color;
                v->position.x=x+v->position.x;v->position.y=v->position.y+y;
                v->z=0;v->rhw=1;
                ++v;
                currentAngle=AddAngles(currentAngle,step);
            }while(--remaining);
        }
        SelectDiffuse(renderer);
        Device()->DrawPrimitiveUP(D3DPT_LINESTRIP,count,buffer->next,sizeof(ScenePrimitiveVertex));
        buffer->next+=count+1;
        ++renderer->drawCalls;
    }
    return 0;
}
