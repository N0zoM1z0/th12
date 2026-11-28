#include "SecondaryDamage.hpp"
#include "SecondaryShotBurst.hpp"
#include "SecondarySpecialDamageDispatch.hpp"
#include "AnimationVmEvents.hpp"
#include "SceneAnimationFactory.hpp"
#include "Random.hpp"

// Real independent service inputs retain general contracts while the new
// consumer is compared. This diagnostic address-anchor image is never run.
extern "C" int __stdcall SecondaryDamageProbe(int operation,
    SecondaryActorReferencesView *owner,SecondaryShotView *shot,
    const CameraVector *position,const CameraVector *size,SecondaryShotDescriptor *descriptor,
    int argument,RandomStateView *random,RenderBatchView *renderer,AnimationVmId id,
    void *file,int script,int layer,unsigned int flags,float radius,float scalar,
    int frame,int amount,short event,SecondaryDamageTimerView *timer,int period,
    CameraVector *out,unsigned int *idPointer,SecondarySpecialDamageView *special)
{
    switch(operation)
    {
    case 1: return EmitSecondaryShotHitBurst(owner,shot,position);
    case 2: return CreateSecondaryShot(owner,position,descriptor,argument);
    case 3: return RandomNext32(random);
    case 4: return FindAnimationVmById(renderer,id)!=NULL;
    case 5: return CreateSceneAnimationVmId(file,script,layer,position,flags).value;
    case 6: SignalSecondaryAnimationEvent(id,event);return 0;
    case 7: return CreateSecondaryCircularDamage(owner,position,radius,scalar,frame,amount)!=NULL;
    case 8: return timer->IsNewMultiple(period);
    case 9: TranslateSecondaryDamagePosition(out,position);return 0;
    case 10: return ClearMissingAnimationId(idPointer)!=NULL;
    case 11: ReleaseSecondaryAnimation(id);return 0;
    case 12: return ComputeSecondarySpecialDamage(position,size);
    case 13: descriptor->hit=EmitSecondaryShotHitBurst;descriptor->update=UpdateSecondaryBurstShot;return 0;
    case 14: return special->RectangleDamage(position,size);
    case 15: return special->SweepDamage(position);
    case 16: return SecondaryNonnegativeYDamage(position);
    default: return ComputeSecondaryDamage(position,size);
    }
}
