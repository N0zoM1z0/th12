#include "ScenePrimitives.hpp"
// Diagnostic address-anchor producer only; never run this image.
extern "C" int __stdcall ScenePrimitivesProbe(int operation,RenderBatchView *renderer,
    unsigned int first,unsigned int second,float x,float y,float width,float height,float angle,
    int count,const ScenePrimitivePoint *points,const unsigned int *colors,ScenePrimitivePoint *output)
{
    switch(operation)
    {
    case 0:return DrawScenePrimitive14(renderer,first,x,y,width,height,angle);
    case 1:return DrawScenePrimitive18(renderer,first,second,x,y,width,height,angle);
    case 2:return DrawScenePrimitive19(renderer,first,x,y,width,height,angle);
    case 3:return DrawScenePrimitive20(renderer,first,second,x,y,width,height,angle);
    case 4:return DrawScenePrimitive15(renderer,first,x,y,width,angle,count,second);
    case 5:return DrawScenePrimitive16(renderer,x,y,width,angle,count,first);
    case 6:return DrawScenePolyline(points,colors,count);
    case 7:output->SetPolar(angle,width);return 0;
    }
    return 0;
}
