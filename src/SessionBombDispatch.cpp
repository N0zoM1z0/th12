#include "SessionOwner43c4Initialization.hpp"
#include "SessionOwner43c4Sweep.hpp"
#include "SessionBombMode1Records.hpp"
#include "SessionBombMode2Sweep.hpp"
#include "SessionBombModes45Update.hpp"
#include "SessionHostState.hpp"
#include "StageTween.hpp"

__declspec(noinline) int __stdcall UpdateSessionBombAction(SessionVmOwner43c4View *owner)
{
    switch(owner->selectionGate)
    {
    case 0:
        return 1;
    case 1:
        switch(g_SessionHostSecondarySelection+g_SessionHostPrimarySelection*2)
        {
        case 0:
            if(UpdateSessionOwner43c4Sweep(owner)) { owner->selectionGate=0; return 1; }
            break;
        case 1:
            if(UpdateSessionBombMode1(owner)) { owner->selectionGate=0; return 1; }
            break;
        case 2:
            if(UpdateSessionBombMode2(owner)) { owner->selectionGate=0; return 1; }
            break;
        case 3:
            if(UpdateSessionBombMode3(owner)) { owner->selectionGate=0; return 1; }
            break;
        case 4:
            if(UpdateSessionBombMode4(owner)) { owner->selectionGate=0; return 1; }
            break;
        case 5:
            if(UpdateSessionBombMode5(owner)) { owner->selectionGate=0; return 1; }
            break;
        }
        break;
    }
    AdvanceStageTimer(&owner->firstTime);
    return 1;
}

int __fastcall SessionOwner43c4UpdateCallback(void *context)
{
    return UpdateSessionBombAction(static_cast<SessionVmOwner43c4View *>(context));
}

int __fastcall SessionOwner43c4DrawCallback(void *)
{
    return 1;
}
