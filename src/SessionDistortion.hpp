#pragma once
#include "SessionDistortionGateLifetime.hpp"

// Fields inside the existing C0h allocation. Keep the lifetime owner's
// independent projection; this neither constructs nor defines another gate.
struct SessionDistortionFields
{
    unsigned char unknown000[0x10];
    unsigned int primaryId, animationIds[3], positionId;
    SceneVmTimer time;
    char name[0x40];
    int index;
    unsigned int flags;
    int rawScore, limitedScore, duration;
    unsigned int unknown08c;
    int state090;
    unsigned char unknown094[0x18];
    CameraVector origin;
    unsigned char unknown0b8[8];
};
struct SessionDistortionRecord
{
    char name[0x80];
    int clears, attempts;
    unsigned char unknown088[8];

    void IncrementClears();
    void IncrementAttempts();
};
typedef char SessionDistortionFieldLayout[(
    sizeof(SessionDistortionFields) == sizeof(SessionDistortionGateStorageView) &&
    offsetof(SessionDistortionFields, time) == 0x24 &&
    offsetof(SessionDistortionFields, name) == 0x38 &&
    offsetof(SessionDistortionFields, index) == 0x78 &&
    offsetof(SessionDistortionFields, flags) == 0x7c &&
    offsetof(SessionDistortionFields, rawScore) == 0x80 &&
    offsetof(SessionDistortionFields, origin) == 0xac &&
    sizeof(SessionDistortionRecord) == 0x90 &&
    offsetof(SessionDistortionRecord, clears) == 0x80) ? 1 : -1];

void __cdecl EndSessionDistortion();
void __stdcall StartSessionDistortion(int index, const char *name, int duration);
