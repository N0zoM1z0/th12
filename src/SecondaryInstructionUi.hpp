#pragma once
#include "CameraVector.hpp"
#include "SceneAnimationVm.hpp"

struct ActorInstructionPositionCache
{
    CameraVector position;
    unsigned int flags;
};
struct ActorInstructionPopup
{
    unsigned char digits[12];
    CameraVector position;
    unsigned int value018;
    SceneVmTimer time;
    unsigned char unknown030[8];
    unsigned char active, digitCount;
    unsigned char unknown03a[6];
};
struct ActorInstructionPopupOwner
{
    unsigned char unknown000[0x14];
    int nextPopup;
    unsigned char unknown018[0x4cc - 0x18];
    ActorInstructionPopup popups[10];
};
typedef char ActorInstructionUiLayout[(
    sizeof(ActorInstructionPositionCache) == 16 &&
    sizeof(ActorInstructionPopup) == 0x40 &&
    offsetof(ActorInstructionPopup, position) == 0xc &&
    offsetof(ActorInstructionPopup, time) == 0x1c &&
    offsetof(ActorInstructionPopup, active) == 0x38 &&
    offsetof(ActorInstructionPopupOwner, popups) == 0x4cc) ? 1 : -1];

extern ActorInstructionPositionCache g_ActorInstructionPositionCache;
void __cdecl PublishActorInstructionHostAnimation();
CameraVector *__stdcall CacheActorInstructionPosition(const CameraVector *position);
void __stdcall PublishActorInstructionPopup(int value, const CameraVector *position,
    unsigned int value018);
