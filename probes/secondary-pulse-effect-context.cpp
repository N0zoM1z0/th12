#include "SecondaryPulseEffect.hpp"

typedef int (__fastcall *PulseEffectInitializer)(SceneAnimationVmView *,const CameraVector *);
extern "C" int __stdcall SecondaryPulseEffectProbe(int operation,SceneAnimationVmView *vm,
    const CameraVector *position,StageTimerView *timer,int frame,PulseEffectInitializer *initialize)
{
    if(operation==1) { SetStageTimer(timer,frame);return 0; }
    if(operation==2) { *initialize=InitializeSecondaryPulseEffect;return 0; }
    return InitializeSecondaryPulseEffect(vm,position);
}
