#pragma once
#include "AnimationVmBindings.hpp"

struct AnimationEventVmView;
typedef void (__fastcall *AnimationVmEventCallback)(AnimationEventVmView *, int);
struct AnimationEventNodeView
{
    AnimationEventVmView *vm;
    AnimationEventNodeView *next;
};

// Independent event-prefix view. The native allocation and callback's nominal
// declaration remain open; its two real register inputs are observed at calls.
struct AnimationEventVmView
{
    unsigned int id;
    unsigned char unknown004[0x14 - 4];
    AnimationEventNodeView *related;
    void *marker018;
    unsigned char unknown01c[0x3c4 - 0x1c];
    short event;
    unsigned char unknown3c6[0x494 - 0x3c6];
    AnimationVmEventCallback callback;
};
typedef char EventVmRelatedOffset[(offsetof(AnimationEventVmView, related) == 0x14) ? 1 : -1];
typedef char EventVmMarkerOffset[(offsetof(AnimationEventVmView, marker018) == 0x18) ? 1 : -1];
typedef char EventVmEventOffset[(offsetof(AnimationEventVmView, event) == 0x3c4) ? 1 : -1];
typedef char EventVmCallbackOffset[(offsetof(AnimationEventVmView, callback) == 0x494) ? 1 : -1];

// Native stack VM argument / RET4 boundary only; no interpreter body supplied.
int __stdcall ExecuteAnimationVm(AnimationVmView *vm);
void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id, short event);
void __stdcall SignalAndExecuteAnimationEvent(AnimationVmId id, short event);
