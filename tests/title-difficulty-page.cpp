#include "TitleDifficultyPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "AsciiSceneLifetime.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "title-animation-factory-stub.hpp"
#include "AnimationVmFlagBit.hpp"
#include "AnimationVmRelatedScript.hpp"
#include "SoundEffectEnqueue.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
InputStateView g_InputState;
float g_AnimationTimeScale = 1.0f;
int g_TitleMainDifficulty, g_SecondaryActorDifficulty;
int g_TitleSavedCharacterIndex, g_SessionHostPrimarySelection;

namespace
{
TitleSceneView *scene;
MenuJoystickView *menu;
ScoreRecordingWorkspaceView *workspace;
SceneVmRegistryView *registry;
SceneAnimationVmView *vms;
SceneVmNodeView registryNodes[32];
int used, sounds[32], soundCount, executes, creates;

unsigned int &Slot(int index)
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[index];
}
int &SavedDifficulty()
{
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(scene) + 0x598c);
}
SceneAnimationVmView *Find(unsigned int id)
{
    return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch, AnimationVmId(id)));
}
SceneAnimationVmView *MakeVm(int script)
{
    assert(used < 32);
    SceneAnimationVmView *vm = &vms[used];
    memset(vm, 0, sizeof(*vm));
    vm->id = 100 + used;
    vm->scriptId = static_cast<short>(script);
    vm->flags.value = 0x402;
    vm->drawNode.vm = vm;
    vm->drawNode.previous = &vm->drawNode;
    vm->event = -1;
    SceneVmNodeView *node = &registryNodes[used++];
    node->vm = vm;
    SceneVmNodeView *&head = used % 2 ? registry->first : registry->second;
    node->next = head; head = node;
    return vm;
}
SceneAnimationVmView *Related(int rootSlot, int script)
{
    SceneAnimationVmView *root = Find(Slot(rootSlot));
    assert(root);
    for (SceneVmNodeView *node = &root->drawNode; node; node = node->next)
        if (node->vm->scriptId == script) return node->vm;
    assert(!"missing related script");
    return 0;
}
void Reset(int rank)
{
    memset(scene, 0, sizeof(*scene));
    memset(workspace, 0, sizeof(*workspace));
    memset(vms, 0, 32 * sizeof(*vms));
    memset(registryNodes, 0, sizeof(registryNodes));
    registry->first = registry->second = 0;
    used = creates = soundCount = executes = 0;
    scene->menuFile = scene;
    scene->selection.position.count = 8;
    scene->selection.position.current = 2;
    scene->selection.wrapEnabled = 1;
    PushMenuSelection(&scene->selection);
    scene->selection.position.current = rank >= 4 ? 0 : rank;
    menu->page = 5; menu->state = 0;
    g_TitleMainDifficulty = g_SecondaryActorDifficulty = rank;
    g_TitleSavedCharacterIndex = 2;
    g_SessionHostPrimarySelection = -1;
    SavedDifficulty() = 2;
    memset(&g_InputState, 0, sizeof(g_InputState));
    for (int shot = 0; shot < 6; ++shot)
        for (int difficulty = 0; difficulty < 5; ++difficulty)
            workspace->records[shot].difficultyCounts[difficulty] = 1;
}
void Step(unsigned int pressed = 0, unsigned int repeat = 0)
{
    g_InputState.pressed = pressed; g_InputState.repeat = repeat;
    assert(UpdateTitleState5(scene) == 1);
}
void Open(int slot)
{
    Step();
    assert(menu->state == 1 && scene->time.current == 0);
    assert(creates == 3 && scene->exitVmId && Slot(110) && Slot(slot));
    assert(Find(Slot(slot))->event == scene->selection.position.current + 17);
    scene->time.current = 6; Step(); assert(menu->state == 1);
    scene->time.current = 7; Step(); assert(menu->state == 2);
}
}

// Real event/registry/flag/script services and menu selection are linked.
// Only allocation, script execution and audio are observation boundaries.
AnimationVmId __stdcall CreateSceneAnimationVmId(void *file, int script, int layer,
    const CameraVector *position, unsigned int flags)
{
    assert(layer == 23 && !position && !flags);
    assert(file == (script == 20 ? g_AsciiScene->transitionFile : scene->menuFile));
    assert(script == 20 || script == 110 || script == 131 || script == 132);
    ++creates;
    SceneAnimationVmView *root = MakeVm(script);
    if (script == 131 || script == 132)
    {
        SceneVmNodeView *tail = &root->drawNode;
        for (int child = 121; child <= 125; ++child)
        {
            tail->next = &MakeVm(child)->drawNode;
            tail = tail->next;
        }
        for (int child = 170; child <= 174; ++child)
        {
            tail->next = &MakeVm(child)->drawNode;
            tail = tail->next;
        }
    }
    return AnimationVmId(root->id);
}
int __stdcall ExecuteAnimationVm(AnimationVmView *vm)
{
    assert(vm); ++executes; return 0;
}
void __fastcall QueueMenuSound(int ignored, int sound)
{
    assert(!ignored && soundCount < 32); sounds[soundCount++] = sound;
}

