#pragma once
#include "AnimationTweenTypes.hpp"
#include "SceneAnimationVm.hpp"
#include "SecondaryShots.hpp"
#include "SecondaryDamageAreas.hpp"

// Owning forms of the established shot/area views. Their timer construction is
// real work at 4359A0; no manual initialized-bit stores belong in the owner body.
struct SessionReferenceShotStorage
{
    SceneVmTimer time;
    SecondaryMotionView motion;
    int state;
    unsigned int animationId, auxiliaryAnimationId;
    SecondaryActorConstructionView *trackedActor;
    int hit, signaled, damage, trackedSerial;
    float width, height;
    unsigned int unknown070;
    SecondaryShotDescriptor *descriptor;
};
struct SessionReferenceDamageAreaStorage
{
    float radius, scalar, angle;
    unsigned int unknown00c;
    float width, height;
    SecondaryMotionView motion;
    SceneVmTimer time;
    int damage, accumulated, limit, period;
    unsigned int flags;
};
// The second observed seven-element vector array has a distinct no-op default
// constructor. Its original nominal vector type is unknown.
struct SessionReferenceQuantizedPair
{
    int x, y;
    SessionReferenceQuantizedPair() {}
};
struct SessionReferenceEmitterStorage
{
    unsigned char unknown000[0x24];
    AnimationFloatPair vectors[7];
    unsigned char unknown05c[8];
    int quantizedX, quantizedY;
    SessionReferenceQuantizedPair quantizedVectors[7];
    unsigned char unknown0a4[0x0c];
    float angle;
    unsigned char unknown0b4[8];
    unsigned int animationId;
    SceneVmTimer time;
    unsigned char unknown0d4[8];
    unsigned int refresh, unknown0e0;
};
typedef char SessionReferencesMemberLayout[(
    sizeof(SessionReferenceShotStorage)==sizeof(SecondaryShotView) &&
    offsetof(SessionReferenceShotStorage,time)==0 &&
    offsetof(SessionReferenceShotStorage,motion)==0x14 &&
    offsetof(SessionReferenceShotStorage,trackedActor)==0x54 &&
    offsetof(SessionReferenceShotStorage,descriptor)==0x74 &&
    sizeof(SessionReferenceDamageAreaStorage)==sizeof(SecondaryDamageAreaView) &&
    offsetof(SessionReferenceDamageAreaStorage,time)==0x4c &&
    offsetof(SessionReferenceDamageAreaStorage,flags)==0x70 &&
    sizeof(SessionReferenceQuantizedPair)==8 &&
    sizeof(SessionReferenceEmitterStorage)==0xe4 &&
    offsetof(SessionReferenceEmitterStorage,vectors)==0x24 &&
    offsetof(SessionReferenceEmitterStorage,quantizedX)==0x64 &&
    offsetof(SessionReferenceEmitterStorage,quantizedVectors)==0x6c &&
    offsetof(SessionReferenceEmitterStorage,angle)==0xb0 &&
    offsetof(SessionReferenceEmitterStorage,animationId)==0xbc &&
    offsetof(SessionReferenceEmitterStorage,time)==0xc0 &&
    offsetof(SessionReferenceEmitterStorage,refresh)==0xdc) ? 1 : -1];
