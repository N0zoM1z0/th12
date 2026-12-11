#include "TitleAnimationSlotControl.hpp"
#include "TitleSceneLifetime.hpp"
#include "AnimationVmEvents.hpp"

// Independent event and renderer inputs preserve the real helper interfaces.
extern "C" int __stdcall TitleAnimationSlotControlProbe(int kind, TitleSceneView *scene,
    int slot, unsigned int id, short event, RenderBatchView *renderer)
{
    switch (kind)
    {
    case 0: RetireTitleAnimationSlot(scene, slot); break;
    case 1: ExecuteTitleAnimationSlotEvent3(slot, scene); break;
    case 2: SignalSecondaryAnimationEvent(AnimationVmId(id), event); break;
    case 3: SignalAndExecuteAnimationEvent(AnimationVmId(id), event); break;
    case 4: return reinterpret_cast<int>(FindAnimationVmById(renderer, AnimationVmId(id)));
    }
    return 0;
}
