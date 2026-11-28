#pragma once
#include "SecondaryActorConstruction.hpp"

// Physical 50h creation block consumed by 412990. Original nominal type is open.
struct SecondaryActorCreationParameters
{
    CameraVector position;
    unsigned int value1604;
    int primaryDrop, counterValue;
    unsigned int flag18, flag25;
    unsigned int values[12];
};
typedef char SecondaryActorCreationParametersLayout[(
    sizeof(SecondaryActorCreationParameters) == 0x50 &&
    offsetof(SecondaryActorCreationParameters, counterValue) == 0x14 &&
    offsetof(SecondaryActorCreationParameters, values) == 0x20) ? 1 : -1];

SecondaryActorConstructionView *__stdcall CreateSecondaryActor(const char *name,
    const SecondaryActorCreationParameters *parameters);
