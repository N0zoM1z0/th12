#pragma once
#include "SecondarySpecialDamage.hpp"

// These two words are inside the existing canonical settings prefix at 4B0C40.
// They are not the separate setting-limit/step fields at+90/+94.
struct SecondarySpecialDamageSettingsView
{
    unsigned char unknown000[0x50];
    unsigned int primary,secondary;
};
typedef char SecondarySpecialDamageSettingsLayout[(
    offsetof(SecondarySpecialDamageSettingsView,primary)==0x50 &&
    offsetof(SecondarySpecialDamageSettingsView,secondary)==0x54 &&
    sizeof(SecondarySpecialDamageSettingsView)==0x58 &&
    sizeof(SecondarySpecialDamageSettingsView)<=sizeof(SessionSettingsPrefixView))?1:-1];

int __stdcall ComputeSecondarySpecialDamage(const CameraVector *position,
    const CameraVector *size);
