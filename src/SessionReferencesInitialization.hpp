#pragma once
#include "SessionReferencesLifetime.hpp"

// Independent projections of the owner's opaque ranges and loaded .sht header.
// These do not change the construction/lifetime allocation or nominal identity.
struct SessionReferenceSettingsView
{
    int highScore, score, power;
    unsigned char unknown00c[0x50-0x0c];
    int primarySelection, secondarySelection;
    unsigned char unknown058[0x8c-0x58];
    int adjustment, powerLimit, step;
};
struct SessionReferenceConfigurationValues
{
    unsigned short unknown000, groupCount;
    float value04, value08, value0c;
    float axisSpeed0, axisSpeed1, diagonalSpeed0, diagonalSpeed1;
    int powerLevels, powerUnit;
};
struct SessionReferencesInitializationFields
{
    unsigned char unknown000[0x990];
    int axisSpeed0, axisSpeed1, diagonalSpeed0, diagonalSpeed1;
    unsigned char unknown9a0[0x9cc-0x9a0];
    CameraVector lower, upper, halfExtent0, halfExtent1, halfExtent2;
    unsigned char unknowna08[0xc444-0xa08];
    CameraVector lower1, upper1, lower2, upper2, retainedLower2, retainedUpper2;
};
typedef char SessionReferencesInitializationLayout[(
    offsetof(SessionReferenceSettingsView,primarySelection)==0x50 &&
    offsetof(SessionReferenceSettingsView,secondarySelection)==0x54 &&
    offsetof(SessionReferenceSettingsView,powerLimit)==0x90 &&
    offsetof(SessionReferenceSettingsView,step)==0x94 &&
    sizeof(SessionReferenceSettingsView)==0x98 &&
    offsetof(SessionReferenceConfigurationValues,axisSpeed0)==0x10 &&
    offsetof(SessionReferenceConfigurationValues,powerLevels)==0x20 &&
    sizeof(SessionReferenceConfigurationValues)==0x28 &&
    offsetof(SessionReferencesInitializationFields,axisSpeed0)==0x990 &&
    offsetof(SessionReferencesInitializationFields,lower)==0x9cc &&
    offsetof(SessionReferencesInitializationFields,halfExtent0)==0x9e4 &&
    offsetof(SessionReferencesInitializationFields,halfExtent2)==0x9fc &&
    offsetof(SessionReferencesInitializationFields,lower1)==0xc444 &&
    offsetof(SessionReferencesInitializationFields,retainedUpper2)==0xc480 &&
    sizeof(SessionReferencesInitializationFields)==0xc48c)?1:-1];

extern const char *g_SessionReferenceAnimationFiles[];
extern const char *g_SessionReferenceConfigurationFiles[];
extern float g_SessionReferenceValue04[], g_SessionReferenceValue0c[];
extern float g_SessionReferenceExtent2[], g_SessionReferenceValue08[];
extern const char g_SessionReferenceLoadError[];

SessionReferencesLifetimePrefixView *CreateSessionReferences();
