#include "ScoreRecordingWorkspace.hpp"
#include "ResourceFile.hpp"
#include "Random.hpp"
#include <string.h>

extern const char g_StoredScoreDefaultName[9], g_StoredScoreFilename[];
extern const char g_StoredCardCategories[113];
extern const char g_TitleReplayPendingName[9];
extern RandomStateView g_TextRandomState;

void StoredCharacterRecordView::Initialize()
{
    memset(this, 0, sizeof(*this));
    signature = 0x5243;
    version = 2;
    bytes = sizeof(*this);
    for (int difficulty = 0; difficulty < 5; ++difficulty)
        for (int row = 0, value = 100000; value > 0; ++row, value -= 10000)
        {
            StoredScoreEntryView &entry = entries[difficulty][row];
            entry.score = value;
            entry.stage = 1;
            memcpy(entry.name, g_StoredScoreDefaultName, sizeof(g_StoredScoreDefaultName));
            entry.timestamp = 0;
            entry.rank = 0;
        }
    for (int index = 0; index < 113; ++index)
    {
        cards[index].index = index;
        cards[index].category = g_StoredCardCategories[index];
    }
}

void StoredScoreMetadataView::Initialize()
{
    memset(this, 0, sizeof(*this));
    signature = 0x5453;
    version = 2;
    bytes = sizeof(*this);
    memcpy(name, g_TitleReplayPendingName, sizeof(g_TitleReplayPendingName));
    for (int index = 0; index < 512; ++index)
        randomValues[index] = RandomNext16(&g_TextRandomState);
}

ScoreRecordingWorkspaceView::ScoreRecordingWorkspaceView()
{
    memset(this, 0, sizeof(*this));
    unsigned int length;
    header = LoadResourceFile(g_StoredScoreFilename, &length, 1);
    metadata.Initialize();
    for (StoredCharacterRecordView *record = records;
         static_cast<unsigned int>(record - records) < 7; ++record)
        record->Initialize();
    ReadScoreRecordingWorkspace(this);
}

void __cdecl CreateScoreRecordingWorkspace()
{
    g_ReplayRecordingWorkspace = new ScoreRecordingWorkspaceView;
}
