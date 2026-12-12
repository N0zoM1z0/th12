#include "SessionBombAction.hpp"
#include "SessionReferencesDrawing.hpp"
#include "SoundEffectEnqueue.hpp"

extern "C" int __stdcall SessionBombActionProbe(int operation,
    SessionReferencesLifetimePrefixView *owner, int sound, float x)
{
    switch (operation)
    {
    case 0: return BeginSessionBombAction();
    case 1: return UpdateSessionReferences(owner);
    default: QueuePositionedSound(sound,x); return 0;
    }
}
