#include "SecondaryDamage.hpp"
#include "SecondaryShotFactory.hpp"
#include "SecondarySpecialDamageDispatch.hpp"
#include "AnimationVmEvents.hpp"
#include "SceneAnimationFactory.hpp"
#include "SessionHostState.hpp"
#include <math.h>
#pragma intrinsic(sin,cos)

namespace
{
struct DamageRectangle
{
    float left,top,right,bottom;
};
inline int AddDamage(int accumulated,int amount)
{
    return static_cast<int>(static_cast<unsigned int>(accumulated)+static_cast<unsigned int>(amount));
}
}

int __stdcall ComputeSecondaryDamage(const CameraVector *position,const CameraVector *size)
{
    SecondaryActorReferencesView *references=g_SecondaryActorReferences;
    SecondaryDamageOwnerView *owner=reinterpret_cast<SecondaryDamageOwnerView *>(references);
    if(owner->frame.current==owner->frame.previous) return 0;
    int damage=0;
    DamageRectangle target={
        static_cast<float>(position->x-size->x*0.5),
        static_cast<float>(position->y-size->y*0.5),
        static_cast<float>(position->x+size->x*0.5),
        static_cast<float>(position->y+size->y*0.5)};
    for(int index=0;index<256;++index)
    {
        SecondaryShotView *shot=&owner->shots[index];
        if(!shot->state || shot->state==2) continue;
        SecondaryShotDescriptor *descriptor=shot->descriptor;
        DamageRectangle box={
            static_cast<float>(shot->motion.position.x-shot->width*0.5),
            static_cast<float>(shot->motion.position.y-shot->height*0.5),
            static_cast<float>(shot->motion.position.x+shot->width*0.5),
            static_cast<float>(shot->motion.position.y+shot->height*0.5)};
        if(descriptor->type==2)
        {
            box.top=static_cast<float>(box.top-shot->height*0.5);
            box.bottom=static_cast<float>(box.bottom-shot->height*0.5);
        }
        // Only ordered outside comparisons reject a native overlap.
        if(box.top>target.bottom || target.right<box.left || target.top>box.bottom ||
            target.left>box.right || target.bottom<0.0f) continue;
        SecondaryShotHitCallback hit=descriptor->hit;
        if(hit && hit(references,shot,position)) continue;
        shot->hit=1;
        unsigned char type=shot->descriptor->type;
        if(type==2)
        {
            if(!shot->signaled)
            {
                SignalSecondaryAnimationEvent(AnimationVmId(shot->animationId),2);
                shot->signaled=1;
            }
            if(shot->time.IsNewMultiple(4)) damage=AddDamage(damage,shot->damage);
        }
        else if(type==4)
        {
            if(shot->time.IsNewMultiple(4)) damage=AddDamage(damage,shot->damage);
        }
        else damage=AddDamage(damage,shot->damage);
        descriptor=shot->descriptor;
        if(descriptor->type==2 || descriptor->type==4) continue;

        SceneAnimationVmView *oldVm=reinterpret_cast<SceneAnimationVmView *>(
            ClearMissingAnimationId(&shot->animationId));
        float rotation=oldVm->rotation.z;
        ReleaseSecondaryAnimation(AnimationVmId(shot->animationId));
        shot->animationId=0;
        descriptor=shot->descriptor;
        bool bonus=descriptor->type==3 &&
            static_cast<SessionVmOwner43c4View *>(g_SessionOwner43c4)->selectionGate!=0;
        int script=descriptor->hitScript+(bonus?6:5);
        shot->animationId=CreateSceneAnimationVmId(owner->file,script,23,NULL,0).value;
        if(bonus) damage=AddDamage(damage,shot->damage/3);
        SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(
            ClearMissingAnimationId(&shot->animationId));
        vm->flags.value|=4;
        vm->rotation.z=rotation;
        shot->motion.position.z=0.1f;
        shot->state=2;
        shot->motion.speed=static_cast<float>(shot->motion.speed*0.125);
        TranslateSecondaryDamagePosition(&vm->offset,&shot->motion.position);
    }
    damage=AddDamage(damage,ComputeSecondarySpecialDamage(position,size));
    for(int index=0;index<128;++index)
    {
        SecondaryDamageAreaView *area=&owner->areas[index];
        if(!(area->flags&1)) continue;
        if(area->time.current!=area->time.previous && area->time.current%area->period==0) continue;
        if(area->flags&2)
        {
            double dy=static_cast<double>(area->motion.position.y)-position->y;
            double dx=static_cast<double>(area->motion.position.x)-position->x;
            double squaredRadius=static_cast<double>(area->radius)*area->radius;
            float squaredDistance=static_cast<float>(dx*dx+dy*dy);
            if(squaredDistance>squaredRadius) continue;
        }
        else if(area->angle==0.0f)
        {
            double halfWidth=area->width*0.5,halfHeight=area->height*0.5;
            if(target.right<area->motion.position.x-halfWidth ||
                target.left>area->motion.position.x+halfWidth ||
                target.bottom<area->motion.position.y-halfHeight ||
                target.top>area->motion.position.y+halfHeight) continue;
        }
        else
        {
            float dx=position->x-area->motion.position.x;
            float dy=position->y-area->motion.position.y;
            float angle=-area->angle;
            float sine=static_cast<float>(sin(static_cast<double>(angle)));
            float cosine=static_cast<float>(cos(static_cast<double>(angle)));
            float x=static_cast<float>(static_cast<double>(dx)*cosine-static_cast<double>(dy)*sine);
            float y=static_cast<float>(static_cast<double>(dy)*cosine+static_cast<double>(dx)*sine);
            if(x+size->x*0.5 < -area->width*0.5 || x-size->x*0.5 > area->width*0.5 ||
                y+size->y*0.5 < -area->height*0.5 || y-size->y*0.5 > area->height*0.5) continue;
        }
        int amount=area->damage;
        damage=AddDamage(damage,amount);
        area->accumulated=AddDamage(area->accumulated,amount);
        if(area->accumulated>=area->limit) area->damage=0;
    }
    if(damage>=80) damage=80;
    else if(!damage) return 0;
    g_SecondaryActorScore=AddDamage(g_SecondaryActorScore,(damage/10+10)/10);
    if(g_SecondaryActorScore>=1000000000) g_SecondaryActorScore=999999999;
    return damage;
}
