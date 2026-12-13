#include "SecondaryDamageAreas.hpp"
#include "StageTimerFrame.hpp"
#include <string.h>

SecondaryDamageAreaView *__stdcall CreateSecondaryCircularDamage(
    SecondaryActorReferencesView *owner,const CameraVector *position,
    float radius,float scalar,int frame,int damage)
{
    SecondaryDamageAreasView *areas=reinterpret_cast<SecondaryDamageAreasView *>(owner);
    SecondaryDamageAreaView *area=areas->records;
    for(int index=0;index<128;++index,++area)
    {
        if(area->flags&1) continue;
        memset(area,0,sizeof(*area));
        area->flags|=3;
        // The native producer clears the area, then resets its motion block.
        memset(&area->motion,0,sizeof(area->motion));
        area->motion.position=*position;
        area->radius=radius;
        area->scalar=scalar;
        AssignStageTimerFrame(&area->time,frame);
        area->damage=damage;
        area->accumulated=0;
        area->limit=999999;
        area->period=4;
        return area;
    }
    return area;
}
