#pragma once
#include "RuntimeSessionLifetime.hpp"

// Independent projections of existing settings and host storage. They do not
// change either lifetime owner or establish complete settings/data extents.
struct RuntimeSessionScoreSettingsView
{
    int highScore,score;
    unsigned char unknown008[0x68-8];
    int difficulty;
    unsigned char unknown06c[0x84-0x6c];
    int continueCount,highScoreContinueCount;
    unsigned char unknown08c[0x98-0x8c];
    int extendIndex;
};
struct RuntimeSessionScoreHostView
{
    unsigned char unknown000[0x6cdc];
    int score,step;
};
typedef char RuntimeSessionScoreLayout[(
    offsetof(RuntimeSessionScoreSettingsView,score)==4 &&
    offsetof(RuntimeSessionScoreSettingsView,difficulty)==0x68 &&
    offsetof(RuntimeSessionScoreSettingsView,continueCount)==0x84 &&
    offsetof(RuntimeSessionScoreSettingsView,highScoreContinueCount)==0x88 &&
    offsetof(RuntimeSessionScoreSettingsView,extendIndex)==0x98 &&
    sizeof(RuntimeSessionScoreSettingsView)==0x9c &&
    offsetof(RuntimeSessionScoreHostView,score)==0x6cdc &&
    offsetof(RuntimeSessionScoreHostView,step)==0x6ce0)?1:-1];

// Native indexed bases. Full data owners and valid index ranges remain open.
extern const int g_SessionExtendThresholds[],g_SessionExtraExtendThresholds[];
void __cdecl UpdateRuntimeSessionScore();
