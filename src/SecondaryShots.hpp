#pragma once
#include "SecondaryActorLifetime.hpp"
#include "SecondaryDamageHelpers.hpp"
#include "SecondaryMotion.hpp"

struct SecondaryShotDescriptor;
struct SceneAnimationFileView;

struct SecondaryShotView
{
    SecondaryDamageTimerView time;
    SecondaryMotionView motion;
    int state;
    unsigned int animationId,auxiliaryAnimationId;
    SecondaryActorConstructionView *trackedActor;
    int hit,signaled,damage,trackedSerial;
    float width,height;
    unsigned int unknown070;
    SecondaryShotDescriptor *descriptor;
};
// Only the observed file/shot prefix is described. The enclosing reference
// owner also has emitter and beam state beyond this prefix.
struct SecondaryShotOwnerView
{
    unsigned char unknown000[0x10];
    SceneAnimationFileView *file;
    unsigned char unknown014[0xa58-0x14];
    SecondaryShotView records[256];
};
struct SecondaryShotOffset
{
    float x,y;
    void Set(float angle,float radius);
};
typedef char SecondaryShotLayout[(
    offsetof(SecondaryShotView,motion)==0x14 &&
    offsetof(SecondaryShotView,state)==0x48 &&
    offsetof(SecondaryShotView,animationId)==0x4c &&
    offsetof(SecondaryShotView,trackedActor)==0x54 &&
    offsetof(SecondaryShotView,hit)==0x58 &&
    offsetof(SecondaryShotView,signaled)==0x5c &&
    offsetof(SecondaryShotView,damage)==0x60 &&
    offsetof(SecondaryShotView,trackedSerial)==0x64 &&
    offsetof(SecondaryShotView,width)==0x68 &&
    offsetof(SecondaryShotView,descriptor)==0x74 &&
    sizeof(SecondaryShotView)==sizeof(SecondaryActorReferenceRecord) &&
    offsetof(SecondaryShotOwnerView,records)==0xa58 &&
    offsetof(SecondaryShotOwnerView,records)+offsetof(SecondaryShotView,trackedActor)==
        offsetof(SecondaryActorReferencesView,records) &&
    sizeof(SecondaryShotOwnerView)==0x8258 &&
    sizeof(SecondaryShotOffset)==8)?1:-1];

// The actual indirect create call supplies ECX owner, EDX shot and one stack
// argument. These are real callback inputs even when a particular body ignores
// the owner and creation argument.
typedef int (__fastcall *SecondaryShotCreateCallback)(SecondaryActorReferencesView *,
    SecondaryShotView *,int);
int __fastcall InitializeSecondaryShotTracking(SecondaryActorReferencesView *owner,
    SecondaryShotView *shot,int argument);
