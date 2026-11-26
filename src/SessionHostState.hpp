#pragma once
#include "SessionHostLifetime.hpp"

// Independent projection of the state written by 41D3B0. These fields lie
// inside the lifetime owner's opaque ranges; original nominal types are open.
struct SessionHostLoadedFieldsView
{
    unsigned char unknown000[0x6cdc];
    int score;
    unsigned char unknown6ce0[0x58];
    int stateIndex0;
    unsigned int unknown6d3c;
    int stateIndex1;
};
typedef char SessionHostLoadedFieldsLayout[(
    offsetof(SessionHostLoadedFieldsView,score)==0x6cdc &&
    offsetof(SessionHostLoadedFieldsView,stateIndex0)==0x6d38 &&
    offsetof(SessionHostLoadedFieldsView,stateIndex1)==0x6d40 &&
    sizeof(SessionHostLoadedFieldsView)==offsetof(SessionHostStorageView,attachedFile)) ? 1 : -1];

extern const char **g_SessionHostAssetTable;
extern int g_SessionHostPrimarySelection, g_SessionHostSecondarySelection;
extern int g_SecondaryActorScore;
extern char g_SecondaryProgramFilename[];
extern const char g_SessionHostCachedStateTrace[];
void __cdecl TraceSessionHostState(const char *format, ...);
