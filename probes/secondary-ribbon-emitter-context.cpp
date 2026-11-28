#include "SecondaryRibbonEmitter.hpp"

typedef int (__fastcall *RibbonEmitterInitializer)(SceneAnimationVmView *,const CameraVector *);
extern "C" int __stdcall SecondaryRibbonEmitterProbe(int operation,SceneAnimationVmView *vm,
    const CameraVector *position,StageTimerView *timer,int frame,RibbonEmitterInitializer *initialize)
{
    if(operation==1) { SetStageTimer(timer,frame);return 0; }
    if(operation==2) { *initialize=InitializeSecondaryRibbonEmitter;return 0; }
    return InitializeSecondaryRibbonEmitter(vm,position);
}
