#include "ReplayPauseDrawing.hpp"
#include "ReplayMenuSlotSave.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "AsciiTextQueue.hpp"
#include "AnimationVmBindings.hpp"
#include "RuntimeSurfaceCapture.hpp"
#include "TitleNameEntry.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

AsciiSceneView *g_AsciiScene;
RenderBatchView *g_RenderBatch;
MainRuntimeView g_MainRuntime;
ReplaySessionView *g_ReplaySession;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
int g_SessionHostPrimarySelection, g_SessionHostSecondarySelection, g_SecondaryActorDifficulty;
unsigned int g_StageVariant;

namespace
{
SessionReplayOwnerView *owner;
ReplayPauseStateFieldsView *fields;
AsciiTextQueueFields *queue;
ScoreRecordingWorkspaceView *workspace;
ReplaySessionView *replay;
ReplaySavePayloadHeaderView payload;
SceneAnimationVmView *background, *child, *overlay;
AnimationBindingListsView *lists;

void Begin(int mode)
{
    fields->mode = mode;
    queue->count = 0;
    g_AsciiScene->selectedIndex = -1;
    *reinterpret_cast<unsigned int *>(g_AsciiScene->unknown18f94) = 0;
}
void Draw()
{
    assert(SessionReplayOwnerDrawCallback(owner) == 1);
    assert(*reinterpret_cast<unsigned int *>(g_AsciiScene->unknown18f94) == 0);
    for (int i = 0; i < queue->count; ++i)
        assert(queue->requests[i].value124 == 1);
}
void Position(int index, float x, float y)
{
    assert(queue->requests[index].position.x == x &&
        queue->requests[index].position.y == y &&
        queue->requests[index].position.z == 0);
}
void Text(int index, const char *expected)
{
    assert(!strcmp(queue->requests[index].text, expected));
}
void Color(int index, unsigned int color)
{
    assert(queue->requests[index].color == color);
}
void Keyboard(int start, float x, float y)
{
    Text(start, "ABCDEFGH");
    Position(start, x, y);
    Text(start + 1, "_");
    Position(start + 1, x + 63, y);
    Color(start + 1, 0xffffff00u);
    for (int i = 0; i < 91; ++i)
    {
        unsigned char expected = i < 88 ? g_TitleNameCharacters[i] :
            i == 88 ? 0x81 : i == 89 ? 0x7f : 0x80;
        assert(static_cast<unsigned char>(queue->requests[start + 2 + i].text[0]) == expected &&
            queue->requests[start + 2 + i].text[1] == 0);
        Position(start + 2 + i, 112.0f + (i % 13) * 18, 320.0f + (i / 13) * 16);
        Color(start + 2 + i, i == fields->second.position.current ? 0xffffff00u : 0xff808080u);
    }
}
}

