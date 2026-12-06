#pragma once
#include <stddef.h>
#include "SecondaryInstructionHosts.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SessionActorEmission.hpp"

// The dispatcher's 208h stack record: a world-space position and angle,
// copied request values, the factory selectors, and the 18-control snapshot.
// Unnamed words remain explicit until their meaning is independently known.
struct ActorInstructionRecord208
{
    CameraVector position;
    unsigned char unknown00c[0x0c];
    float angle;
    unsigned char unknown01c[4];
    float requestPositionY;
    float requestPositionX;
    float value028;
    float speed;
    unsigned int value030, value034, value038, value03c;
    int sound;
    int followupSound;
    int argument1;
    float offsetRadius;
    short descriptor, variant;
    unsigned int flags;
    SessionActorEmissionControl controls[18];
    ActorInstructionRecord208();
};
typedef char ActorInstructionRecord208Layout[(
    sizeof(ActorInstructionRecord208) == 0x208 &&
    offsetof(ActorInstructionRecord208, position) == 0x00 &&
    offsetof(ActorInstructionRecord208, angle) == 0x18 &&
    offsetof(ActorInstructionRecord208, speed) == 0x2c &&
    offsetof(ActorInstructionRecord208, sound) == 0x40 &&
    offsetof(ActorInstructionRecord208, controls) == 0x58) ? 1 : -1];

void __stdcall SetSecondaryActorThresholdScripts(SecondaryActorConstructionView *actor,
    int index, int frameLimit, const char *script);
