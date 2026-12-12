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
inline int AddDamage(int accumulated,int amount)
{
    return static_cast<int>(static_cast<unsigned int>(accumulated)+static_cast<unsigned int>(amount));
}
}

int __stdcall ComputeSecondaryDamage(const CameraVector *position,const CameraVector *size)
{
    SecondaryActorReferencesView *references=g_SecondaryActorReferences;
    SecondaryDamageOwnerView *owner=reinterpret_cast<SecondaryDamageOwnerView *>(references);
    int damage=0;
    if(owner->frame.current==owner->frame.previous) return 0;
    CameraVector targetMaximum, targetMinimum;
    const double targetHalfWidth=size->x*0.5;
    targetMinimum.x=static_cast<float>(position->x-targetHalfWidth);
    const double targetHalfHeight=size->y*0.5;
    targetMinimum.y=static_cast<float>(position->y-targetHalfHeight);
    targetMaximum.x=static_cast<float>(position->x+targetHalfWidth);
    targetMaximum.y=static_cast<float>(position->y+targetHalfHeight);
    SecondaryShotView *shot=owner->shots;
    for(int left=256;left;--left,++shot)
    {
        if(!shot->state || shot->state==2) continue;
        SecondaryMotionView &motion=shot->motion;
        CameraVector boxMinimum, boxMaximum;
        const double halfWidth=shot->width*0.5;
        SecondaryShotDescriptor *descriptor=shot->descriptor;
        const unsigned char geometryType=descriptor->type;
        boxMinimum.x=static_cast<float>(motion.position.x-halfWidth);
        const double halfHeight=shot->height*0.5;
        boxMinimum.y=static_cast<float>(motion.position.y-halfHeight);
        boxMaximum.x=static_cast<float>(motion.position.x+halfWidth);
        boxMaximum.y=static_cast<float>(motion.position.y+halfHeight);
        if(geometryType==2)
        {
            // The beam shift reloads height after the first rounded bounds.
            const volatile float &liveHeight=shot->height;
            const double shift=liveHeight*0.5;
            boxMinimum.y=static_cast<float>(boxMinimum.y-shift);
            boxMaximum.y=static_cast<float>(boxMaximum.y-shift);
        }
        // Only ordered outside comparisons reject a native overlap.
        if(boxMinimum.y>targetMaximum.y || boxMinimum.x>targetMaximum.x || boxMaximum.y<targetMinimum.y ||
            boxMaximum.x<targetMinimum.x) continue;
        // The native beam and ordinary paths apply the same field-edge test
        // at separate gates, after accepting the rounded overlap.
        if(geometryType!=2 && targetMaximum.y<0.0f) continue;
        if(geometryType==2 && targetMaximum.y<0.0f) continue;
        SecondaryShotHitCallback hit=descriptor->hit;
        if(hit && hit(references,shot,position)) continue;
        descriptor=shot->descriptor;
        shot->hit=1;
        unsigned char type=descriptor->type;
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

        unsigned int &animationId=shot->animationId;
        SceneAnimationVmView *oldVm=reinterpret_cast<SceneAnimationVmView *>(
            ClearMissingAnimationId(&animationId));
        float rotation=oldVm->rotation.z;
        ReleaseSecondaryAnimation(AnimationVmId(animationId));
        animationId=0;
        descriptor=shot->descriptor;
        // Keep the three replacement paths and their result lifetimes distinct.
        if(descriptor->type!=3)
        {
            const AnimationVmId replacement=CreateSceneAnimationVmId(owner->file,descriptor->hitScript+5,23,NULL,0);
            animationId=replacement.value;
        }
        else if(static_cast<SessionVmOwner43c4View *>(g_SessionOwner43c4)->selectionGate)
        {
            const AnimationVmId replacement=CreateSceneAnimationVmId(owner->file,descriptor->hitScript+6,23,NULL,0);
            animationId=replacement.value;
            damage=AddDamage(damage,shot->damage/3);
        }
        else
        {
            const AnimationVmId replacement=CreateSceneAnimationVmId(owner->file,descriptor->hitScript+5,23,NULL,0);
            animationId=replacement.value;
        }
        SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(
            ClearMissingAnimationId(&animationId));
        vm->flags.value|=4;
        vm->rotation.z=rotation;
        motion.position.z=0.1f;
        shot->state=2;
        motion.speed=static_cast<float>(motion.speed*0.125);
        TranslateSecondaryDamagePosition(&motion.position,&vm->offset);
    }
    damage=AddDamage(damage,ComputeSecondarySpecialDamage(position,size));
    SecondaryDamageAreaView *area=owner->areas;
    for(int left=128;left;--left,++area)
    {
        if(!(area->flags&1)) continue;
        if(area->time.current!=area->time.previous && area->time.current%area->period==0) continue;
        if(!(area->flags&2))
        {
            if(area->angle==0.0f)
            {
                const double halfWidth=area->width*0.5;
                if(area->motion.position.x-halfWidth>targetMaximum.x ||
                    area->motion.position.x+halfWidth<targetMinimum.x) continue;
                const double halfHeight=area->height*0.5;
                if(area->motion.position.y-halfHeight>targetMaximum.y ||
                    area->motion.position.y+halfHeight<targetMinimum.y) continue;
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
                const double halfWidth=size->x*0.5;
                if(-area->width*0.5 > x+halfWidth || area->width*0.5 < x-halfWidth) continue;
                const double halfHeight=size->y*0.5;
                if(-area->height*0.5 > y+halfHeight || area->height*0.5 < y-halfHeight) continue;
            }
        }
        else
        {
            double dy=static_cast<double>(area->motion.position.y)-position->y;
            double dx=static_cast<double>(area->motion.position.x)-position->x;
            double squaredRadius=static_cast<double>(area->radius)*area->radius;
            float squaredDistance=static_cast<float>(dx*dx+dy*dy);
            if(squaredDistance>squaredRadius) continue;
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
