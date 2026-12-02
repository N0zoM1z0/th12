#pragma once
#include "SecondaryItemFactory.hpp"

// Projection of the existing settings cells, not separate score/power storage.
struct SecondaryItemPowerSettingsView
{
    int highScore, score, power;
    unsigned char unknown00c[0x8c - 0x0c];
    int adjustment, powerLimit, step;
};
typedef char SecondaryItemPowerSettingsLayout[(
    offsetof(SecondaryItemPowerSettingsView,score)==4 &&
    offsetof(SecondaryItemPowerSettingsView,power)==8 &&
    offsetof(SecondaryItemPowerSettingsView,adjustment)==0x8c &&
    offsetof(SecondaryItemPowerSettingsView,powerLimit)==0x90 &&
    offsetof(SecondaryItemPowerSettingsView,step)==0x94) ? 1 : -1];

// Actual stack/RET4 service at4385B0; complete owner in ReferenceEmitterRefresh.cpp.
void __stdcall RefreshSecondaryReferenceEmitters(SecondaryActorReferencesView *);
