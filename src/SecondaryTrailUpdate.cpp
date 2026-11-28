#include "SecondaryTrailEffect.hpp"
#include "StageSceneObjects.hpp"
#include "AngleMath.hpp"

int __fastcall UpdateSecondaryTrailEffect(SceneAnimationVmView *vm)
{
    SecondaryTrailEffectView *effect=static_cast<SecondaryTrailEffectView *>(vm->generatedVertices);
    int count=effect->time.current;
    if(count>=16) return 1;
    if(count!=effect->time.previous)
    {
        for(int index=0;index<count;++index)
        {
            unsigned char &alpha=effect->colors[index].bytes.alpha;
            if(alpha>=16) alpha-=16;
            else alpha=0;
        }
        float unit=static_cast<float>(static_cast<float>(RandomNext32(&g_TextRandomState))*
            (1.0/4294967296.0));
        float radius=static_cast<float>(unit*8.0+8.0);
        SecondaryTrailPoint *point=&effect->points[count];
        point->Set(effect->angle,radius);
        point->x=effect->points[count-1].x+point->x;
        point->y=effect->points[count-1].y+point->y;
        float signedUnit=static_cast<float>(static_cast<float>(RandomNext32(&g_TextRandomState))*
            (1.0/2147483648.0)-1.0);
        float angle=static_cast<float>(signedUnit*static_cast<double>(3.14159265358979323846f));
        float delta=static_cast<float>(angle/10.0);
        effect->angle=AddAngles(effect->angle,delta);
    }
    StageTimerView &time=effect->time;
    time.previous=time.current;
    if(*time.scale>static_cast<double>(0.99f) && *time.scale<1.01f)
    {
        time.current=static_cast<int>(static_cast<unsigned int>(time.current)+1);
        time.fraction=static_cast<float>(time.fraction+1.0);
    }
    else
    {
        time.fraction=static_cast<float>(*time.scale+time.fraction);
        time.current=static_cast<int>(time.fraction);
    }
    return 0;
}