int main()
{
    owner = static_cast<SessionReplayOwnerView *>(calloc(1, sizeof(*owner)));
    fields = reinterpret_cast<ReplayPauseStateFieldsView *>(owner);
    g_AsciiScene = static_cast<AsciiSceneView *>(calloc(1, sizeof(AsciiSceneView)));
    queue = reinterpret_cast<AsciiTextQueueFields *>(g_AsciiScene);
    workspace = static_cast<ScoreRecordingWorkspaceView *>(calloc(1, sizeof(*workspace)));
    g_ReplayRecordingWorkspace = workspace;
    replay = static_cast<ReplaySessionView *>(calloc(1, sizeof(*replay)));
    g_ReplaySession = replay;
    lists = static_cast<AnimationBindingListsView *>(calloc(1, sizeof(*lists)));
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(lists);
    background = static_cast<SceneAnimationVmView *>(calloc(1, sizeof(*background)));
    child = static_cast<SceneAnimationVmView *>(calloc(1, sizeof(*child)));
    overlay = static_cast<SceneAnimationVmView *>(calloc(1, sizeof(*overlay)));
    assert(owner && g_AsciiScene && workspace && replay && lists && background && child && overlay);
    reinterpret_cast<RuntimeSurfaceCaptureView *>(&g_MainRuntime)->overlayVm = overlay;
    AnimationBindingNodeView lookup;
    lookup.vm = reinterpret_cast<AnimationBindingVmView *>(background);
    lookup.next = 0;
    lists->first = &lookup;
    background->id = 42;
    background->drawNode.vm = background;
    background->drawNode.next = &child->drawNode;
    child->drawNode.vm = child;
    child->scriptId = 0x4f;
    child->color = 0x12345678;
    fields->backgroundId.value = 42;

    // Use a real deterministic local timestamp for the date-formatting checks.
    tm date;
    memset(&date, 0, sizeof(date));
    date.tm_year = 109; date.tm_mon = 7; date.tm_mday = 15; date.tm_hour = 12;
    date.tm_isdst = -1;
    payload.timestamp = _mktime64(&date);
    assert(payload.timestamp > 0);
    strcpy(payload.name, "PLAYER");
    payload.primarySelection = 1;
    payload.secondarySelection = 1;
    payload.difficulty = 2;
    payload.variant = 3;
    replay->payload = &payload;
    fields->replays[2] = replay;
    fields->first.position.current = 2;
    fields->second.position.current = 89;
    strcpy(fields->name, "ABCDEFGH");
    fields->nameLength = 8;
    g_StageVariant = 6;

    // The full 17-mode selector includes nine modes that draw nothing.
    for (int mode = 9; mode <= 25; ++mode)
    {
        Begin(mode);
        fields->firstTime.current = 5;
        fields->unknown1f8 = 1;
        Draw();
        assert(overlay->color == 0xff345678u);
        if (mode == 9 || mode == 16 || mode == 23)
        {
            assert(queue->count == 25);
            Text(0, "No.01 -------- --/--/-- ------- - St-");
            Text(2, "No.03 PLAYER 09/08/15 MarisaB H St3");
            Position(0, 48, 64);
            Position(24, 48, 424);
            Color(2, 0xffffff00u); Color(1, 0xff808080u);
        }
        else if (mode == 10 || mode == 17 || mode == 24)
        {
            assert(queue->count == 94);
            Keyboard(0, 102, 159);
            Text(93, "No.03          09/08/15 MarisaB H St6");
            Position(93, 48, 159);
        }
        else if (mode == 18 || mode == 25)
        {
            assert(queue->count == 11);
            Color(1, 0xff808080u); Color(3, 0xff808080u);
        }
        else
            assert(queue->count == 0);
        assert(g_AsciiScene->selectedIndex == -1);
    }

    // Draw ranking from a nonzero character and difficulty bank.
    g_SessionHostPrimarySelection = 2;
    g_SessionHostSecondarySelection = 1;
    g_SecondaryActorDifficulty = 3;
    StoredScoreEntryView &entry = workspace->records[5].entries[3][2];
    entry.score = 1234; entry.stage = 6; entry.rank = 7; entry.timestamp = payload.timestamp;
    strcpy(entry.name, "RANK");
    Begin(18);
    fields->unknown1f8 = 0;
    Draw();
    assert(queue->count == 104);
    Text(0, "            Score Ranking!!");
    Keyboard(1, 75, 132);
    Text(96, " 3 RANK 0000012347 09/08/15 Stage 6");
    Position(96, 48, 132);
    Color(96, 0xffffff00u);
    Text(94, " 1  0000000000 --/--/-- Stage -");
    Color(94, 0xff808080u);

    Begin(10);
    fields->firstTime.current = 10;
    fields->nameLength = 3;
    Draw();
    Position(0, 102, 224); Position(1, 129, 224);
    // A valid background without the relevant script preserves the old tint.
    child->scriptId = 0x50;
    overlay->color = 0x11223344u;
    Begin(0); Draw();
    assert(!queue->count && overlay->color == 0x11223344u && fields->backgroundId.value == 42);
    fields->backgroundId.value = 43;
    Begin(0); Draw();
    assert(!queue->count && fields->backgroundId.value == 0);
    free(overlay); free(child); free(background); free(lists);
    free(replay); free(workspace); free(g_AsciiScene); free(owner);
    return 0;
}
