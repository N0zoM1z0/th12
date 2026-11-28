#pragma once
#include "SecondaryEffectFactory.hpp"

enum { SecondaryEffectDescriptorCount = 7 };
extern SecondaryEffectDescriptor g_SecondaryEffectDescriptors[SecondaryEffectDescriptorCount];
typedef char SecondaryEffectDescriptorsSize[(
    sizeof(g_SecondaryEffectDescriptors) == 0xa8) ? 1 : -1];
