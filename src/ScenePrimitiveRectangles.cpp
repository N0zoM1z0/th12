#include "ScenePrimitives.hpp"
#include <math.h>
using namespace ScenePrimitives;

namespace
{
__forceinline void RectanglePositions(ScenePrimitiveVertex *v,float x,float y,float width,float height,float angle)
{
    float sine,cosine;
    if(angle==0){sine=0;cosine=1;}
    else{cosine=static_cast<float>(cos(static_cast<double>(angle)));sine=static_cast<float>(sin(static_cast<double>(angle)));}
    float w=static_cast<float>(width*0.5),h=static_cast<float>(height*0.5);
    v[0].position.x=x+(w*cosine-h*sine);
    v[0].position.y=cosine*h+sine*w+y;
    v[0].z=0;
    v[1].position.x=x-(sine*h+cosine*w);
    v[1].position.y=y+(cosine*h-sine*w);
    v[1].z=0;
    v[2].position.x=sine*h+cosine*w+x;
    v[2].position.y=(sine*w-cosine*h)+y;
    v[2].z=0;
    v[3].position.x=(sine*h-cosine*w)+x;
    v[3].position.y=y-(sine*w+cosine*h);
    v[3].z=0;
}
}

int __stdcall DrawScenePrimitive14(RenderBatchView *renderer,unsigned int color,float x,float y,float width,float height,float angle)
{
    ScenePrimitiveVertex *v=Buffer(renderer)->next;
    RectanglePositions(v,x,y,width,height,angle);
    v[3].color=v[2].color=v[1].color=v[0].color=color;
    v[3].rhw=v[2].rhw=v[1].rhw=v[0].rhw=1;
    FlushRenderBatch(g_RenderBatch);
    Device()->SetRenderState(D3DRS_ZWRITEENABLE,FALSE);
    SelectDiffuse(renderer);
    Device()->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,Buffer(renderer)->next,sizeof(ScenePrimitiveVertex));
    Buffer(renderer)->next+=4;
    ++renderer->drawCalls;
    return 0;
}

int __stdcall DrawScenePrimitive18(RenderBatchView *renderer,unsigned int first,unsigned int second,float x,float y,float width,float height,float angle)
{
    ScenePrimitiveVertex *v=Buffer(renderer)->next;
    RectanglePositions(v,x,y,width,height,angle);
    v[2].color=v[0].color=first;
    v[3].color=v[1].color=second;
    v[3].rhw=v[2].rhw=v[1].rhw=v[0].rhw=1;
    FlushRenderBatch(g_RenderBatch);
    Device()->SetRenderState(D3DRS_ZWRITEENABLE,FALSE);
    SelectDiffuse(renderer);
    Device()->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,Buffer(renderer)->next,sizeof(ScenePrimitiveVertex));
    Buffer(renderer)->next+=4;
    ++renderer->drawCalls;
    return 0;
}

int __stdcall DrawScenePrimitive19(RenderBatchView *renderer,unsigned int color,float x,float y,float width,float height,float angle)
{
    unsigned int outer=((color>>1)&0x7f000000)|(color&0xffffff);
    DrawScenePrimitive14(renderer,outer,x,y,width+1,height+1,angle);
    DrawScenePrimitive14(renderer,color,x,y,width,height,angle);
    return 0;
}

int __stdcall DrawScenePrimitive20(RenderBatchView *renderer,unsigned int first,unsigned int second,float x,float y,float width,float height,float angle)
{
    unsigned int outerFirst=((first>>1)&0x7f000000)|(first&0xffffff);
    unsigned int outerSecond=((second>>1)&0x7f000000)|(second&0xffffff);
    DrawScenePrimitive18(renderer,outerFirst,outerSecond,x,y,width+1,height+1,angle);
    DrawScenePrimitive18(renderer,first,second,x,y,width,height,angle);
    return 0;
}
