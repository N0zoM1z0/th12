#include "SecondaryRibbonEmitter.hpp"
#include "StageTimerFrame.hpp"
#include <stdlib.h>
#include <string.h>

int __fastcall InitializeSecondaryRibbonEmitter(SceneAnimationVmView *vm,const CameraVector *position)
{
    SecondaryRibbonEmitterView *effect=static_cast<SecondaryRibbonEmitterView *>(malloc(sizeof(*effect)));
    vm->generatedVertices=effect;
    memset(effect,0,sizeof(*effect));
    effect->offsets[1]=0;
    effect->offsets[0]=0;
    effect->speeds[0]=18;
    effect->speeds[1]=-18;
    effect->position=*position;
    AssignStageTimerFrame(&effect->time,0);
    vm->offset=effect->position;
    vm->flags.value&=~2u;
    return 0;
}
