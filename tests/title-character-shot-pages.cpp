#include "TitleCharacterPage.hpp"
#include "TitleShotPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "title-animation-factory-stub.hpp"
#include "SceneTransitionCreation.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "MainRuntime.hpp"
#include "SoundEffectEnqueue.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
MainRuntimeView g_MainRuntime;
InputStateView g_InputState;
float g_AnimationTimeScale = 1.0f;
int g_SecondaryActorDifficulty;
int g_TitleSavedCharacterIndex, g_TitleSavedShotIndex;
int g_SessionHostPrimarySelection, g_SessionHostSecondarySelection;
unsigned int g_StageVariant, g_NextStageVariant, g_StageResourceFlags;
const char *g_SessionHostAssetTables[8][16];
const char **g_SessionHostAssetTable;

namespace
{
TitleSceneView *scene;
MenuJoystickView *menu;
ScoreRecordingWorkspaceView *workspace;
SceneVmRegistryView *registry;
SceneAnimationVmView *vms;
SceneVmNodeView nodes[48];
int used, sound, sounds, fades, overlays, transitions, executes;
unsigned int &Slot(int index)
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[index];
}
unsigned char &ClearFlag(int index)
{
    return reinterpret_cast<unsigned char *>(workspace)[0x1e9d0 + index];
}
int &Mode()
{
    return reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode;
}
SceneAnimationVmView *Find(unsigned int id)
{
    return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch, AnimationVmId(id)));
}
SceneAnimationVmView *MakeVm(int script)
{
    assert(used < 48);
    SceneAnimationVmView *vm = &vms[used];
    vm->id = used + 100;
    vm->scriptId = static_cast<short>(script);
    vm->flags.value = 0x402;
    vm->event = -1;
    vm->drawNode.vm = vm;
    vm->drawNode.previous = &vm->drawNode;
    SceneVmNodeView *node = &nodes[used++];
    node->vm = vm;
    node->next = registry->first;
    registry->first = node;
    return vm;
}
void Append(SceneVmNodeView *&tail, int script)
{
    tail->next = &MakeVm(script)->drawNode;
    tail = tail->next;
}
SceneAnimationVmView *Related(int slot, int script)
{
    SceneAnimationVmView *root = Find(Slot(slot));
    assert(root);
    for (SceneVmNodeView *node = &root->drawNode; node; node = node->next)
        if (node->vm->scriptId == script) return node->vm;
    assert(!"missing fixture related script");
    return 0;
}
void Reset(int rank, int character, int savedShot)
{
    memset(scene, 0, sizeof(*scene));
    memset(workspace, 0, sizeof(*workspace));
    memset(vms, 0, 48 * sizeof(*vms));
    memset(nodes, 0, sizeof(nodes));
    memset(&g_MainRuntime, 0, sizeof(g_MainRuntime));
    registry->first = registry->second = 0;
    g_SecondaryActorDifficulty = rank;
    g_TitleSavedCharacterIndex = g_SessionHostPrimarySelection = character;
    g_TitleSavedShotIndex = g_SessionHostSecondarySelection = savedShot;
    g_StageResourceFlags = g_StageVariant = g_NextStageVariant = 0;
    g_SessionHostAssetTable = 0;
    used = sound = sounds = fades = overlays = transitions = executes = 0;
    scene->menuFile = scene;
    scene->selection.wrapEnabled = 1;
    scene->selection.position.count = 4;
    scene->selection.position.current = rank;
    PushMenuSelection(&scene->selection);
    scene->selection.position.count = 3;
    scene->selection.position.current = character;
    menu->page = 6; menu->state = 0;
    for (int shot = 0; shot < 6; ++shot)
        for (int difficulty = 0; difficulty < 5; ++difficulty)
            workspace->records[shot].difficultyCounts[difficulty] = 1;
}
void Step(int frame, unsigned int pressed = 0, unsigned int repeat = 0)
{
    scene->time.current = frame;
    g_InputState.pressed = pressed; g_InputState.repeat = repeat;
    if (menu->page == 6) assert(UpdateTitleState6(scene) == 1);
    else { assert(menu->page == 7); assert(UpdateTitleState7(scene) == 1); }
}
void Open()
{
    Step(0); assert(menu->state == 1);
    Step(6); assert(menu->state == 1);
    Step(7); assert(menu->state == 2);
}
void ConfirmCharacter()
{
    Step(8, 1); assert(menu->state == 3 && sound == 7);
    Step(13); assert(menu->page == 6);
    Step(14); assert(menu->page == 7 && menu->state == 0);
    assert(!Slot(111) && scene->selection.depth == 2);
}
void ConfirmShot()
{
    Step(8, 1); assert(menu->state == 3 && sound == 7);
}
}

AnimationVmId __stdcall CreateSceneAnimationVmId(void *file, int script, int layer,
    const CameraVector *position, unsigned int flags)
{
    assert(file == scene->menuFile && layer == 23 && !position && !flags);
    SceneAnimationVmView *vm = MakeVm(script);
    SceneVmNodeView *tail = &vm->drawNode;
    if (script == 143)
    {
        for (int i = 0; i < 3; ++i)
        {
            Append(tail, 133 + i);
            Append(tail, 136 + i);
            Append(tail, 140 + i);
        }
        Append(tail, 95); Append(tail, 96);
    }
    else if (script >= 175 && script <= 180)
    {
        int character = (script - 175) % 3;
        Append(tail, 144 + character * 4);
        Append(tail, 145 + character * 4);
        Append(tail, 168); Append(tail, 169);
    }
    else assert(script == 111 || script == 112);
    return AnimationVmId(vm->id);
}
int __stdcall ExecuteAnimationVm(AnimationVmView *vm) { assert(vm); ++executes; return 0; }
void __fastcall QueueMenuSound(int ignored, int value) { assert(!ignored); sound = value; ++sounds; }
int __stdcall QueueSessionMusicFade(float seconds) { assert(seconds == 1.0f); ++fades; return 0; }
void __stdcall ShowSessionTransitionOverlay(float x, float y)
{ assert(x == 480.0f && y == 392.0f); ++overlays; }
void *__stdcall CreateStageTransition(int kind, int duration, int a, int b, int c, int priority)
{ assert(kind == 5 && duration == 32 && !a && !b && !c && priority == 64); ++transitions; return 0; }

