#include "SecondaryShotBurst.hpp"
#include "SecondaryDamageAreas.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmEvents.hpp"
#include "Random.hpp"

// Actual lower-service inputs and callback installation retain general
// contracts in this isolated image. Never execute its diagnostic anchors.
extern "C" int __stdcall SecondaryShotBurstProbe(int operation,
    SecondaryActorReferencesView *owner,SecondaryShotView *shot,const CameraVector *position,
    SecondaryShotDescriptor *descriptor,int argument,RandomStateView *random,
    RenderBatchView *renderer,AnimationVmId id,void *file,int script,int layer,
    unsigned int flags,float radius,float scalar,int frame,int damage,short event)
{
    if(operation==1) return CreateSecondaryShot(owner,position,descriptor,argument);
    if(operation==2) return RandomNext32(random);
    if(operation==3) return FindAnimationVmById(renderer,id)!=NULL;
    if(operation==4) return CreateSceneAnimationVmId(file,script,layer,position,flags).value;
    if(operation==5)
        return CreateSecondaryCircularDamage(owner,position,radius,scalar,frame,damage)!=NULL;
    if(operation==6) {SignalSecondaryAnimationEvent(id,event);return 0;}
    if(operation==7)
    {
        descriptor->hit=EmitSecondaryShotHitBurst;
        descriptor->update=UpdateSecondaryBurstShot;
        return 0;
    }
    return EmitSecondaryShotHitBurst(owner,shot,position);
}
