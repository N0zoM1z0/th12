#include "SessionBombAction.hpp"
#include "SessionBombMode2Sweep.hpp"
extern "C" int __stdcall SessionBombModes23Probe(SessionVmOwner43c4View *owner,int mode)
{
    if(mode==0) return StartSessionBombMode2(owner);
    if(mode==1) return StartSessionBombMode3(owner);
    if(mode==2) return UpdateSessionBombMode2(owner);
    return UpdateSessionBombMode3(owner);
}
