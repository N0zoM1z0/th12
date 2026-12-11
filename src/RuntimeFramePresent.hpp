#pragma once
#include <stddef.h>

// Observed timing-object fields. Its full allocation and nominal type are open.
#pragma pack(push,4)
struct RuntimeFramePacingView
{
    unsigned char unknown000[0x40];
    double start;
    unsigned char unknown048[0x18];
    double lastPresent, lastRaster;
    unsigned int unknown070;
    int requestedSleep, profile;
    struct SleepProfile { int maximum, current, streak; } sleepProfiles[1];
};
#pragma pack(pop)
typedef char RuntimeFramePacingLayout[(offsetof(RuntimeFramePacingView,start)==0x40 &&
    offsetof(RuntimeFramePacingView,lastPresent)==0x60 && offsetof(RuntimeFramePacingView,lastRaster)==0x68 &&
    offsetof(RuntimeFramePacingView,requestedSleep)==0x74 && offsetof(RuntimeFramePacingView,profile)==0x78 &&
    offsetof(RuntimeFramePacingView,sleepProfiles)==0x7c && sizeof(RuntimeFramePacingView::SleepProfile)==12)?1:-1];
void __cdecl PrepareRuntimePresent();
void __cdecl PresentRuntimeFrame();
void __stdcall PresentRuntimeFramePaced(RuntimeFramePacingView *self);
void __stdcall PresentRuntimeFrameAdaptive(RuntimeFramePacingView *self);
