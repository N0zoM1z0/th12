#include "SecondaryShotBurstUpdate.hpp"
#include "SecondaryDamageAreas.hpp"
#include "AnimationVmEvents.hpp"

int __fastcall UpdateSecondaryBurstShot(SecondaryActorReferencesView *,
    SecondaryShotView *shot)
{
    if(shot->state==2) return 0;
    if(shot->motion.speed>0.0f)
    {
        shot->motion.speed=static_cast<float>(shot->motion.speed-
            static_cast<double>(0.1f));
        return 0;
    }
    shot->state=2;
    SignalSecondaryAnimationEvent(AnimationVmId(shot->animationId),2);
    CreateSecondaryCircularDamage(g_SecondaryActorReferences,&shot->motion.position,
        12.0f,1.4f,15,4);
    return 0;
}
