#pragma once
#include "Chain.hpp"
#include "SceneAnimationVm.hpp"
#include "SecondaryActorLifetime.hpp"
#include "SessionReferencesMembers.hpp"

// Complete C59Ch physical owner recovered at 4359A0. Keep the historical name
// for lifetime mappings; the original nominal declaration remains unknown.
struct SessionReferencesLifetimePrefixView
{
    unsigned int stateFlags, unknown004;
    ChainElement *updateChain, *drawChain;
    AnimationFileView *file;
    SceneAnimationVmView primaryVm, secondaryVm;
    CameraVector position;
    int quantizedX, quantizedY;
    unsigned char unknown990[0xa28-0x990];
    int state;
    void *data;
    SceneVmTimer contactTime, secondaryTime;
    SessionReferenceShotStorage shots[256];
    SessionReferenceEmitterStorage emitters[8];
    unsigned char unknown8978[8];
    SecondaryActorConstructionView *tracked;
    unsigned char trackingLocked, unknown8985[3];
    // The allocator uses128 slots; construction visits one further area-sized
    // position. Pool129 versus pool128 plus a separate member is unproved.
    SessionReferenceDamageAreaStorage areas[129];
    unsigned int unknownc3fc;
    SceneVmTimer graceTime;
    unsigned int flags, unknownc418, unknownc41c;
    SceneVmTimer timeC420;
    unsigned char unknownc434[0xc59c-0xc434];
    SessionReferencesLifetimePrefixView();
    ~SessionReferencesLifetimePrefixView();
    int Initialize();
};
typedef char SessionReferencesLayout[(offsetof(SessionReferencesLifetimePrefixView,primaryVm)==0x14 &&
    offsetof(SessionReferencesLifetimePrefixView,secondaryVm)==0x4c8 &&
    offsetof(SessionReferencesLifetimePrefixView,data)==0xa2c &&
    offsetof(SessionReferencesLifetimePrefixView,position)==0x97c &&
    offsetof(SessionReferencesLifetimePrefixView,contactTime)==0xa30 &&
    offsetof(SessionReferencesLifetimePrefixView,secondaryTime)==0xa44 &&
    offsetof(SessionReferencesLifetimePrefixView,shots)==0xa58 &&
    offsetof(SessionReferencesLifetimePrefixView,emitters)==0x8258 &&
    offsetof(SessionReferencesLifetimePrefixView,tracked)==0x8980 &&
    offsetof(SessionReferencesLifetimePrefixView,trackingLocked)==0x8984 &&
    offsetof(SessionReferencesLifetimePrefixView,areas)==0x8988 &&
    offsetof(SessionReferencesLifetimePrefixView,graceTime)==0xc400 &&
    offsetof(SessionReferencesLifetimePrefixView,flags)==0xc414 &&
    offsetof(SessionReferencesLifetimePrefixView,timeC420)==0xc420 &&
    sizeof(SessionReferencesLifetimePrefixView)==0xc59c) ? 1 : -1];
extern void *g_SessionRetainedReferencesData;
extern unsigned int g_StageResourceFlags;
void __cdecl ReleaseSessionReferences();
