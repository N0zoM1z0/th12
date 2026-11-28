#include "SecondaryEffectDescriptors.hpp"
#include "SecondaryMotionEffect.hpp"
#include "SecondaryGreenTrailEffect.hpp"
#include "SecondaryPulseEffect.hpp"
#include "SecondaryRibbonEffect.hpp"
#include "SecondaryRibbonEmitter.hpp"
#include "SecondaryRibbonCallbacks.hpp"

// Canonical writable seven-row initial data. Runtime callers may change it.
SecondaryEffectDescriptor g_SecondaryEffectDescriptors[SecondaryEffectDescriptorCount] =
{
    {77, 0, reinterpret_cast<SecondaryEffectInitializationCallback>(InitializeSecondaryMotionEffect),
        NULL, NULL, NULL, NULL},
    {0, 0, reinterpret_cast<SecondaryEffectInitializationCallback>(InitializeSecondaryTrailEffect),
        UpdateSecondaryTrailEffect, DrawSecondaryTrailEffect, ReleaseSecondaryTrailEffect, HandleSecondaryTrailEvent},
    {0, 0, reinterpret_cast<SecondaryEffectInitializationCallback>(InitializeSecondaryPulseEffect),
        UpdateSecondaryPulseEffect, DrawSecondaryPulseEffect, ReleaseSecondaryPulseEffect, HandleSecondaryPulseEvent},
    {210, 0, reinterpret_cast<SecondaryEffectInitializationCallback>(InitializeSecondaryRibbonEffect),
        UpdateSecondaryRibbonEffect, DrawSecondaryRibbonEffect, ReleaseSecondaryRibbonEffect, HandleSecondaryRibbonEvent},
    {0, 0, reinterpret_cast<SecondaryEffectInitializationCallback>(InitializeSecondaryRibbonEmitter),
        UpdateSecondaryRibbonEmitter, DrawSecondaryRibbonEmitter, ReleaseSecondaryRibbonEmitter, HandleSecondaryRibbonEmitterEvent},
    {0, 0, reinterpret_cast<SecondaryEffectInitializationCallback>(InitializeSecondaryGreenTrailEffect),
        UpdateSecondaryTrailEffect, DrawSecondaryTrailEffect, ReleaseSecondaryTrailEffect, HandleSecondaryTrailEvent},
    {-1, 0, reinterpret_cast<SecondaryEffectInitializationCallback>(InitializeSecondaryMotionEffect),
        NULL, NULL, NULL, NULL}
};
