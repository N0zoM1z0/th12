#pragma once
#include "SecondaryShotFactory.hpp"

struct SecondaryShotConfigurationGroup
{
    SecondaryShotDescriptor *shots;
    unsigned int unknown004;
};
struct SecondaryShotConfiguration
{
    unsigned short unknown000, groupCount;
    unsigned char unknown004[0x268-4];
    SecondaryShotConfigurationGroup groups[1];
};
struct SecondaryShotConfigurationOwner
{
    unsigned char unknown000[0xa2c];
    SecondaryShotConfiguration *data;
};
typedef char SecondaryShotConfigurationLayout[(
    offsetof(SecondaryShotConfiguration,groupCount)==2 &&
    offsetof(SecondaryShotConfiguration,groups)==0x268 &&
    sizeof(SecondaryShotConfigurationGroup)==8 &&
    offsetof(SecondaryShotConfigurationOwner,data)==0xa2c)?1:-1];

extern SecondaryShotCreateCallback g_SecondaryShotCreateCallbacks[];
extern SecondaryShotUpdateCallback g_SecondaryShotUpdateCallbacks[];
extern void *g_SecondaryShotOtherCallbacks[];
extern SecondaryShotHitCallback g_SecondaryShotHitCallbacks[];
int __stdcall LoadSecondaryShotConfiguration(SecondaryShotConfigurationOwner *owner,
    const char *filename);
