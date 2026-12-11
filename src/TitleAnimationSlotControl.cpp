#include "TitleAnimationSlotControl.hpp"
#include "TitleSceneLifetime.hpp"
#include "AnimationVmEvents.hpp"

void __stdcall RetireTitleAnimationSlot(TitleSceneView *scene, int slot)
{
    unsigned int *ids = reinterpret_cast<unsigned int *>(scene->unknown2c8);
    SignalSecondaryAnimationEvent(AnimationVmId(ids[slot]), 1);
    ids[slot] = 0;
}

void __stdcall ExecuteTitleAnimationSlotEvent3(TitleSceneView *scene, int slot)
{
    unsigned int *ids = reinterpret_cast<unsigned int *>(scene->unknown2c8);
    SignalAndExecuteAnimationEvent(AnimationVmId(ids[slot]), 3);
}
