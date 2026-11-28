#pragma once
#include "SecondaryShots.hpp"
#include "SecondaryDamageAreas.hpp"
#include "SecondaryContact.hpp"

// Observed fields of the existing reference owner. This view does not establish
// its original nominal class, constructor or complete allocation.
struct SecondaryDamageOwnerView
{
    unsigned char unknown000[0x10];
    SceneAnimationFileView *file;
    unsigned char unknown014[0xa30-0x14];
    SecondaryDamageTimerView frame;
    unsigned char unknowna44[0xa58-0xa44];
    SecondaryShotView shots[256];
    unsigned char unknown8258[0x8988-0x8258];
    SecondaryDamageAreaView areas[128];
};
typedef char SecondaryDamageOwnerLayout[(
    offsetof(SecondaryDamageOwnerView,file)==offsetof(SecondaryShotOwnerView,file) &&
    offsetof(SecondaryDamageOwnerView,frame)==offsetof(SecondaryContactOwnerView,contactTime) &&
    offsetof(SecondaryDamageOwnerView,shots)==offsetof(SecondaryShotOwnerView,records) &&
    offsetof(SecondaryDamageOwnerView,areas)==offsetof(SecondaryDamageAreasView,records) &&
    sizeof(SecondaryDamageOwnerView)==sizeof(SecondaryDamageAreasView))?1:-1];

int __stdcall ComputeSecondaryDamage(const CameraVector *position,const CameraVector *size);
