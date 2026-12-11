#include "TitleSceneLifetime.hpp"
#include "TitleMenuState.hpp"
#include "TitleMainPage.hpp"
#include "TitleOptionsPage.hpp"
#include "TitleDifficultyPage.hpp"
#include "TitleCharacterPage.hpp"
#include "TitleShotPage.hpp"
#include "TitleStageSelection.hpp"
#include "TitleHistoryPage.hpp"
#include "TitleReplayPage.hpp"
#include "TitleMusicPage.hpp"
#include "TitleNameEntry.hpp"
#include "MenuJoystick.hpp"
#include "AsciiSceneLifetime.hpp"
#include "ReplayStartup.hpp"
#include "ReplayPauseStates.hpp"
#include "MainRuntime.hpp"
#include "SessionHostState.hpp"
#include "SoundQueue.hpp"
#include "InputBackend.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <new>

int __stdcall UpdateTitleScene(TitleSceneView *);
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
MainRuntimeView g_MainRuntime;
InputStateView g_InputState;
SoundManagerQueueView g_SoundManagerQueue;
ReplaySessionView *g_ReplaySession;
ChainManagerView *g_ChainManager;
unsigned int g_InputRuntimeFlags, g_StageResourceFlags, g_StageVariant, g_NextStageVariant;
int g_SecondaryActorDifficulty;
int g_SessionHostPrimarySelection, g_SessionHostSecondarySelection;
const char *g_SessionHostAssetTables[8][16];
const char **g_SessionHostAssetTable;
float g_AnimationTimeScale = 1.0f;
char g_ReplaySessionFilename[256];

namespace
{
TitleSceneView *scene;
MenuJoystickView *menu;
SceneVmRegistryView *registry;
SceneAnimationVmView *vms;
SceneVmNodeView nodes[6];
AnimationDocumentView *files[5];
unsigned char *stored;
ChainElement draw;
int calls[16], totalCalls, lastPage, loads, selectedStage;
int commands[16], commandCount;
char commandText[16][256], lastFilename[256];
ReplayPreparationStageView stage;

int &MusicDelay()
{
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(scene)+0x5c14);
}
unsigned int &MusicFlags()
{
    return *reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(scene)+0x5c18);
}
SessionMainRuntimePrefixView &Runtime()
{
    return *reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime);
}
void Reset()
{
    assert(!g_ReplaySession);
    memset(scene, 0, sizeof(*scene));
    memset(&draw, 0, sizeof(draw));
    memset(&g_InputState, 0, sizeof(g_InputState));
    memset(&g_MainRuntime, 0, sizeof(g_MainRuntime));
    memset(stored, 0, 0x1ea00);
    memset(vms, 0, 6 * sizeof(*vms));
    memset(nodes, 0, sizeof(nodes));
    memset(calls, 0, sizeof(calls));
    totalCalls = commandCount = loads = 0;
    lastPage = -1;
    g_RuntimeTitleEntrySelection = g_TitleIdleFrames = g_TitleDemoIndex = g_TitleSavedDifficulty = 0;
    g_StageResourceFlags = g_StageVariant = g_NextStageVariant = g_InputRuntimeFlags = 0;
    g_SessionHostPrimarySelection = g_SessionHostSecondarySelection = 0;
    g_SessionHostAssetTable = 0;
    g_SecondaryActorDifficulty = 2;
    g_AnimationTimeScale = 1.0f;
    scene->drawChain = &draw;
    scene->time.flags = 1;
    scene->time.scale = &g_AnimationTimeScale;
    scene->selection.position.count = 8;
    scene->selection.wrapEnabled = 1;
    AnimationDocumentSlotsView *slots = reinterpret_cast<AnimationDocumentSlotsView *>(registry);
    slots->files[5] = files[0]; slots->files[6] = files[1];
    slots->files[2] = files[2]; slots->files[0] = files[3];
    registry->first = &nodes[0]; registry->second = &nodes[3];
    for (int i = 0; i < 6; ++i)
    {
        vms[i].id = 100+i;
        vms[i].event = -1;
        vms[i].drawNode.vm = &vms[i];
        vms[i].drawNode.previous = &vms[i].drawNode;
        vms[i].file = files[i < 5 ? i : 4];
        nodes[i].vm = &vms[i];
        nodes[i].next = i == 2 || i == 5 ? 0 : &nodes[i+1];
    }
    g_AsciiScene->transitionVmId = 105;
}
int Page(int value, TitleSceneView *owner)
{
    assert(owner == scene && menu->page == value);
    ++calls[value]; ++totalCalls; lastPage = value;
    return 1;
}
void Step()
{
    assert(UpdateTitleScene(scene) == 1);
}
void CheckInitialRetirement()
{
    assert(!g_AsciiScene->transitionVmId && vms[5].event == 1);
    for (int i = 0; i < 4; ++i) assert(vms[i].flags.value & 0x10000000);
    assert(!(vms[4].flags.value & 0x10000000));
}
}

