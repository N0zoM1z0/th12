#pragma once
#include <stddef.h>

struct AnimationVmExecutionView;

// Complete clear extent from 409400. Other request fields are refined with the
// actual factory/updater; this does not invent defaults for those consumers.
struct SessionActorEmissionRequest
{
    unsigned char unknown000[0x208];
    int followupSound;
    unsigned char unknown20c[8];
    SessionActorEmissionRequest();
};
struct SessionActorRecordPolarPair
{
    float x, y;
    void SetPolar(float angle, float magnitude);
};
typedef char SessionActorEmissionLayouts[(
    sizeof(SessionActorEmissionRequest) == 0x214 &&
    offsetof(SessionActorEmissionRequest, followupSound) == 0x208 &&
    sizeof(SessionActorRecordPolarPair) == 8) ? 1 : -1];

int __fastcall SelectSessionActorRecordSprite(AnimationVmExecutionView *vm, int sprite);
