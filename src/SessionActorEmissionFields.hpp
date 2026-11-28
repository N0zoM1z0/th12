#pragma once
#include "SessionActorEmission.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "StageTween.hpp"
#include "LaserAnimationDescriptors.hpp"

struct SessionActorTimedControl
{
    SceneVmTimer time;
    float magnitude, angle;
    CameraVector vector;
    int duration, limit, count;
};
// Independent projection of the existing record. The lifetime and allocation
// remain owned by SessionActorFileRecordView, not by this field view.
struct SessionActorRecordEmissionFields
{
    unsigned int flags;
    int filter;
    SceneAnimationVmView vm;
    CameraVector position, velocity;
    float speed, angle, width, height;
    SceneVmTimer firstTime, secondTime;
    int value50c;
    unsigned char unknown510[0x10];
    int protection, cleanupScript;
    unsigned int controlFlags, initialControlFlags;
    short unknown530;
    unsigned short state;
    unsigned char unknown534[0xc];
    int value540, followupSound, controlIndex, metadataScript;
    SessionActorEmissionControl controls[18];
    SessionActorTimedControl timed[13];
    unsigned int unknown9a4;
    StageVectorTween positionTween;
    short descriptor, variant;
};
struct SessionActorEmissionDescriptor
{
    int script;
    int spriteWords[16][3];
    float extent;
    int metadataScript;
    unsigned int cleanupMode;
};
struct SessionActorEmissionHostFields
{
    unsigned char unknown000[0x60];
    float minimumDistanceSquared;
};
typedef char SessionActorEmissionFieldLayouts[(
    sizeof(SessionActorTimedControl) == 0x34 &&
    sizeof(SessionActorRecordEmissionFields) == sizeof(SessionActorFileRecordView) &&
    offsetof(SessionActorRecordEmissionFields, vm) == 8 &&
    offsetof(SessionActorRecordEmissionFields, position) == 0x4bc &&
    offsetof(SessionActorRecordEmissionFields, firstTime) == 0x4e4 &&
    offsetof(SessionActorRecordEmissionFields, state) == 0x532 &&
    offsetof(SessionActorRecordEmissionFields, controls) == 0x550 &&
    offsetof(SessionActorRecordEmissionFields, timed) == 0x700 &&
    offsetof(SessionActorRecordEmissionFields, positionTween) == 0x9a8 &&
    offsetof(SessionActorRecordEmissionFields, descriptor) == 0x9f4 &&
    sizeof(SessionActorEmissionDescriptor) == sizeof(LaserAnimationDescriptorView) &&
    offsetof(SessionActorEmissionDescriptor, extent) == 0xc4 &&
    offsetof(SessionActorEmissionDescriptor, cleanupMode) == 0xcc) ? 1 : -1];

extern int g_SessionActorCleanupScripts[];
static __forceinline SessionActorRecordEmissionFields &EmissionFields(SessionActorFileRecordView *record)
{ return *reinterpret_cast<SessionActorRecordEmissionFields *>(record); }
static __forceinline const SessionActorEmissionDescriptor &EmissionDescriptor(int index)
{ return *reinterpret_cast<const SessionActorEmissionDescriptor *>(&g_LaserAnimationDescriptors[index]); }
