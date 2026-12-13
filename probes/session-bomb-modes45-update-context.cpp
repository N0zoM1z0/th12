#include "SessionBombModes45Update.hpp"
#include "AnimationVmIdOffsetEvent.hpp"
#include "SecondaryEffectFactory.hpp"
#include "SecondaryDamageAreas.hpp"
#include "Random.hpp"
#include "SessionActorRecordArea.hpp"
#include "SessionObjectListServices.hpp"
#include "SoundEffectEnqueue.hpp"
// Independent variable inputs retain the already reviewed service interfaces
// rather than specializing every provider to the two mode owners.
extern "C" int __stdcall SessionBombModes45UpdateProbe(SessionVmOwner43c4View *owner,
    const AnimationVmId *id,int event,int mode,RenderBatchView *renderer,
    RandomStateView *random,SecondaryActorReferencesView *reference,
    const CameraVector *position,float radius,float scalar)
{
    if(mode==0)return UpdateSessionBombMode4(owner);
    if(mode==1)return UpdateSessionBombMode5(owner);
    if(mode==2)SignalAnimationOffsetEvent(event,id);
    else if(mode==3)return reinterpret_cast<int>(FindAnimationVmById(renderer,*id));
    else if(mode==4)return RandomNext32(random);
    else if(mode==5)return reinterpret_cast<int>(CreateSecondaryCircularDamage(reference,position,radius,scalar,event,mode));
    else if(mode==6)return CreateSecondaryRetainedEffect(event,position).value;
    else if(mode==7)return CleanupSessionActorRecordsInCircle(position,radius,event,mode)+ApplyAreaToSessionObjects(position,radius,event,mode);
    else QueueMenuSound(event);
    return 0;
}
