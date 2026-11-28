#pragma once
#include "SessionRetention.hpp"
#include "SceneAnimationVm.hpp"

// Complete ACh allocation observed at41FBE0. These are physical roles, not
// assertions about the original nominal class or the entry data format.
struct SessionRetainedAnimationStorageView
{
    int index;
    SceneVmTimer firstTime, secondTime, thirdTime;
    unsigned int animationIds[8];
    unsigned int unknown060;
    const unsigned char *entry;
    CameraVector vectors[3];
    unsigned int value08c, unknown090;
    unsigned int unknown094, unknown098, unknown09c;
    unsigned int colors[3];
    explicit SessionRetainedAnimationStorageView(const unsigned char *entry);
};
struct SessionRetainedAnimationEntry
{
    unsigned int unknown000, offset;
};
typedef char SessionRetainedAnimationLayout[(
    sizeof(SessionRetainedAnimationStorageView) == 0xac &&
    offsetof(SessionRetainedAnimationStorageView, firstTime) == 4 &&
    offsetof(SessionRetainedAnimationStorageView, secondTime) == 0x18 &&
    offsetof(SessionRetainedAnimationStorageView, thirdTime) == 0x2c &&
    offsetof(SessionRetainedAnimationStorageView, animationIds) == 0x40 &&
    offsetof(SessionRetainedAnimationStorageView, entry) == 0x64 &&
    offsetof(SessionRetainedAnimationStorageView, vectors) == 0x68 &&
    offsetof(SessionRetainedAnimationStorageView, value08c) == 0x8c &&
    offsetof(SessionRetainedAnimationStorageView, colors) == 0xa0 &&
    sizeof(SessionRetainedAnimationEntry) == 8) ? 1 : -1];

void __stdcall SelectSessionRetainedAnimation(int index);
