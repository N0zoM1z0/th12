#include "SessionBombAction.hpp"
#include "SessionDistortion.hpp"
#include "SessionReferencesLifetime.hpp"
#include "SessionHostState.hpp"
#include "SoundEffectEnqueue.hpp"

namespace
{
struct BombActionFields
{
    unsigned char unknown000[0x51c];
    int distortionActive;
};
typedef char BombActionLayout[(offsetof(BombActionFields, distortionActive)==0x51c &&
    offsetof(SessionVmOwner43c4View, firstTime)==0x14 &&
    offsetof(SessionVmOwner43c4View, selectionGate)==0x3c)?1:-1];
}

int __cdecl BeginSessionBombAction()
{
    SessionVmOwner43c4View *owner = static_cast<SessionVmOwner43c4View *>(g_SessionOwner43c4);
    if (owner->selectionGate) return -1;
    owner->selectionGate = 1;
    owner->firstTime.SetFrame(-1);
    SessionDistortionFields *gate = reinterpret_cast<SessionDistortionFields *>(g_StageDistortionGate);
    if ((gate->flags & 1) && gate->time.current >= 60)
        reinterpret_cast<BombActionFields *>(owner)->distortionActive = 1;
    else
        reinterpret_cast<BombActionFields *>(owner)->distortionActive = 0;
    QueuePositionedSound(46,
        reinterpret_cast<SessionReferencesLifetimePrefixView *>(g_SecondaryActorReferences)->position.x);
    switch (g_SessionHostSecondarySelection + g_SessionHostPrimarySelection * 2)
    {
    case 0: StartSessionBombMode0(owner); return 0;
    case 1: StartSessionBombMode1(owner); return 0;
    case 2: StartSessionBombMode2(owner); return 0;
    case 3: StartSessionBombMode3(owner); return 0;
    case 4: StartSessionBombMode4(owner); return 0;
    case 5: StartSessionBombMode5(owner); return 0;
    }
    return 0;
}