// The page bodies have their own fixtures. Here the page dispatch interface
// records the exact selected owner without replacing the dispatcher itself.
int __stdcall UpdateTitleState1(TitleSceneView *s) { return Page(1,s); }
int __stdcall UpdateTitleState3(TitleSceneView *s) { return Page(3,s); }
int __stdcall UpdateMenuJoystickPage(MenuJoystickView *s)
{ return Page(4,reinterpret_cast<TitleSceneView *>(s)); }
int __stdcall UpdateTitleState5(TitleSceneView *s) { return Page(5,s); }
int __stdcall UpdateTitleState6(TitleSceneView *s) { return Page(6,s); }
int __stdcall UpdateTitleState7(TitleSceneView *s) { return Page(7,s); }
int __stdcall UpdateTitleState8(TitleSceneView *s) { return Page(8,s); }
int __stdcall UpdateTitleState10(TitleSceneView *s) { return Page(10,s); }
int __stdcall UpdateTitleState11(TitleSceneView *s) { return Page(11,s); }
int __stdcall UpdateTitleState13(TitleSceneView *s) { return Page(13,s); }
int __stdcall UpdateTitleState14(TitleSceneView *s) { return Page(14,s); }
int __fastcall UpdateTitleState15(TitleSceneView *s) { return Page(15,s); }

int __stdcall ReadReplayMenuSlot(ReplaySessionView *replay, const char *filename)
{
    ++loads;
    strcpy(lastFilename, filename);
    ReplayStartupPayloadView *payload = static_cast<ReplayStartupPayloadView *>(operator new(sizeof(ReplayStartupPayloadView)));
    memset(payload, 0, sizeof(*payload));
    payload->primarySelection = 2; payload->secondarySelection = 1;
    payload->difficulty = 4;
    replay->payload = payload;
    assert(selectedStage >= 0 && selectedStage < 8);
    reinterpret_cast<ReplayPreparationCursorView *>(&replay->cursors[selectedStage])->stage = &stage;
    return 0;
}
void __stdcall UnregisterChainElement(ChainManagerView *, ChainElement *)
{ assert(!"unexpected replay chain"); }
int __stdcall ExecuteAnimationVm(AnimationVmView *)
{ assert(!"unexpected interpreter"); return 0; }
void __stdcall EnqueueSoundCommand(SoundManagerQueueView *queue, int opcode, int value, const char *text)
{
    assert(queue == &g_SoundManagerQueue && value == 0 && commandCount < 16);
    commands[commandCount] = opcode;
    strcpy(commandText[commandCount++], text);
}

