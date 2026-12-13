#include "SessionBombModes45Update.hpp"
#include "SessionOwner43c4Sweep.hpp"
#include "SessionBombMode5Area.hpp"
#include "SessionRectangleSweepWrappers.hpp"
#include "AnimationVmEvents.hpp"
#include "SecondaryDamageAreas.hpp"
#include "SecondaryEffectFactory.hpp"
#include "SecondaryInstructionPresentation.hpp"
#include "RecordPolarPairs.hpp"
#include "SceneTransitionCreation.hpp"
#include "SoundEffectEnqueue.hpp"
#include <string.h>
#include <new>

void __stdcall SetSecondaryContactGraceTime(int frame);

int __stdcall UpdateSessionBombMode4(SessionVmOwner43c4View *owner)
{
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch,AnimationVmId(owner->animationIds[0])));
    if(!vm)owner->animationIds[0]=0;
    SetSecondaryContactGraceTime(40);
    if(!vm)return -1;
    if(owner->firstTime.current>=240)
    {
        SignalSecondaryAnimationEvent(AnimationVmId(owner->animationIds[0]),1);
        SignalSecondaryAnimationEvent(AnimationVmId(owner->animationIds[2]),1);
        owner->animationIds[0]=0;
        QueueMenuSound(46);
        return 0;
    }
    SweepSessionFullRectangle();
    reinterpret_cast<SessionOwner43c4SweepFields *>(owner)->value514=vm->scaleY;
    return 0;
}

int __stdcall UpdateSessionBombMode5(SessionVmOwner43c4View *owner)
{
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch,AnimationVmId(owner->animationIds[0])));
    if(!vm)owner->animationIds[0]=0;
    SetSecondaryContactGraceTime(40);
    if(!vm)
    {
        SignalSecondaryAnimationEvent(AnimationVmId(owner->animationIds[2]),1);
        owner->animationIds[0]=0;
        return -1;
    }
    SessionOwner43c4SweepFields &fields=*reinterpret_cast<SessionOwner43c4SweepFields *>(owner);
    if(owner->firstTime.current==180)
    {
        QueueMenuSound(6);
        SceneTransitionView *transition=new SceneTransitionView;
        if(transition)
        {
            memset(transition,0,sizeof(*transition));
            transition->flags|=2u;
            InitializeSceneTransition(transition,8,4,1,60,10,70);
        }
    }
    if(owner->firstTime.current==0)
        CreateSecondaryCircularDamage(g_SecondaryActorReferences,&fields.position,16.0f,
            0.35555556416511536f,180,13);
    else if(owner->firstTime.current==180)
        CreateSecondaryCircularDamage(g_SecondaryActorReferences,&fields.position,80.0f,20.0f,100,80);

    if(owner->firstTime.current<250)
    {
        if(owner->firstTime.current>=30)
        {
            float unit=static_cast<float>(static_cast<float>(RandomNext32(&g_TextRandomState))*(1.0/4294967296.0));
            float extent=vm->scaleX;
            float distance=extent*unit;
            CameraVector position;
            reinterpret_cast<PolarPair004092F0 *>(&position)->SetPolar(ActorInstructionRandomAngle(),distance);
            position.x=position.x+fields.position.x;
            position.y=fields.position.y+position.y;
            position.z=static_cast<float>(fields.position.z+0.0);
            position.x=static_cast<float>(position.x+32.0+192.0);
            position.y=static_cast<float>(position.y+16.0);
            AnimationVmId id=CreateSecondaryRetainedEffect(5,&position);
            SceneAnimationVmView *effect=reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,id));
            effect->flags.value=(effect->flags.value&0xffffff3f)|0x20;
        }
    }
    else
    {
        float unit=static_cast<float>(static_cast<float>(RandomNext32(&g_TextRandomState))*(1.0/2147483648.0)-1.0);
        CameraVector position;
        position.x=static_cast<float>(unit*192.0);
        unit=static_cast<float>(static_cast<float>(RandomNext32(&g_TextRandomState))*(1.0/4294967296.0));
        position.y=static_cast<float>(unit*448.0);
        position.z=0;
        position.x=static_cast<float>(position.x+32.0+192.0);
        position.y=static_cast<float>(position.y+16.0);
        AnimationVmId id=CreateSecondaryRetainedEffect(5,&position);
        SceneAnimationVmView *effect=reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch,id));
        effect->flags.value=(effect->flags.value&0xffffff3f)|0x20;
    }
    if(owner->firstTime.current>=400)
    {
        SignalSecondaryAnimationEvent(AnimationVmId(owner->animationIds[0]),1);
        SignalSecondaryAnimationEvent(AnimationVmId(owner->animationIds[2]),1);
        owner->animationIds[0]=0;
        return 0;
    }
    SweepSessionBombMode5(owner);
    fields.value514=vm->scaleY;
    return 0;
}
