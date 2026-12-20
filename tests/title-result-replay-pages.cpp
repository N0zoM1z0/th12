#include "TitleNameEntryFields.hpp"
#include "ReplayMenuSlotSave.hpp"
#include "ReplaySessionPreparation.hpp"
#include "PauseRecordTimingLifetime.hpp"
#include "AsciiSceneLifetime.hpp"
#include "title-animation-factory-stub.hpp"
#include "MainRuntime.hpp"
#include "RuntimeSessionLifetime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <new>

RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
ReplaySessionView *g_ReplaySession;
ChainManagerView *g_ChainManager;
MainRuntimeView g_MainRuntime;
InputStateView g_InputState;
float g_AnimationTimeScale = 1.0f;
int g_SecondaryActorDifficulty, g_SecondaryActorScore;
int g_SessionHostPrimarySelection, g_SessionHostSecondarySelection;
unsigned int g_StageVariant, g_NextStageVariant;
const char *g_SessionHostAssetTables[9][16];
const char **g_SessionHostAssetTable;
unsigned char g_PauseRecordShotType;
PauseRecordTimingView *g_PauseRecordTiming;
extern const char g_TitleMusicWaveFilename[] = "bgm/th12_01.wav";

namespace
{
TitleSceneView *scene;
MenuJoystickView *menu;
TitleNameEntryFields *fields;
ScoreRecordingWorkspaceView *workspace;
SceneVmRegistryView *registry;
SceneAnimationVmView *vms;
SceneVmNodeView nodes[32];
PauseRecordTimingView timing;
int used, sound, sounds, executed, reads, saves, requests, plays, lastTrack, lastIndex;
char lastRequest[64], savedName[12], savedFilename[64];

unsigned int &Slot(int index)
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[index];
}
SceneAnimationVmView *Find(unsigned int id)
{
    return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch, AnimationVmId(id)));
}
StoredScoreEntryView &Score(int row) { return workspace->records[3].entries[2][row]; }

void Reset(bool qualifies)
{
    assert(!g_ReplaySession);
    memset(scene, 0, sizeof(*scene));
    memset(workspace, 0, sizeof(*workspace));
    memset(vms, 0, 32 * sizeof(*vms));
    memset(nodes, 0, sizeof(nodes));
    memset(&g_InputState, 0, sizeof(g_InputState));
    memset(&timing, 0, sizeof(timing));
    registry->first = registry->second = 0;
    timing.elapsed = 25.0;
    timing.limit = 100.0;
    g_PauseRecordTiming = &timing;
    g_SecondaryActorDifficulty = 2;
    g_SecondaryActorScore = qualifies ? 85000 : 0;
    g_SessionHostPrimarySelection = 1;
    g_SessionHostSecondarySelection = 1;
    g_PauseRecordShotType = 3;
    g_StageVariant = g_NextStageVariant = 6;
    g_SessionHostAssetTable = g_SessionHostAssetTables[6];
    for (int row = 0; row < 10; ++row)
    {
        Score(row).score = 100000 - row * 10000;
        strcpy(Score(row).name, "OLD     ");
    }
    strcpy(workspace->metadata.name, qualifies ? "AB      " : "        ");
    scene->menuFile = scene;
    scene->selection.position.count = 8;
    scene->selection.position.current = 4;
    scene->selection.wrapEnabled = 1;
    PushMenuSelection(&scene->selection);
    scene->selection5990.position.count = 999;
    menu->page = 14;
    menu->state = 0;
    g_ReplaySession = new ReplaySessionView;
    g_ReplaySession->payload = operator new(sizeof(ReplaySavePayloadHeaderView));
    memset(g_ReplaySession->payload, 0, sizeof(ReplaySavePayloadHeaderView));
    used = sound = sounds = executed = reads = saves = requests = plays = 0;
}
void Step(int frame, unsigned int pressed = 0, unsigned int repeat = 0)
{
    scene->time.current = frame;
    g_InputState.pressed = pressed;
    g_InputState.repeat = repeat;
    if (menu->page == 14) assert(UpdateTitleState14(scene) == 1);
    else { assert(menu->page == 15); assert(UpdateTitleState15(scene) == 1); }
}
void Key(int key)
{
    scene->selection5990.position.current = key;
    Step(8, 1);
}
void ExitReplay()
{
    Step(8, 0x102); assert(menu->state == 4 && sound == 9);
    Step(5); assert(g_ReplaySession);
    Step(6);
    assert(menu->page == 1 && !g_ReplaySession && !scene->exitVmId && !Slot(117));
    assert(scene->selection.position.current == 4 && !scene->selection.depth);
    for (int i = 0; i < 100; ++i) assert(!scene->replays[i]);
    assert(!strcmp(lastRequest, g_TitleMusicWaveFilename) && lastIndex == 0);
}
}

