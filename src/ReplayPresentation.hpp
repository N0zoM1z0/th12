#pragma once
#include <stddef.h>

// Independent view of the existing2E0h replay session, not a second allocation.
struct ReplayPresentationView
{
    unsigned char unknown000[0x10];
    int mode;
    unsigned char unknown014[0x1cc-0x14];
    unsigned char fps,unknown1cd[3];
    int frameCounter;
    int DrawFps();
};
typedef char ReplayPresentationLayout[(
    offsetof(ReplayPresentationView,mode)==0x10 &&
    offsetof(ReplayPresentationView,fps)==0x1cc &&
    offsetof(ReplayPresentationView,frameCounter)==0x1d0 &&
    sizeof(ReplayPresentationView)==0x1d4)?1:-1];

int __fastcall ReplayAuxiliaryUpdateCallback(void *context);
int __fastcall ReplayFpsDrawCallback(void *context);
extern const char g_ReplayFpsFormat[];
