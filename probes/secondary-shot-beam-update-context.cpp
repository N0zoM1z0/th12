#include "SecondaryShotBeamUpdate.hpp"
#include "SecondaryShotFactory.hpp"
#include "AnimationVmEvents.hpp"
#include "SoundEffectEnqueue.hpp"

// Actual update callback shape and separate variable event/sound consumers.
extern "C" int __stdcall SecondaryShotBeamUpdateProbe(SecondaryActorReferencesView *owner,
    SecondaryShotView *shot, AnimationVmId id, short event, int sound, int operation)
{
    if (operation == 0) return UpdateSecondaryBeamShot(owner, shot);
    if (operation == 1) SignalSecondaryAnimationEvent(id, event);
    else if (operation == 2) RequestSoundEffectStop(sound);
    else shot->descriptor->update = UpdateSecondaryBeamShot;
    return 0;
}