int main()
{
    scene = static_cast<TitleSceneView *>(calloc(1, sizeof(TitleSceneView)));
    menu = reinterpret_cast<MenuJoystickView *>(scene);
    workspace = static_cast<ScoreRecordingWorkspaceView *>(calloc(1, sizeof(ScoreRecordingWorkspaceView)));
    registry = static_cast<SceneVmRegistryView *>(calloc(1, sizeof(SceneVmRegistryView)));
    vms = static_cast<SceneAnimationVmView *>(calloc(48, sizeof(SceneAnimationVmView)));
    assert(scene && workspace && registry && vms);
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(registry);
    g_ReplayRecordingWorkspace = workspace;

    // Same character retains the remembered shot. A missing clear-count
    // marker is hidden even if another shot's clear count is nonzero.
    Reset(2, 1, 1);
    workspace->records[3].difficultyCounts[2] = 0;
    Open();
    assert(Related(143, 136)->flags.value == 0x402);
    assert(Related(143, 137)->flags.value == 0x400);
    assert(Related(143, 138)->flags.value == 0x402);
    Step(8, 1);
    assert(Related(143, 141)->event == 6 && Related(143, 134)->event == 6);
    assert(Related(143, 95)->event == 6 && Related(143, 96)->event == 6);
    assert(Related(143, 133)->event == 1 && Related(143, 135)->event == 1);
    for (int i = 136; i <= 138; ++i) assert(Related(143, i)->event == 1);
    Step(14);
    assert(menu->page == 7 && g_SessionHostPrimarySelection == 1 &&
        scene->selection.position.current == 1 && g_SessionHostSecondarySelection == 1);
    Open();
    assert(Slot(176) && Related(176, 168)->flags.value == 0x402 &&
        Related(176, 169)->flags.value == 0x400);
    ConfirmShot();
    assert(fades == 1 && Related(176, 149)->event == 6);
    Step(10); assert(overlays == 1 && transitions == 1);
    Step(39); assert(!Mode());
    Step(40); assert(menu->page == 2 && Mode() == 7 && g_StageVariant == 1 &&
        g_NextStageVariant == 1 && g_SessionHostAssetTable == g_SessionHostAssetTables[1]);
    assert(g_TitleSavedShotIndex == 1 && g_SessionHostSecondarySelection == 1);

    // Changed character resets the remembered shot, without prematurely
    // overwriting the prior session shot field.
    Reset(1, 0, 1); Open(); Step(8, 0x20);
    assert(scene->selection.position.current == 1 && sound == 10);
    ConfirmCharacter();
    assert(g_TitleSavedCharacterIndex == 1 && g_TitleSavedShotIndex == 0);
    assert(scene->selection.position.current == 0 && g_SessionHostSecondarySelection == 1);
    g_StageResourceFlags = 0x10;
    Open(); ConfirmShot(); assert(!fades);
    Step(10);
    assert(menu->page == 8 && !Slot(112) && !Mode() && !overlays && !transitions);
    assert(g_TitleSavedShotIndex == 0 && g_SessionHostSecondarySelection == 0);

    // Only the third character's second shot has an Extra unlock.
    Reset(4, 0, 0); ClearFlag(5) = 0x10;
    Open();
    assert(scene->selection.position.current == 2 && scene->selection.excludedCount == 2);
    assert(scene->selection.excluded[0] == 0 && scene->selection.excluded[1] == 1);
    ConfirmCharacter(); Open();
    assert(Slot(180) && scene->selection.position.current == 1 &&
        scene->selection.excludedCount == 1 && scene->selection.excluded[0] == 0);
    ConfirmShot(); assert(Related(180, 153)->event == 6 && fades == 1);
    Step(10); Step(40);
    assert(menu->page == 2 && Mode() == 7 && g_StageVariant == 7 &&
        g_NextStageVariant == 7 && g_SessionHostAssetTable == g_SessionHostAssetTables[7]);

    Reset(2, 1, 0); Open(); ConfirmCharacter(); Open();
    Step(8, 0x20);
    unsigned int root = Slot(176), side = Slot(112);
    Step(9, 0x102); assert(menu->state == 4 && sound == 9);
    Step(5); assert(Slot(112) == side);
    Step(6); assert(menu->page == 6 && !Slot(176) && !Slot(112));
    assert(Find(root)->event == 1 && Find(side)->event == 1);
    assert(g_TitleSavedShotIndex == 1 && scene->selection.depth == 1);
    Open(); root = Slot(143); side = Slot(111);
    Step(8, 0x102); Step(6);
    assert(menu->page == 5 && !Slot(143) && !Slot(111) && !scene->selection.depth);
    assert(Find(root)->event == 1 && Find(side)->event == 1);

    free(vms); free(registry); free(workspace); free(scene);
    return 0;
}
