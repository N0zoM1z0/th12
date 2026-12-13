#include "SessionBombModes45Update.hpp"
#include "AnimationVmIdOffsetEvent.hpp"
#include "SoundEffectEnqueue.hpp"
void __stdcall SetSecondaryContactGraceTime(int frame);
extern "C" int __stdcall SessionBombMode4UpdateProbe(SessionVmOwner43c4View *owner,
    const AnimationVmId *id,int event,int mode,RenderBatchView *renderer)
{
    if(mode==0)return UpdateSessionBombMode4(owner);
    if(mode==1)SignalAnimationOffsetEvent(event,id);
    else if(mode==2)return reinterpret_cast<int>(FindAnimationVmById(renderer,*id));
    else if(mode==3) SetSecondaryContactGraceTime(event);
    else QueueMenuSound(event);
    return 0;
}
