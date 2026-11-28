#pragma once
#include <stddef.h>
#include "CameraVector.hpp"

union SessionActorEmissionValue
{
    int integer;
    unsigned int bits;
    float real;
    unsigned char bytes[4];
};
struct SessionActorEmissionControl
{
    SessionActorEmissionValue values[4];
    unsigned int type;
    int concurrent;
};

struct AnimationVmExecutionView;

// Complete request extent and fields read by the actual emission cycle. Opaque
// storage is retained between the 18 controls and the observed scalar inputs.
struct SessionActorEmissionRequest
{
    short descriptor, variant;
    CameraVector position;
    float angle, spread, speed, minimumSpeed, offsetRadius;
    SessionActorEmissionControl controls[18];
    unsigned char unknown1d4[0x24];
    short columns, rows;
    unsigned short pattern, unknown1fe;
    unsigned int flags;
    int sound;
    int followupSound;
    int firstControl;
    unsigned int unknown210;
    SessionActorEmissionRequest();
};
struct SessionActorRecordPolarPair
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};
typedef char SessionActorEmissionLayouts[(
    sizeof(SessionActorEmissionRequest) == 0x214 &&
    sizeof(SessionActorEmissionControl) == 0x18 &&
    offsetof(SessionActorEmissionRequest, controls) == 0x24 &&
    offsetof(SessionActorEmissionRequest, columns) == 0x1f8 &&
    offsetof(SessionActorEmissionRequest, flags) == 0x200 &&
    offsetof(SessionActorEmissionRequest, followupSound) == 0x208 &&
    sizeof(SessionActorRecordPolarPair) == 8) ? 1 : -1];

int __fastcall SelectSessionActorRecordSprite(AnimationVmExecutionView *vm, int sprite);

struct SessionActorFilesStorageView;
struct SessionActorFileRecordView;
int __stdcall CreateSessionActorRecord(SessionActorFilesStorageView *owner,
    const SessionActorEmissionRequest *request, int column, int row, float referenceAngle);
void __fastcall UpdateSessionActorRecordControls(SessionActorFileRecordView *record);
int __stdcall EmitSessionActorRecords(const SessionActorEmissionRequest *request);
