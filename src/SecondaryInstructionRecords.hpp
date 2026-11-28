#pragma once
#include "SecondaryInstructionHosts.hpp"
#include "SecondaryActorConstruction.hpp"

// Physical local record initialized before the dispatcher's projectile setup.
// The complete allocation and the observed default are known, not its nominal
// original type or the meaning of every field copied by later services.
struct ActorInstructionRecord208
{
    unsigned char unknown000[0x2c];
    float value02c;
    unsigned char unknown030[0x208 - 0x30];
    ActorInstructionRecord208();
};
typedef char ActorInstructionRecord208Layout[(
    sizeof(ActorInstructionRecord208) == 0x208 &&
    offsetof(ActorInstructionRecord208, value02c) == 0x2c) ? 1 : -1];

void __stdcall SetSecondaryActorThresholdScripts(SecondaryActorConstructionView *actor,
    int index, int frameLimit, const char *script);