int main()
{
    assert(!g_RuntimeTitleEntrySelection && !g_TitleIdleFrames && !g_TitleDemoIndex &&
        !g_TitleSavedDifficulty && !g_TitleSavedReplaySlot && !g_TitlePracticeStageIndex &&
        !g_TitleSavedCharacterIndex && !g_TitleSavedShotIndex);
    for (int i=0; i<256; ++i) assert(!g_TitlePracticeKeyboardKeys[i]);
    scene = static_cast<TitleSceneView *>(calloc(1, sizeof(TitleSceneView)));
    menu = reinterpret_cast<MenuJoystickView *>(scene);
    registry = static_cast<SceneVmRegistryView *>(calloc(1, sizeof(SceneVmRegistryView)));
    vms = static_cast<SceneAnimationVmView *>(calloc(6, sizeof(SceneAnimationVmView)));
    g_AsciiScene = static_cast<AsciiSceneView *>(calloc(1, sizeof(AsciiSceneView)));
    stored = static_cast<unsigned char *>(calloc(1, 0x1ea00));
    assert(scene && registry && vms && g_AsciiScene && stored);
    for (int i=0; i<5; ++i)
    {
        files[i] = static_cast<AnimationDocumentView *>(calloc(1, sizeof(AnimationDocumentView)));
        assert(files[i]);
    }
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(registry);
    g_ReplayRecordingWorkspace = reinterpret_cast<ReplayRecordingWorkspacePrefixView *>(stored);

    Reset();
    Step();
    CheckInitialRetirement();
    assert(menu->page == 1 && calls[1] == 1 && g_RuntimeTitleEntrySelection == 1);
    assert(draw.flags & 2);
    assert(MusicFlags() == 3 && MusicDelay() == 0 && !commandCount);
    assert(scene->time.current == 1 && scene->time.previous == 0);
    Runtime().settings = 0x10;
    for (int i=1; i<5; ++i) { Step(); assert(!commandCount && MusicDelay() == i); }
    Step();
    assert(commandCount == 3 && commands[0] == 1 && commands[1] == 4 && commands[2] == 2);
    assert(!strcmp(commandText[0], "bgm/th12_01.wav") && !strcmp(commandText[1], "dummy"));
    assert(stored[0x1e9da] == 1 && MusicFlags() == 2 && !MusicDelay());

    Reset();
    g_RuntimeTitleEntrySelection = 1;
    g_StageResourceFlags = 0x20;
    g_TitleSavedDifficulty = 4;
    Step();
    assert(menu->page == 1 && lastPage == 1 && g_SecondaryActorDifficulty == 4);
    assert(scene->selection.position.current == 1 && !(g_StageResourceFlags & 0x20));
    assert(!(MusicFlags() & 3) && !commandCount);

    Reset();
    g_RuntimeTitleEntrySelection = 2;
    Step(); CheckInitialRetirement();
    assert(menu->page == 11 && lastPage == 11 && totalCalls == 1);
    assert(scene->selection.position.current == 3 && scene->selection.depth == 1);
    assert(g_RuntimeTitleEntrySelection == 1 && draw.flags & 2);

    Reset();
    g_RuntimeTitleEntrySelection = 3;
    Step(); CheckInitialRetirement();
    assert(menu->page == 14 && lastPage == 14 && totalCalls == 1);
    assert(scene->selection.position.current == 0 && scene->selection.depth == 1);
    assert(!MusicFlags() && !commandCount);

    Reset(); menu->page = 1;
    g_TitleIdleFrames = 1798; selectedStage = 3;
    Step(); assert(g_TitleIdleFrames == 1799 && !loads);
    Step();
    assert(loads == 1 && !strcmp(lastFilename, "demo/demo2.rpy"));
    assert(!strcmp(g_ReplaySessionFilename, lastFilename) && g_TitleDemoIndex == 1);
    assert(!g_TitleIdleFrames && Runtime().mode == 13 && g_StageVariant == 3 && g_NextStageVariant == 3);
    assert(g_SessionHostAssetTable == g_SessionHostAssetTables[3] &&
        g_SessionHostPrimarySelection == 2 && g_SessionHostSecondarySelection == 1);
    assert(g_TitleSavedDifficulty == 2 && g_SecondaryActorDifficulty == 4 &&
        (g_StageResourceFlags & 0x20) && !(g_StageResourceFlags & 0x40));
    g_TitleIdleFrames = 1799; g_InputState.current = 1;
    Step(); assert(!g_TitleIdleFrames && loads == 1);
    g_InputState.current = 0x10000;
    g_TitleIdleFrames = 1799; selectedStage = 7;
    Step(); assert(loads == 2 && !strcmp(lastFilename, "demo/demo1.rpy") && g_TitleDemoIndex == 2);
    g_TitleIdleFrames = 1799; selectedStage = 1;
    Step(); assert(loads == 3 && !strcmp(lastFilename, "demo/demo0.rpy") && g_TitleDemoIndex == 0);

    const int pages[] = {1,3,4,5,6,7,8,10,11,13,14,15};
    for (int i=0; i<12; ++i)
    {
        Reset(); menu->page = pages[i];
        Step(); assert(lastPage == pages[i] && totalCalls == 1 && scene->time.current == 1);
    }
    Reset(); menu->page = 2;
    Step(); assert(Runtime().mode == 3 && commandCount == 1 && commands[0] == 3);
    g_InputRuntimeFlags = 0x2000; Runtime().settings = 0x10;
    Step(); assert(Runtime().mode == 2 && commands[1] == 4);
    menu->page = 9; Step(); menu->page = 12; Step();
    assert(!totalCalls && commandCount == 4);
    menu->page = 16; Step(); assert(commandCount == 4 && scene->time.current == 5);
    g_AnimationTimeScale = 0.5f;
    Step(); assert(scene->time.previous == 5 && scene->time.current == 5 && scene->time.fraction == 5.5f);
    Step(); assert(scene->time.previous == 5 && scene->time.current == 6 && scene->time.fraction == 6.0f);

    for (int i=0; i<5; ++i) free(files[i]);
    free(stored); free(g_AsciiScene); free(vms); free(registry); free(scene);
    return 0;
}
