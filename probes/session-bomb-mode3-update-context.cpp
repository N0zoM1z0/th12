#include "SessionBombMode2Sweep.hpp"
#include "AnimationVmIdOffsetEvent.hpp"

// The existing offset-event adapter supplies a variable event use alongside
// the mode's event-1 calls, avoiding a constant-only event specialization.
extern "C" int __stdcall SessionBombMode3UpdateProbe(SessionVmOwner43c4View *owner,
    const AnimationVmId *id, int event, int mode)
{
    if(mode)
    {
        SignalAnimationOffsetEvent(event,id);
        return 0;
    }
    return UpdateSessionBombMode3(owner);
}
