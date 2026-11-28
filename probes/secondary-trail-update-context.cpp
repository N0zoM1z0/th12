#include "SecondaryTrailEffect.hpp"
#include "Random.hpp"
#include "AngleMath.hpp"

extern "C" unsigned int __stdcall SecondaryTrailUpdateProbe(int operation,
    SceneAnimationVmView *vm,const CameraVector *position,RandomStateView *random,
    SecondaryTrailPoint *point,float angle,float radius,int (__fastcall **update)(SceneAnimationVmView *))
{
    if(operation==1) return InitializeSecondaryTrailEffect(vm,position);
    if(operation==2) return RandomNext32(random);
    if(operation==3) { point->Set(angle,radius);return 0; }
    if(operation==4) return AddAngles(angle,radius)!=0;
    if(operation==5) { *update=UpdateSecondaryTrailEffect;return 0; }
    return UpdateSecondaryTrailEffect(vm);
}
