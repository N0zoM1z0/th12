#pragma once
#include "ReplayPauseStates.hpp"
#include "ReplayMenuSlotRead.hpp"
#pragma pack(push,4)
struct ReplaySavePayloadHeaderView
{
    char name[9];unsigned char unknown009[3];
    __int64 timestamp;int score;
    unsigned char unknown018[0x54-0x18];
    float slowRate;
    int stageCount,primarySelection,secondarySelection,difficulty,variant;
    unsigned int unknown06c;
};
#pragma pack(pop)
struct ReplaySaveFlagsView {unsigned char unknown000[0x1dc];unsigned int flags;};
typedef char ReplaySaveHeaderLayout[(sizeof(ReplaySavePayloadHeaderView)==0x70 &&
    offsetof(ReplaySavePayloadHeaderView,slowRate)==0x54 &&
    offsetof(ReplaySaveFlagsView,flags)==0x1dc)?1:-1];
extern const char g_ReplaySaveDirectory[],g_ReplaySaveTitle[],g_ReplaySaveVersion[],g_ReplaySaveVersionFormat[];
extern const char g_ReplaySaveNameFormat[],g_ReplaySaveDateFormat[],g_ReplaySavePlayerFormat[],g_ReplaySaveRankFormat[];
extern const char g_ReplaySaveExtraClear[],g_ReplaySaveAllClear[],g_ReplaySaveExtra[],g_ReplaySaveStageFormat[],g_ReplaySaveRangeFormat[];
extern const char g_ReplaySaveScoreFormat[],g_ReplaySaveSlowFormat[],g_ReplaySaveComment[];
