#include "SecondaryShotAlignmentUpdate.hpp"
#include "SecondaryShotFactory.hpp"
#include "AnimationVmEvents.hpp"
#include "StageTween.hpp"

// Preserve the true callback ABI and independently observed helper signatures.
extern "C" int __stdcall SecondaryShotAlignmentUpdateProbe(SecondaryActorReferencesView *owner,
    SecondaryShotView *shot, AnimationVmId id, short event, int operation)
{
    if (operation == 0) return UpdateSecondaryAlignmentShot(owner, shot);
    if (operation == 1) SignalSecondaryAnimationEvent(id, event);
    else if (operation == 2) SetStageTimer(&shot->time, operation);
    else shot->descriptor->update = UpdateSecondaryAlignmentShot;
    return 0;
}
