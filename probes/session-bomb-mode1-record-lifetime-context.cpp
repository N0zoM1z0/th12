#include "SessionBombMode1Records.hpp"
#include "AnimationVmIdOffsetEvent.hpp"
#include "SecondaryDamageAreas.hpp"
// Preserve independent owner/area inputs and the variable event adapter.
extern "C" void __stdcall SessionBombMode1RecordLifetimeProbe(SessionBombMode1Record *record,
    const CameraVector *origin,int index,const AnimationVmId *id,int mode,
    SecondaryActorReferencesView *references,float radius,float scalar,int frame,int damage)
{
    if(mode==0) InitializeSessionBombMode1Record(record,origin,index);
    else if(mode==1) FinishSessionBombMode1Record(record);
    else if(mode==2) SignalAnimationOffsetEvent(index,id);
    else CreateSecondaryCircularDamage(references,origin,radius,scalar,frame,damage);
}