AnimationVmId __stdcall CreateSceneAnimationVmId(void *file, int script, int layer,
    const CameraVector *position, unsigned int flags)
{
    assert(layer == 23 && !position && !flags && used < 32);
    assert(file == (script == 20 ? g_AsciiScene->transitionFile : scene->menuFile));
    SceneAnimationVmView *vm = &vms[used];
    vm->id = 100 + used;
    vm->scriptId = static_cast<short>(script);
    vm->drawNode.vm = vm;
    vm->drawNode.previous = &vm->drawNode;
    vm->event = -1;
    SceneVmNodeView *node = &nodes[used++];
    node->vm = vm;
    node->next = registry->first;
    registry->first = node;
    return AnimationVmId(vm->id);
}
int __stdcall ExecuteAnimationVm(AnimationVmView *vm)
{ assert(vm); ++executed; return 0; }
void __fastcall QueueMenuSound(int ignored, int value)
{ assert(!ignored); sound = value; ++sounds; }
int __stdcall QueueMusicWaveRequest(int selection, const char *filename)
{ assert(!selection); strcpy(lastRequest, filename); ++requests; return 0; }
int __stdcall PlaySessionMusic(int track, int index)
{ ++plays; lastTrack = track; lastIndex = index; return 0; }

// The real load factory, destructor, input-channel lifetime and delete wrapper
// execute. Disk parsing/serialization are test observation boundaries.
int __stdcall ReadReplayMenuSlot(ReplaySessionView *replay, const char *filename)
{
    assert(reinterpret_cast<ReplayPreparationFieldsView *>(replay)->mode == 2);
    int slot = 0;
    assert(sscanf(filename, "th12_%d.rpy", &slot) == 1 && slot >= 1 && slot <= 25);
    ++reads;
    if (slot != 1 && strcmp(filename, savedFilename)) return -1;
    replay->payload = operator new(sizeof(ReplaySavePayloadHeaderView));
    memset(replay->payload, 0, sizeof(ReplaySavePayloadHeaderView));
    return 0;
}
int __fastcall SaveReplayMenuSlot(const char *filename, const char *name, int flag)
{
    assert(flag == 0 && g_ReplaySession && g_ReplaySession->payload);
    ReplaySavePayloadHeaderView *header =
        static_cast<ReplaySavePayloadHeaderView *>(g_ReplaySession->payload);
    assert(header->variant == 8 && header->timestamp > 0);
    strcpy(savedName, name); strcpy(savedFilename, filename);
    ++saves;
    return 0;
}
void __stdcall UnregisterChainElement(ChainManagerView *, ChainElement *)
{ assert(!"unexpected chain removal"); }

