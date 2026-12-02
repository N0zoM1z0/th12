#include "ActorPopupUpdate.hpp"

namespace
{
// Native 43DE10 expands the timer update locally, without initialization or
// an out-of-line call to 464A80. Keep the same near-one clock semantics.
inline void AdvancePopupTimer(SceneVmTimer &time)
{
    int previous = time.current;
    time.previous = previous;
    if (*time.scale > static_cast<double>(0.99f) && *time.scale < 1.01f)
    {
        time.current = static_cast<int>(static_cast<unsigned int>(previous) + 1);
        time.fraction = static_cast<float>(time.fraction + 1.0);
    }
    else
    {
        time.fraction += *time.scale;
        time.current = static_cast<int>(time.fraction);
    }
}
}

int UpdateActorInstructionPopups(ActorPopupDrawingOwner *owner)
{
    for (int index = 0; index < 13; ++index)
    {
        ActorInstructionPopup &popup = owner->popups[index];
        if (!popup.active) continue;
        popup.position.y -= g_AnimationTimeScale * 0.5;
        AdvancePopupTimer(popup.time);
        if (popup.time.current > 60) popup.active = 0;
    }
    return 1;
}
