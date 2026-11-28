#include "SecondaryMotionEffect.hpp"

typedef int (__fastcall *MotionEffectInitializer)(SceneAnimationVmView *,const SecondaryMotionView *);
extern "C" int __stdcall SecondaryMotionEffectProbe(int operation,SceneAnimationVmView *vm,
    const SecondaryMotionView *input,MotionEffectInitializer *initialize)
{
    if(operation) { *initialize=InitializeSecondaryMotionEffect;return 0; }
    return InitializeSecondaryMotionEffect(vm,input);
}
