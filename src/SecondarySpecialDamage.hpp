#pragma once
#include "SessionLowerCleanup.hpp"
#include "CameraVector.hpp"

// Read-only projection of the existing 43C4 session owner, not another owner or
// an allocation-size claim. The position occupies the retained opaque tail.
struct SecondarySpecialDamageView
{
    unsigned char unknown000[0x14];
    SceneVmTimer time;
    unsigned char unknown028[0x508-0x28];
    float x,y;

    int RectangleDamage(const CameraVector *position,const CameraVector *size) const;
    int SweepDamage(const CameraVector *position) const;
};
typedef char SecondarySpecialDamageLayout[(
    offsetof(SecondarySpecialDamageView,time)==offsetof(SessionVmOwner43c4View,firstTime) &&
    offsetof(SecondarySpecialDamageView,x)==offsetof(SessionVmOwner43c4View,unknown508) &&
    offsetof(SecondarySpecialDamageView,y)==0x50c &&
    sizeof(SecondarySpecialDamageView)==0x510)?1:-1];

int __stdcall SecondaryNonnegativeYDamage(const CameraVector *position);