int main()
{
    scene = static_cast<TitleSceneView *>(calloc(1, sizeof(TitleSceneView)));
    menu = reinterpret_cast<MenuJoystickView *>(scene);
    workspace = static_cast<ScoreRecordingWorkspaceView *>(calloc(1, sizeof(ScoreRecordingWorkspaceView)));
    registry = static_cast<SceneVmRegistryView *>(calloc(1, sizeof(SceneVmRegistryView)));
    vms = static_cast<SceneAnimationVmView *>(calloc(32, sizeof(SceneAnimationVmView)));
    g_AsciiScene = static_cast<AsciiSceneView *>(calloc(1, sizeof(AsciiSceneView)));
    assert(scene && workspace && registry && vms && g_AsciiScene);
    g_AsciiScene->transitionFile = workspace;
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(registry);
    g_ReplayRecordingWorkspace = workspace;

    Reset(2);
    workspace->records[4].difficultyCounts[1] = 0;
    workspace->records[5].difficultyCounts[3] = 0;
    Open(131);
    assert(scene->selection.position.count == 4 && executes == 1);
    assert(Related(131, 170)->flags.value == 0x402);
    assert(Related(131, 171)->flags.value == 0x400);
    assert(Related(131, 172)->flags.value == 0x402);
    assert(Related(131, 173)->flags.value == 0x400);
    Step(0, 0x20);
    assert(scene->selection.position.previous == 2 && scene->selection.position.current == 3);
    assert(sounds[soundCount - 1] == 10 && executes == 2 && Find(Slot(131))->event == 10);
    Step(1);
    assert(menu->state == 3 && Find(Slot(131))->event == 6);
    assert(Related(131, 124)->event == 2 && sounds[soundCount - 1] == 7);
    scene->time.current = 13; Step(); assert(menu->page == 5);
    unsigned int side = Slot(110);
    scene->time.current = 14; Step();
    assert(menu->page == 6 && !Slot(110) && Find(side)->event == 1);
    assert(g_TitleMainDifficulty == 3 && g_SecondaryActorDifficulty == 3);
    assert(scene->selection.depth == 2 && scene->selection.savedCurrent[1] == 3);
    assert(scene->selection.position.count == 3 && scene->selection.position.current == 2);
    assert(g_SessionHostPrimarySelection == 2 && scene->selection.wrapEnabled);

    Reset(4); workspace->records[1].difficultyCounts[4] = 0;
    Open(132);
    assert(scene->selection.position.count == 1 && Related(132, 174)->flags.value == 0x400);
    Step(0x20);
    assert(scene->selection.position.current == 0 && soundCount == 0);
    Step(1); assert(menu->state == 3 && Related(132, 125)->event == 2);
    scene->time.current = 14; Step();
    assert(menu->page == 6 && g_SecondaryActorDifficulty == 4 && g_TitleMainDifficulty == 4);

    Reset(4); Open(132);
    unsigned int rootId = Slot(132), exitId = scene->exitVmId;
    side = Slot(110); Step(0x102);
    assert(menu->state == 4 && !Slot(132) && Find(rootId)->event == 1 && sounds[soundCount - 1] == 9);
    scene->time.current = 5; Step(); assert(scene->exitVmId == exitId);
    scene->time.current = 6; Step();
    assert(menu->page == 1 && !scene->exitVmId && !Slot(110));
    assert(Find(side)->event == 1 && Find(exitId)->event == 1);
    assert(g_TitleMainDifficulty == 2 && g_SecondaryActorDifficulty == 2);
    assert(scene->selection.depth == 0 && scene->selection.position.count == 8);

    // Independently verify both recovered flag owners, including the
    // marker-gated related chain, unknown ID and zero ID behavior.
    Reset(1);
    SceneAnimationVmView *root = MakeVm(1), *child = MakeVm(2);
    root->drawNode.next = &child->drawNode;
    root->drawNode.previous = 0;
    unsigned int id = root->id;
    ClearSecondaryAnimationFlagBit1(&id);
    assert(root->flags.value == 0x400 && child->flags.value == 0x400);
    SetSecondaryAnimationFlagBit1(&id);
    assert(root->flags.value == 0x402 && child->flags.value == 0x402);
    root->drawNode.previous = &root->drawNode;
    ClearSecondaryAnimationFlagBit1(&id);
    assert(root->flags.value == 0x400 && child->flags.value == 0x402);
    unsigned int missing = 9999, zero = 0;
    SetSecondaryAnimationFlagBit1(&missing);
    ClearSecondaryAnimationFlagBit1(&zero);
    assert(missing == 9999 && !zero);

    free(g_AsciiScene); free(vms); free(registry); free(workspace); free(scene);
    return 0;
}
