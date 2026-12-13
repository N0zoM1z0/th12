#include "SessionBombAction.hpp"
#include "SessionBombMode1Records.hpp"
#include "AnimationVmIdOffsetEvent.hpp"
extern "C" int __stdcall SessionBombMode1OwnerProbe(SessionVmOwner43c4View *owner,
    const AnimationVmId *id,int mode,int event)
{
    if(mode==0) return StartSessionBombMode1(owner);
    if(mode==1) return UpdateSessionBombMode1(owner);
    if(mode==2) return EnterSessionOwner43c4Selection(owner);
    SignalAnimationOffsetEvent(event,id);
    return 0;
}
