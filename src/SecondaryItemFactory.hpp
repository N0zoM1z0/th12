#pragma once
#include "SessionRetainedPoolLifetime.hpp"
#include "SecondaryDropMath.hpp"

// Typed projection of the existing retained-pool records. This does not add
// storage or change their separately reconstructed construction/destruction.
struct SecondaryItemView
{
    SceneAnimationVmView primaryVm, secondaryVm;
    unsigned int animationId;
    CameraVector position;
    SecondaryItemVelocity velocity;
    float velocityZ, unknown984;
    SceneVmTimer firstTime, secondTime;
    int state, type, unknown9b8;
    float unknown9bc;
    int variant, unknown9c4;
    unsigned char unknown9c8[0x10];
    void ApplyPowerPickup();
};
struct SecondaryItemPoolView
{
    unsigned char unknown000[0x14];
    SecondaryItemView records[2664];
    unsigned int unknown666fd4;
    int ringIndex, ringIssues;
    unsigned int specialCursor;
};
typedef char SecondaryItemLayout[(
    sizeof(SecondaryItemView)==sizeof(SessionRetainedPoolRecordView) &&
    offsetof(SecondaryItemView,animationId)==0x968 &&
    offsetof(SecondaryItemView,position)==0x96c &&
    offsetof(SecondaryItemView,velocity)==0x978 &&
    offsetof(SecondaryItemView,firstTime)==0x988 &&
    offsetof(SecondaryItemView,secondTime)==0x99c &&
    offsetof(SecondaryItemView,state)==0x9b0 &&
    offsetof(SecondaryItemView,variant)==0x9c0 &&
    offsetof(SecondaryItemPoolView,ringIndex)==offsetof(SessionRetainedPoolPrefixView,count) &&
    offsetof(SecondaryItemPoolView,ringIssues)==0x666fdc &&
    offsetof(SecondaryItemPoolView,specialCursor)==offsetof(SessionRetainedPoolPrefixView,cursor) &&
    sizeof(SecondaryItemPoolView)==sizeof(SessionRetainedPoolStorageView))?1:-1];

SecondaryItemView *__stdcall CreateSecondaryItem(int type,
    const CameraVector *position,float angle,float speed);
