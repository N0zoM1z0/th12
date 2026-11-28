#pragma once
#include "SecondaryEffectList.hpp"
#include "SecondaryTrailCallbacks.hpp"
#include "SceneAnimationFactory.hpp"

typedef int (__fastcall *SecondaryEffectVmCallback)(SceneAnimationVmView *);
typedef int (__fastcall *SecondaryEffectEventCallback)(AnimationEventVmView *,int);
typedef int (__fastcall *SecondaryEffectInitializationCallback)(SceneAnimationVmView *,const void *);
struct SecondaryEffectDescriptor
{
    short script;
    unsigned short unknown002;
    SecondaryEffectInitializationCallback initialize;
    SecondaryEffectVmCallback update,draw,release;
    SecondaryEffectEventCallback event;
};
typedef char SecondaryEffectDescriptorLayout[(
    offsetof(SecondaryEffectDescriptor,initialize)==4 &&
    offsetof(SecondaryEffectDescriptor,update)==8 &&
    offsetof(SecondaryEffectDescriptor,event)==0x14 &&
    sizeof(SecondaryEffectDescriptor)==0x18)?1:-1];

// Canonical writable descriptor storage; its complete original initializer
// and other callback domains remain separate reconstruction obligations.
extern SecondaryEffectDescriptor g_SecondaryEffectDescriptors[];

AnimationVmId __stdcall CreateSecondaryRetainedEffect(int type,const void *input);
