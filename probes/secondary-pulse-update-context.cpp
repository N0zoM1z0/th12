#include "SecondaryPulseEffect.hpp"
#include "SecondaryEffectFactory.hpp"

extern "C" int __stdcall SecondaryPulseUpdateProbe(int operation,SceneAnimationVmView *vm,
    int type,const void *input,SecondaryEffectDescriptor *descriptor,StageTimerView *timer)
{
    if(operation==1) return AdvanceStageTimer(timer);
    if(operation==2) return CreateSecondaryRetainedEffect(type,input).value;
    if(operation==3) return InitializeSecondaryPulseEffect(vm,static_cast<const CameraVector *>(input));
    if(operation==4)
    {
        descriptor->initialize=reinterpret_cast<SecondaryEffectInitializationCallback>(InitializeSecondaryPulseEffect);
        descriptor->update=UpdateSecondaryPulseEffect;descriptor->draw=DrawSecondaryPulseEffect;
        descriptor->release=ReleaseSecondaryPulseEffect;descriptor->event=HandleSecondaryPulseEvent;
        return 0;
    }
    return UpdateSecondaryPulseEffect(vm);
}
