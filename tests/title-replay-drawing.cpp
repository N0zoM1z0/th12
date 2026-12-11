#include "TitleReplayDrawingData.hpp"
#include "TitleDrawingData.hpp"
#include "TitleNameEntry.hpp"
#include "TitleSceneLifetime.hpp"
#include "AsciiTextQueue.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "ReplayMenuSlotSave.hpp"
#include "ReplaySessionPreparation.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

AsciiSceneView *g_AsciiScene;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
SessionSettingsPrefixView g_SessionSettings;
ReplaySessionView *g_ReplaySession;

int __stdcall DrawTitleState11(TitleSceneView *);
int __stdcall DrawTitleState14(TitleSceneView *);
int __stdcall DrawTitleState15(TitleSceneView *);

namespace
{
TitleSceneView *scene;
AsciiTextQueueFields *queue;
ScoreRecordingWorkspaceView *workspace;
ReplaySessionView *replay;
ReplaySavePayloadHeaderView payload;
ReplayPreparationStageView stage1, stage2;
void Phase(int phase, int frame)
{
    *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(scene) + 0x24) = phase;
    scene->time.current = frame;
    scene->time.fraction = static_cast<float>(frame);
    queue->count = 0;
}
template<class T> T &Field(int offset)
{
    return *reinterpret_cast<T *>(reinterpret_cast<unsigned char *>(scene) + offset);
}
void StyleReset()
{
    assert(g_AsciiScene->selectedIndex == -1);
    assert(*reinterpret_cast<unsigned int *>(g_AsciiScene->unknown18f94) == 0);
}
}

int main()
{
    g_AsciiScene = static_cast<AsciiSceneView *>(calloc(1, sizeof(AsciiSceneView)));
    queue = reinterpret_cast<AsciiTextQueueFields *>(g_AsciiScene);
    scene = static_cast<TitleSceneView *>(calloc(1, sizeof(TitleSceneView)));
    workspace = static_cast<ScoreRecordingWorkspaceView *>(calloc(1, sizeof(ScoreRecordingWorkspaceView)));
    replay = static_cast<ReplaySessionView *>(calloc(1, sizeof(ReplaySessionView)));
    assert(g_AsciiScene && scene && workspace && replay);
    g_ReplayRecordingWorkspace = workspace;
    g_ReplaySession = replay;
    replay->payload = &payload;
    strcpy(payload.name, "PLAYER  ");
    payload.timestamp = 1609459200;
    payload.primarySelection = 1; payload.secondarySelection = 1;
    payload.difficulty = 3; payload.variant = 6;
    payload.slowRate = 1.25f;
    payload.score = 67890; payload.unknown06c = 4;
    stage2.score = 12345; stage2.continueCount = 2;
    // Native per-stage output reads offsets 0Ch and 38h in the next stage.
    *reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(&stage2) + 0x38) = 7;
    replay->cursors[1].unknown010 = reinterpret_cast<unsigned int>(&stage1);
    replay->cursors[2].unknown010 = reinterpret_cast<unsigned int>(&stage2);
    memcpy(reinterpret_cast<unsigned char *>(replay) + 0x1e7, "0427", 4);
    g_AsciiScene->selectedIndex = -1;

    scene->replays[0] = replay;
    scene->replays[25] = replay;
    scene->selection.position.current = 0;
    Phase(2, 10);
    assert(DrawTitleState11(scene) == 1 && queue->count == 25);
    assert(!strncmp(queue->requests[0].text, "No.01 PLAYER", 12));
    assert(strstr(queue->requests[0].text, "MarisaB Lunatic St6"));
    assert(queue->requests[0].color == 0xffffff00u);
    assert(!strcmp(queue->requests[1].text, "No.02 -------- --/--/-- --:-- ------- ------- --- ---%"));
    assert(queue->requests[24].position.y == 440.0f);
    StyleReset();

    scene->selection1d8.position.current = 1;
    Phase(2, 10);
    assert(DrawTitleState11(scene) == 1 && queue->count == 25);
    assert(!strncmp(queue->requests[0].text, "0427  PLAYER", 12));
    assert(!strcmp(g_TitleReplayUserName, "0427"));
    assert(!strcmp(queue->requests[1].text, "User  -------- --/--/-- --:-- ------- ------- --- ---%"));
    StyleReset();

    Field<int>(0x5a78) = 25;
    Phase(4, 0);
    assert(DrawTitleState11(scene) == 1 && queue->count == 1);
    assert(queue->requests[0].position.y == 80.0f);
    Phase(4, 10);
    assert(DrawTitleState11(scene) == 1 && queue->count == 8);
    assert(!strcmp(queue->requests[1].text, "Stage 1  000123457"));
    assert(!strcmp(queue->requests[2].text, "Stage 2  000678904"));
    assert(!strcmp(queue->requests[3].text, "Stage 3  ---------"));
    assert(queue->requests[1].color == 0xffffff00u);
    assert(queue->requests[7].position.y == 236.0f);
    StyleReset();

    // Replay save editor: active header, 91-cell character grid, and
    // native eight-character cursor clamp are all produced by real text.
    scene->selection1d8.position.current = 0;
    Field<int>(0x5a78) = 0;
    strcpy(&Field<char>(0x5978), "PLAYER  ");
    Field<int>(0x5984) = 8;
    scene->selection5990.position.current = 90;
    Phase(3, 10);
    assert(DrawTitleState15(scene) == 1 && queue->count == 94);
    assert(strstr(queue->requests[0].text, "MarisaB Lunatic All"));
    assert(!strcmp(queue->requests[1].text, "PLAYER  "));
    assert(!strcmp(queue->requests[2].text, "_") && queue->requests[2].position.x == 175.0f);
    assert(!strcmp(queue->requests[3].text, "A"));
    assert(static_cast<unsigned char>(queue->requests[93].text[0]) == 0x80);
    assert(queue->requests[93].color == 0xffffff00u);
    StyleReset();
    Phase(2, 10);
    assert(DrawTitleState15(scene) == 1 && queue->count == 25);
    assert(!strncmp(queue->requests[0].text, "No.01 PLAYER", 12));
    StyleReset();

    free(replay); free(workspace); free(scene); free(g_AsciiScene);
    return 0;
}
