#pragma once
#include "SecondaryActorLifetime.hpp"
#include "SceneAnimationVm.hpp"

struct SecondaryContactConfigView
{
    unsigned int unknown000;
    float radius;
};
// Additional observed fields of the existing 4B4514 reference owner. This is
// a physical projection; its original class and complete allocation stay open.
struct SecondaryContactOwnerView
{
    unsigned char unknown000[0x10];
    SceneAnimationFileView *file;
    SceneAnimationVmView vm;
    unsigned char unknown4c8[0x97c-0x4c8];
    CameraVector position;
    unsigned char unknown988[0xa28-0x988];
    int state;
    SecondaryContactConfigView *config;
    SceneVmTimer contactTime;
    unsigned char unknowna44[0xc400-0xa44];
    SceneVmTimer graceTime;
    unsigned int flags;
};
struct SecondaryContactDistortionView
{
    unsigned char unknown000[0x28];
    int elapsedFrames;
    unsigned char unknown02c[0x7c-0x2c];
    unsigned int flags,unknown080;
};
struct SecondaryContactDialogueView
{
    unsigned char unknown000[0x60];
    unsigned int flags;
};
typedef char SecondaryContactLayout[(
    offsetof(SecondaryContactOwnerView,file)==0x10 &&
    offsetof(SecondaryContactOwnerView,vm)==0x14 &&
    offsetof(SecondaryContactOwnerView,position)==0x97c &&
    offsetof(SecondaryContactOwnerView,state)==0xa28 &&
    offsetof(SecondaryContactOwnerView,config)==0xa2c &&
    offsetof(SecondaryContactOwnerView,contactTime)==0xa30 &&
    offsetof(SecondaryContactOwnerView,graceTime)==0xc400 &&
    offsetof(SecondaryContactOwnerView,flags)==0xc414 &&
    sizeof(SecondaryContactOwnerView)==0xc418 &&
    offsetof(SecondaryContactDistortionView,flags)==0x7c &&
    sizeof(SecondaryContactDistortionView)==0x84 &&
    sizeof(SecondaryContactDialogueView)==0x64)?1:-1];

void __stdcall EnterSecondaryContactState(SecondaryActorReferencesView *view);
