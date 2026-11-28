#pragma once
#include "RuntimeSessionLifetime.hpp"
#include "CameraVector.hpp"

// Additional physical fields in the existing settings storage. The canonical
// global's older 88h declaration remains a prefix, not its complete allocation.
struct SecondaryGrazeSettingsView
{
    unsigned char unknown000[0x38];
    int value;
    unsigned char unknown03c[0x9c-0x3c];
    int count;
    unsigned char unknown0a0[0xb4-0xa0];
    int limit;
};
typedef char SecondaryGrazeSettingsLayout[(
    offsetof(SecondaryGrazeSettingsView,value)==0x38 &&
    offsetof(SecondaryGrazeSettingsView,count)==0x9c &&
    offsetof(SecondaryGrazeSettingsView,limit)==0xb4 &&
    sizeof(SecondaryGrazeSettingsView)==0xb8)?1:-1];

void __stdcall RegisterSecondaryGraze(const CameraVector *position);
