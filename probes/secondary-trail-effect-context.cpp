#include "SecondaryTrailEffect.hpp"
#include "Random.hpp"

extern "C" unsigned int __stdcall SecondaryTrailEffectProbe(int operation,
    SceneAnimationVmView *vm,const CameraVector *position,RandomStateView *random,
    StageTimerView *timer,int frame,SecondaryEffectInitializer *initialize)
{
    if(operation==1) return RandomNext32(random);
    if(operation==2) { SetStageTimer(timer,frame);return 0; }
    if(operation==3) { *initialize=InitializeSecondaryTrailEffect;return 0; }
    return InitializeSecondaryTrailEffect(vm,position);
}
