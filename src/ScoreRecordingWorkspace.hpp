#pragma once
#include "GameplaySceneLifetime.hpp"
#include <time.h>

#pragma pack(push, 4)
struct StoredScoreEntryView
{
    unsigned int score;
    signed char stage, rank;
    char name[9];
    __time64_t timestamp;
    float metric;
};
#pragma pack(pop)
struct StoredStageCellView
{
    unsigned int value;
    unsigned char unknown004, available, unknown006[2];
};
struct StoredCardStatView
{
    unsigned char unknown000[0x88];
    int index, category;
};
struct StoredCharacterRecordView
{
    unsigned short signature, version;
    unsigned int unknown004, bytes, unknown00c;
    StoredScoreEntryView entries[5][10];
    unsigned int count;
    int frames;
    unsigned int difficultyCounts[5];
    StoredStageCellView stages[4][6];
    StoredCardStatView cards[113];

    void Initialize();
};
struct StoredScoreMetadataView
{
    unsigned short signature, version;
    unsigned int unknown004, bytes;
    char name[9];
    unsigned char unknown015[0x46 - 0x15];
    unsigned short randomValues[512], unknown446;

    void Initialize();
};
struct ScoreRecordingWorkspaceView : ReplayRecordingWorkspacePrefixView
{
    StoredCharacterRecordView records[7];
    StoredScoreMetadataView metadata;

    ScoreRecordingWorkspaceView();
};
typedef char ScoreWorkspaceLayout[(
    sizeof(ReplayRecordingWorkspacePrefixView) == 8 &&
    sizeof(StoredScoreEntryView) == 0x1c &&
    offsetof(StoredScoreEntryView, timestamp) == 0x10 &&
    offsetof(StoredScoreEntryView, metric) == 0x18 &&
    sizeof(StoredStageCellView) == 8 &&
    offsetof(StoredStageCellView, available) == 5 &&
    sizeof(StoredCardStatView) == 0x90 &&
    offsetof(StoredCardStatView, index) == 0x88 &&
    sizeof(StoredCharacterRecordView) == 0x45f4 &&
    offsetof(StoredCharacterRecordView, entries) == 0x10 &&
    offsetof(StoredCharacterRecordView, count) == 0x588 &&
    offsetof(StoredCharacterRecordView, frames) == 0x58c &&
    offsetof(StoredCharacterRecordView, difficultyCounts) == 0x590 &&
    offsetof(StoredCharacterRecordView, stages) == 0x5a4 &&
    offsetof(StoredCharacterRecordView, cards) == 0x664 &&
    sizeof(StoredScoreMetadataView) == 0x448 &&
    offsetof(StoredScoreMetadataView, name) == 0x0c &&
    offsetof(StoredScoreMetadataView, randomValues) == 0x46 &&
    sizeof(ScoreRecordingWorkspaceView) == 0x1edfc &&
    offsetof(ScoreRecordingWorkspaceView, records) == 8 &&
    offsetof(ScoreRecordingWorkspaceView, metadata) == 0x1e9b4) ? 1 : -1];

int __stdcall ReadScoreRecordingWorkspace(ScoreRecordingWorkspaceView *);
void __cdecl CreateScoreRecordingWorkspace();
