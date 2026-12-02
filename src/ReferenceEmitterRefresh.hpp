#pragma once
#include "SecondaryItemPowerPickup.hpp"
#include "SessionReferencesLifetime.hpp"
#include "SessionReferencesInitialization.hpp"

struct ReferenceEmitterPair { int x,y; };
// Physical projection of one existing E4h emitter member. The two animation
// IDs are independent; the established owning member constructors stay intact.
struct ReferenceEmitterRefreshView
{
    unsigned char unknown000[8];
    int active;
    unsigned char unknown00c[0x50];
    ReferenceEmitterPair position,previous;
    ReferenceEmitterPair offsets[7];
    unsigned char unknown0a4[0x14];
    unsigned int animationId,auxiliaryAnimationId;
    SceneVmTimer time;
    unsigned int unknown0d4;
    int index;
    unsigned int refresh,unknown0e0;
};
struct ReferenceEmitterOwnerTailView
{
    unsigned char unknown000[0xc41c];
    int level;
    unsigned char unknownc420[0x6c];
    float angle;
    unsigned char unknownc490[0x108];
    int offsetSet;
};
typedef char ReferenceEmitterRefreshLayout[(
    sizeof(ReferenceEmitterRefreshView)==sizeof(SessionReferenceEmitterStorage) &&
    offsetof(ReferenceEmitterRefreshView,position)==0x5c &&
    offsetof(ReferenceEmitterRefreshView,previous)==0x64 &&
    offsetof(ReferenceEmitterRefreshView,offsets)==0x6c &&
    offsetof(ReferenceEmitterRefreshView,animationId)==0xb8 &&
    offsetof(ReferenceEmitterRefreshView,auxiliaryAnimationId)==0xbc &&
    offsetof(ReferenceEmitterRefreshView,index)==0xd8 &&
    offsetof(ReferenceEmitterRefreshView,refresh)==0xdc &&
    offsetof(ReferenceEmitterOwnerTailView,angle)==0xc48c &&
    offsetof(ReferenceEmitterOwnerTailView,offsetSet)==0xc598 &&
    sizeof(ReferenceEmitterOwnerTailView)==sizeof(SessionReferencesLifetimePrefixView))?1:-1];

// Native 40h row stride at4B31D8. Values remain an external data obligation.
extern const int g_ReferenceEmitterOffsetRows[][16];
