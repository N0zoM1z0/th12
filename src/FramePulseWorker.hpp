#pragma once
#include <stddef.h>

// Physical projection of the static worker rooted at 004B0CF8. The original
// class and unobserved state are not assigned new nominal ownership.
#pragma pack(push,4)
struct FramePulseStateView
{
    unsigned char unknown000[0x0c];
    int stopRequested;
    unsigned char unknown010[0x10];
    unsigned int flags;
    double current, previous, deadline;
    unsigned char unknown03c[0x10];
    unsigned int ticks;
};
#pragma pack(pop)
typedef char FramePulseLayout[(
    offsetof(FramePulseStateView, stopRequested)==0x0c &&
    offsetof(FramePulseStateView, flags)==0x20 &&
    offsetof(FramePulseStateView, current)==0x24 &&
    offsetof(FramePulseStateView, previous)==0x2c &&
    offsetof(FramePulseStateView, deadline)==0x34 &&
    offsetof(FramePulseStateView, ticks)==0x4c) ? 1 : -1];

extern FramePulseStateView g_FramePulseState;
void __cdecl RunFramePulseWorker();
unsigned int __stdcall FramePulseThread();
