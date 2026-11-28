#include "SecondaryRibbonEmitter.hpp"
#include "SecondaryEffectFactory.hpp"
#include "SoundEffectEnqueue.hpp"

extern "C" unsigned int __stdcall SecondaryRibbonEmitterUpdateProbe(int operation,
    SceneAnimationVmView *vm, int type, const void *input, SecondaryEffectDescriptor *descriptor,
    StageTimerView *timer, int sound, float horizontal)
{
    if (operation == 1) return AdvanceStageTimer(timer);
    if (operation == 2) return CreateSecondaryRetainedEffect(type, input).value;
    if (operation == 3) { QueuePositionedSound(sound, horizontal); return 0; }
    if (operation == 4) { descriptor->update = UpdateSecondaryRibbonEmitter; return 0; }
    return UpdateSecondaryRibbonEmitter(vm);
}
