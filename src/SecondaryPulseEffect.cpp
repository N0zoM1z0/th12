#include "SecondaryPulseEffect.hpp"
#include "StageTimerFrame.hpp"
#include <stdlib.h>
#include <string.h>

int __fastcall InitializeSecondaryPulseEffect(SceneAnimationVmView *vm,const CameraVector *position)
{
    SecondaryPulseEffectView *effect=static_cast<SecondaryPulseEffectView *>(malloc(sizeof(*effect)));
    vm->generatedVertices=effect;
    memset(effect,0,sizeof(*effect));
    effect->position.x=static_cast<float>(position->x+32.0+192.0);
    effect->position.y=static_cast<float>(position->y+16.0);
    effect->position.z=position->z;
    AssignStageTimerFrame(&effect->time,0);
    effect->radius=128.0f;
    effect->center.value=0x40ff0000;
    effect->edge.value=0x00ff00ff;
    vm->offset=effect->position;
    vm->layer=13;
    return 0;
}
