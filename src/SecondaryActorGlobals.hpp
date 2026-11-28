#pragma once
#include "SecondaryActorConstruction.hpp"
#include "RuntimeSessionLifetime.hpp"

// The creator copies these twelve words without numeric conversion. Script
// accessors identify four integer cells followed by eight float cells.
struct SecondaryActorVariables
{
    int integers[4];
    float reals[8];
};
struct SecondaryMasterVariablesView
{
    unsigned char unknown000[0x10];
    int values[3];
};
struct SecondaryActorGlobalSettingsView
{
    unsigned char unknown000[8];
    int value008;
    unsigned char unknown00c[0x50-0x0c];
    int value050,value054;
    unsigned char unknown058[0x68-0x58];
    int difficulty;
    unsigned char unknown06c[0x8c-0x6c];
    int value08c;
};
typedef char SecondaryActorGlobalLayouts[(
    sizeof(SecondaryActorVariables)==sizeof(((SecondaryActorConstructionState *)0)->unknown23c) &&
    offsetof(SecondaryActorVariables,reals)==0x10 &&
    offsetof(SecondaryMasterVariablesView,values)==0x10 &&
    offsetof(SecondaryActorGlobalSettingsView,difficulty)==0x68 &&
    offsetof(SecondaryActorGlobalSettingsView,value08c)==0x8c)?1:-1];
static __forceinline SecondaryActorVariables &SecondaryVariables(SecondaryActorConstructionView *actor)
{ return *reinterpret_cast<SecondaryActorVariables *>(actor->state.unknown23c); }
static __forceinline SecondaryActorConstructionView *SecondarySelectedActor()
{ return reinterpret_cast<SecondaryActorConstructionView *>(g_SecondaryMaster->slot01c); }
static __forceinline SecondaryMasterVariablesView &SecondaryMasterVariables()
{ return *reinterpret_cast<SecondaryMasterVariablesView *>(g_SecondaryMaster); }
static __forceinline SecondaryActorGlobalSettingsView &SecondaryGlobalSettings()
{ return *reinterpret_cast<SecondaryActorGlobalSettingsView *>(&g_SessionSettings); }
