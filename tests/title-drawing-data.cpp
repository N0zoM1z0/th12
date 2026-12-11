#include "TitleDrawingData.hpp"
#include "TitleSceneLifetime.hpp"
#include "AsciiTextQueue.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "RuntimeSessionLifetime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

AsciiSceneView *g_AsciiScene;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
SessionSettingsPrefixView g_SessionSettings;

int __stdcall DrawTitleState8(TitleSceneView *);
int __stdcall DrawTitleState10(TitleSceneView *);

namespace
{
AsciiTextQueueFields *queue;
TitleSceneView *scene;
ScoreRecordingWorkspaceView *workspace;
int &Setting(int offset)
{
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_SessionSettings) + offset);
}
void Reset(int phase, int frame)
{
    memset(g_AsciiScene, 0, sizeof(*g_AsciiScene));
    memset(scene, 0, sizeof(*scene));
    memset(workspace, 0, sizeof(*workspace));
    scene->time.current = frame;
    *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(scene) + 0x24) = phase;
    g_AsciiScene->selectedIndex = -1;
}
void AssertStage(int index, unsigned int color, const char *text)
{
    const AsciiQueuedText &request = queue->requests[index];
    assert(request.color == color);
    assert(request.position.x == 296.0f && request.position.y == 216.0f + 18.0f * index);
    assert(!strcmp(request.text, text));
    assert(request.value124 == 1);
}
void AssertResetStyle()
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
    assert(g_AsciiScene && scene && workspace);
    g_ReplayRecordingWorkspace = workspace;
    assert(!strcmp(g_TitleStageNames[0], "test   "));
    assert(!strcmp(g_TitleStageNames[7], "Extra  "));
    assert(!strcmp(g_TitleStageNames[8], "Clear  "));
    assert(!strcmp(g_TitleStageNames[9], "ExClear"));

    // Distinct primary/secondary indices ensure the pair is not transposed.
    Reset(2, 10);
    Setting(0x50) = 2; Setting(0x54) = 1; Setting(0x68) = 3;
    scene->selection.position.current = 1;
    workspace->records[5].stages[3][0].value = 12345;
    workspace->records[5].stages[3][0].available = 1;
    workspace->records[5].stages[3][1].value = 98765;
    workspace->records[5].stages[3][1].available = 1;
    workspace->records[4].stages[3][2].available = 1;
    assert(DrawTitleState8(scene) == 1 && queue->count == 6);
    AssertStage(0, 0xff808080u, "Stage 1  000123450");
    AssertStage(1, 0xffffff00u, "Stage 2  000987650");
    AssertStage(2, 0xff808080u, "Stage 3  ---------");
    AssertResetStyle();
    queue->count = 0;
    scene->selection.position.current = 2;
    assert(DrawTitleState8(scene) == 1);
    AssertStage(2, 0xffdfdfdfu, "Stage 3  ---------");
    queue->count = 0;
    *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(scene) + 0x24) = 3;
    scene->selection.position.current = 1;
    scene->time.current = 2;
    assert(DrawTitleState8(scene) == 1);
    AssertStage(1, 0xff000000u, "Stage 2  000987650");
    Reset(2, 9);
    assert(DrawTitleState8(scene) == 1 && queue->count == 0);
    AssertResetStyle();

    Reset(2, 10);
    scene->selection.position.current = 3;
    scene->selection100.position.current = 2;
    StoredCharacterRecordView &record = workspace->records[3];
    record.count = 42;
    record.frames = 216000 + 2 * 3600 + 3 * 60;
    record.difficultyCounts[2] = 17;
    for (int i = 0; i < 10; ++i)
    {
        record.entries[2][i].score = 100000 - i * 1000;
        strcpy(record.entries[2][i].name, "ABCDEFGH");
        record.entries[2][i].rank = 2;
    }
    assert(DrawTitleState10(scene) == 1 && queue->count == 13);
    assert(!strcmp(queue->requests[0].text, " 1  ABCDEFGH     1000002  ----/--/-- --:--  Stage -  ---%"));
    assert(queue->requests[0].color == 0xffffffffu);
    assert(queue->requests[9].color == 0xff6f6fffu);
    assert(!strcmp(queue->requests[10].text, "       42"));
    assert(!strcmp(queue->requests[11].text, "  1:02:03"));
    assert(!strcmp(queue->requests[12].text, "       17"));
    assert(queue->requests[12].position.x == 328.0f && queue->requests[12].position.y == 414.0f);
    AssertResetStyle();
    queue->count = 0;
    scene->selection1d8.position.current = 1;
    assert(DrawTitleState10(scene) == 1 && queue->count == 3);
    assert(!strcmp(queue->requests[1].text, "  1:02:03"));
    AssertResetStyle();
    free(workspace); free(scene); free(g_AsciiScene);
    return 0;
}
