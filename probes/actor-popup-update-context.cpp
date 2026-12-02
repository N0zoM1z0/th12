#include "ActorPopupUpdate.hpp"

// Address-taking preserves the actual registered callback's public convention;
// the ordinary source updater's native EAX receiver must emerge from LTCG.
extern "C" int __stdcall ActorPopupUpdateProbe(ActorPopupDrawingOwner *first,
    ActorPopupDrawingOwner *second, int (__fastcall **callback)(void *))
{
    *callback = ActorPopupUpdateCallback;
    int result = UpdateActorInstructionPopups(first);
    return result + ActorPopupUpdateCallback(second);
}