int main()
{
    scene = static_cast<TitleSceneView *>(calloc(1, sizeof(TitleSceneView)));
    fields = reinterpret_cast<TitleNameEntryFields *>(scene);
    menu = reinterpret_cast<MenuJoystickView *>(scene);
    workspace = static_cast<ScoreRecordingWorkspaceView *>(calloc(1, sizeof(ScoreRecordingWorkspaceView)));
    registry = static_cast<SceneVmRegistryView *>(calloc(1, sizeof(SceneVmRegistryView)));
    vms = static_cast<SceneAnimationVmView *>(calloc(32, sizeof(SceneAnimationVmView)));
    g_AsciiScene = static_cast<AsciiSceneView *>(calloc(1, sizeof(AsciiSceneView)));
    assert(scene && workspace && registry && vms && g_AsciiScene);
    g_AsciiScene->transitionFile = workspace;
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(registry);
    g_ReplayRecordingWorkspace = workspace;

    Reset(true);
    Step(0);
    assert(menu->state == 1 && used == 6 && executed == 1);
    assert(!strcmp(lastRequest, g_TitleResultMusicFilename) && lastIndex == 17);
    assert(g_StageVariant == 0 && g_NextStageVariant == 0 &&
        g_SessionHostAssetTable == g_SessionHostAssetTables[0]);
    assert(scene->selection.position.current == 2 && Score(2).score == 85000);
    assert(Score(2).stage == 8 && Score(2).rank == 3 &&
        Score(2).timestamp > 0 && Score(2).metric == 75.0f);
    assert(Score(3).score == 80000 && !fields->committed);
    assert(fields->cursor == 2 && !strcmp(fields->name, "AB      "));
    assert(scene->selection5990.position.current == 90 && scene->selection5990.position.count == 91);
    Step(6); assert(menu->state == 1);
    Step(7); assert(menu->state == 2);
    scene->selection5990.position.current = 0;
    Step(8, 0x40);
    assert(scene->selection5990.position.current == 12 && sound == 10);
    Key(2); assert(fields->cursor == 3 && fields->name[2] == 'C');
    Key(89); assert(fields->cursor == 2 && fields->name[2] == ' ');
    for (int i = 2; i < 8; ++i) Key(i);
    assert(fields->cursor == 8 && scene->selection5990.position.current == 90);
    Key(25); assert(fields->cursor == 8 && fields->name[7] == 'Z');
    Key(90);
    assert(menu->state == 3 && !strcmp(Score(2).name, "ABCDEFGZ") &&
        !strcmp(workspace->metadata.name, "ABCDEFGZ"));
    Step(5); assert(menu->page == 14);
    Step(6); assert(menu->page == 15 && !Slot(116) && !Slot(194) && !Slot(197) && !Slot(200));

    Step(0); assert(menu->state == 1 && reads == 25 && scene->replays[0] && !scene->replays[1]);
    assert(g_StageVariant == 8 && g_NextStageVariant == 8 &&
        g_SessionHostAssetTable == g_SessionHostAssetTables[8]);
    Step(7); assert(menu->state == 2);
    Step(8, 1);
    assert(menu->state == 3 && fields->selectedReplay == 0 && fields->cursor == 8);
    assert(static_cast<ReplaySavePayloadHeaderView *>(g_ReplaySession->payload)->variant == 8);
    Key(89); assert(fields->cursor == 7);
    Key(88); assert(fields->cursor == 8 && fields->name[7] == ' ');
    Key(90);
    assert(menu->state == 2 && saves == 1 && reads == 26 && scene->replays[0]);
    assert(!strcmp(savedFilename, "th12_01.rpy") && !strcmp(savedName, "ABCDEFG "));
    assert(!strcmp(workspace->metadata.name, savedName));
    ExitReplay();

    Reset(false);
    Step(0); assert(fields->committed && scene->selection.position.current == 0);
    assert(Score(0).score == 100000 && Score(9).score == 10000);
    Step(7); Step(8, 0x102); assert(menu->state == 3 && sound == 7);
    Step(6); Step(0); Step(7);
    assert(menu->page == 15 && menu->state == 2);
    Step(8, 1); assert(menu->state == 3 && !fields->cursor);
    int priorSounds = sounds;
    Key(89); assert(menu->state == 3 && sounds == priorSounds);
    Step(8, 0x102); assert(menu->state == 2 && sounds == priorSounds);
    ExitReplay();

    free(g_AsciiScene); free(vms); free(registry); free(workspace); free(scene);
    return 0;
}
