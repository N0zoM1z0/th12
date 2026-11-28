#include "SecondaryShotBurstUpdate.hpp"
#include "SecondaryShotFactory.hpp"
#include "SecondaryDamageAreas.hpp"
#include "AnimationVmEvents.hpp"

// Independent real service inputs and descriptor callback installation keep
// general contracts in this isolated context. Never execute the anchor image.
extern "C" int __stdcall SecondaryShotBurstUpdateProbe(int operation,
    SecondaryActorReferencesView *owner,SecondaryShotView *shot,
    const CameraVector *position,float radius,float scalar,int frame,int damage,
    AnimationVmId id,short event,RenderBatchView *renderer,SecondaryShotDescriptor *descriptor)
{
    if(operation==1)
        return CreateSecondaryCircularDamage(owner,position,radius,scalar,frame,damage)!=NULL;
    if(operation==2) {SignalSecondaryAnimationEvent(id,event);return 0;}
    if(operation==3) return FindAnimationVmById(renderer,id)!=NULL;
    if(operation==4) {descriptor->update=UpdateSecondaryBurstShot;return 0;}
    return UpdateSecondaryBurstShot(owner,shot);
}
