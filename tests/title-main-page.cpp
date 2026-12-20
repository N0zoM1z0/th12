#include "TitleMainPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "title-animation-factory-stub.hpp"
#include "AnimationVmRelatedScript.hpp"
#include "GameplaySceneLifetime.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SecondaryProgramExtension.hpp"
#include "StageTween.hpp"
#include "SoundEffectEnqueue.hpp"
#include <assert.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SecondaryMasterView *g_SecondaryMaster;
InputStateView g_InputState;
unsigned int g_StageResourceFlags;
float g_AnimationTimeScale = 1.0f;
int g_SecondaryActorDifficulty;
extern int g_TitleMainDifficulty;

namespace
{
TitleSceneView *scene;
MenuJoystickView *menu;
SceneVmRegistryView *registry;
SceneAnimationVmView *vms;
SceneVmNodeView registryNodes[32];
unsigned char *stored;
int allocated, published, sounds[32], soundCount;
struct RecordedEvent { unsigned int id; short event; };
RecordedEvent notifications[256], executions[256];
int notifyCount, executeCount;
unsigned int &AtId(int offset)
{
    return *reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(scene) + offset);
}
unsigned int &Slot(int index)
{
    return AtId(0x2c8 + index * 4);
}
unsigned int &Flags()
{
    return AtId(0x5c18);
}
int &SavedDifficulty()
{
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(scene) + 0x598c);
}
void __fastcall OnEvent(AnimationEventVmView *vm, int event)
{
    assert(notifyCount < 256);
    notifications[notifyCount].id = vm->id;
    notifications[notifyCount++].event = static_cast<short>(event);
}
SceneAnimationVmView *MakeVm(int script)
{
    assert(allocated < 32);
    SceneAnimationVmView *vm = &vms[allocated++];
    memset(vm, 0, sizeof(*vm));
    vm->id = allocated + 100;
    vm->scriptId = static_cast<short>(script);
    vm->drawNode.vm = vm;
    // Explicit related-list marker: the general root event does not
    // automatically propagate to the paired related menu scripts here.
    vm->drawNode.previous = &vm->drawNode;
    vm->callback = OnEvent;
    return vm;
}
void Publish(SceneAnimationVmView *vm, bool second)
{
    assert(published < 32);
    SceneVmNodeView *node = &registryNodes[published++];
    node->vm = vm;
    SceneVmNodeView *&head = second ? registry->second : registry->first;
    node->next = head;
    head = node;
}
SceneAnimationVmView *Find(unsigned int id)
{
    return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch, AnimationVmId(id)));
}
void Reset()
{
    memset(scene, 0, sizeof(*scene));
    memset(vms, 0, sizeof(*vms) * 32);
    memset(registryNodes, 0, sizeof(registryNodes));
    registry->first = registry->second = 0;
    memset(stored, 0, 0x1e9d6);
    memset(&g_InputState, 0, sizeof(g_InputState));
    allocated = published = soundCount = notifyCount = executeCount = 0;
    scene->menuFile = scene;
    *reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(scene) + 0x18) = stored;
    scene->selection.position.count = 8;
    scene->selection.wrapEnabled = 1;
    menu->page = 1;
    g_StageResourceFlags = 0;
    g_SecondaryActorDifficulty = 2;
    g_TitleMainDifficulty = 2;
}
void Step()
{
    assert(UpdateTitleState1(scene) == 1);
}
void ClearEvents()
{
    notifyCount = executeCount = soundCount = 0;
}
void VerifyPair(int item, short event)
{
    SceneAnimationVmView *root = Find(Slot(0));
    assert(root);
    assert(FindRelatedAnimationVmByScript(root, item + 3)->event == event);
    assert(FindRelatedAnimationVmByScript(root, item + 11)->event == event);
}
void Open()
{
    Flags() = 2;
    scene->selection.position.current = 2;
    Step();
    assert(menu->state == 1 && scene->time.current == 0);
    assert(Slot(99) && Slot(106) && !(Flags() & 2));
    scene->time.current = 180;
    Step();
    assert(menu->state == 1 && Slot(0) && AtId(0x720));
    assert(executeCount == 14);
    VerifyPair(0, 30);
    VerifyPair(3, 31);
    VerifyPair(1, stored[0x1e9d0] & 0x10 ? 30 : 29);
    ClearEvents();
    scene->time.current = 190;
    Step();
    assert(menu->state == 1 && !executeCount);
    scene->time.current = 191;
    Step();
    assert(menu->state == 2 && scene->time.current == 0 && scene->time.previous == -1);
    assert(executeCount == 15 && Find(Slot(0))->event == 19);
    VerifyPair(0, 30);
    VerifyPair(1, stored[0x1e9d0] & 0x10 ? 30 : 29);
    ClearEvents();
}
}

// Real registry lookup, related-script traversal, title slot creation,
// notification and selection helpers are linked. Allocation and the
// VM interpreter/audio boundary are explicitly observed by the fixture.
AnimationVmId __stdcall CreateSceneAnimationVmId(void *file, int script,
    int layer, const CameraVector *position, unsigned int flags)
{
    assert(layer == 23 && !position && !flags);
    SceneAnimationVmView *vm = MakeVm(script);
    Publish(vm, file == stored);
    if (file == scene && script == 0)
    {
        SceneVmNodeView *tail = &vm->drawNode;
        for (int id = 3; id <= 18; ++id)
        {
            SceneAnimationVmView *child = MakeVm(id);
            tail->next = &child->drawNode;
            tail = tail->next;
        }
    }
    else assert(file == scene || (file == stored && script == 0));
    return AnimationVmId(vm->id);
}
int __stdcall ExecuteAnimationVm(AnimationVmView *opaque)
{
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(opaque);
    assert(executeCount < 256);
    executions[executeCount].id = vm->id;
    executions[executeCount++].event = vm->event;
    return 0;
}
void __fastcall QueueMenuSound(int ignored, int value)
{
    assert(!ignored && soundCount < 32);
    sounds[soundCount++] = value;
}

int main()
{
    scene = static_cast<TitleSceneView *>(calloc(1, sizeof(TitleSceneView)));
    vms = static_cast<SceneAnimationVmView *>(calloc(32, sizeof(SceneAnimationVmView)));
    registry = static_cast<SceneVmRegistryView *>(calloc(1, sizeof(SceneVmRegistryView)));
    stored = static_cast<unsigned char *>(calloc(1, 0x1e9d6));
    assert(scene && vms && registry && stored);
    menu = reinterpret_cast<MenuJoystickView *>(scene);
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(registry);
    g_ReplayRecordingWorkspace = reinterpret_cast<ReplayRecordingWorkspacePrefixView *>(stored);

    // A missing or stale vertical ID is replaced; a live second-registry
    // root is kept. In all cases the new horizontal root gets its own ID.
    for (int verticalState = 0; verticalState < 3; ++verticalState)
    {
        Reset();
        menu->state = 1;
        scene->time.current = 180;
        if (verticalState == 1) AtId(0x720) = 0x12345678u;
        if (verticalState == 2)
            AtId(0x720) = CreateSceneAnimationVmId(stored, 0, 23, 0, 0).value;
        const unsigned int previousVertical = AtId(0x720);
        const int priorPublished = published;
        Step();
        assert(published == priorPublished + (verticalState == 2 ? 1 : 2));
        assert((AtId(0x720) == previousVertical) == (verticalState == 2));
        assert(Slot(0) != AtId(0x720));
        SceneAnimationVmView *root = Find(Slot(0));
        SceneAnimationVmView *vertical = Find(AtId(0x720));
        assert(root && root->scriptId == 0 && root->drawNode.next);
        assert(vertical && vertical->scriptId == 0 && !vertical->drawNode.next);
        assert(registry->first->vm == root && registry->second->vm == vertical);
    }

    // The late opening rows inline the registry walk. Move the horizontal
    // root behind an unrelated second-list entry, with a first-list miss.
    Reset();
    menu->state = 1;
    scene->selection.position.current = 2;
    scene->time.current = 180;
    Step();
    SceneAnimationVmView *movedRoot = Find(Slot(0));
    assert(movedRoot);
    registry->first = 0;
    Publish(MakeVm(50), false);
    Publish(movedRoot, true);
    Publish(MakeVm(51), true);
    ClearEvents();
    scene->time.current = 191;
    Step();
    assert(menu->state == 2 && Find(Slot(0)) == movedRoot && movedRoot->event == 19);
    assert(executeCount == 15);
    VerifyPair(0, 30);
    VerifyPair(1, 29);
    VerifyPair(3, 31);

    Reset(); Open();
    assert(scene->selection.excludedCount == 1 && scene->selection.excluded[0] == 1);
    // Moving up across locked Extra skips it and leaves native event 7.
    g_InputState.pressed = 0x10; Step();
    assert(scene->selection.position.previous == 2 && scene->selection.position.current == 0);
    assert(soundCount == 1 && sounds[0] == 10 && Find(Slot(0))->event == 7);
    VerifyPair(1, 29);
    VerifyPair(2, 31);
    ClearEvents();
    g_InputState.pressed = 0;
    g_InputState.repeat = 0x20;
    Step();
    assert(scene->selection.position.previous == 0 && scene->selection.position.current == 2);
    assert(soundCount == 1 && sounds[0] == 10 && Find(Slot(0))->event == 9);
    ClearEvents();
    g_InputState.repeat = 0;
    g_InputState.pressed = 0x102; Step();
    assert(menu->state == 2 && scene->selection.position.current == 7);
    assert(soundCount == 1 && sounds[0] == 9 && executeCount == 15);
    VerifyPair(1, 29);
    ClearEvents();
    Step();
    assert(menu->state == 4 && soundCount == 1 && sounds[0] == 9);
    scene->time.current = 19; Step(); assert(menu->page == 1);
    scene->time.current = 20; Step(); assert(menu->page == 2);

    // Cancel uses the configured upper bound and publishes count - 1
    // for a nonzero count no larger than the Exit row.
    const int cancelCounts[] = {0, 1, 7, 8, -3};
    const int cancelChoices[] = {7, 0, 6, 7, -4};
    for (unsigned int i = 0; i < sizeof(cancelCounts) / sizeof(cancelCounts[0]); ++i)
    {
        Reset(); stored[0x1e9d0] = 0x10; Open();
        scene->selection.position.count = cancelCounts[i];
        g_InputState.pressed = 0x102;
        Step();
        assert(menu->state == 2 && scene->selection.position.count == cancelCounts[i]);
        assert(scene->selection.position.current == cancelChoices[i]);
        assert(soundCount == 1 && sounds[0] == 9);
        assert(Find(Slot(0))->event == cancelChoices[i] + 7);
    }

    // All eight confirmation routes, including the double sound for the
    // music page and nonretirement for configuration/exit.
    const int pages[8] = {5,5,5,11,10,13,3,2};
    for (int option = 0; option < 8; ++option)
    {
        Reset(); stored[0x1e9d0] = 0x10; Open();
        assert(!scene->selection.excludedCount);
        scene->selection.position.current = option;
        const unsigned int side = Slot(106), vertical = AtId(0x720);
        g_InputState.pressed = 1; Step();
        assert(menu->state == 4 && Find(Slot(0))->event == 6);
        assert(soundCount == (option == 5 ? 2 : 1));
        assert(sounds[0] == (option == 7 ? 9 : 7));
        if (option < 6)
        {
            assert(!Slot(106) && Find(side)->event == 1 && Find(vertical)->event == 1);
        }
        else assert(Slot(106) == side && Find(side)->event == 0);
        g_InputState.pressed = 0;
        if (option == 2) g_TitleMainDifficulty = 6;
        scene->time.current = 19; Step(); assert(menu->page == 1);
        scene->time.current = 20; Step(); assert(menu->page == pages[option]);
        assert(scene->selection.depth == (option == 7 ? 0 : 1));
        if (option == 1)
            assert(SavedDifficulty() == 2 && g_SecondaryActorDifficulty == 4 &&
                g_TitleMainDifficulty == 4 && scene->selection.position.current == 0);
        else if (option == 0 || option == 2)
        {
            const int difficulty = option == 2 ? 1 : 2;
            assert(g_SecondaryActorDifficulty == difficulty && g_TitleMainDifficulty == difficulty);
            assert(scene->selection.position.current == difficulty &&
                !!(g_StageResourceFlags & 0x10) == (option == 2));
        }
    }

    // Extra keeps the selection snapshot and handles positive, zero and
    // negative counts separately before leaving the main page.
    const int extraCounts[] = {8, 1, 0, -3, INT_MIN};
    const int extraSelections[] = {0, 0, 0, -4, INT_MAX};
    for (unsigned int i = 0; i < sizeof(extraCounts) / sizeof(extraCounts[0]); ++i)
    {
        Reset();
        menu->state = 4;
        scene->time.current = 20;
        scene->selection.position.current = 1;
        scene->selection.position.count = extraCounts[i];
        g_StageResourceFlags = 0x30;
        Step();
        assert(menu->page == 5 && scene->selection.depth == 1);
        assert(scene->selection.savedCurrent[0] == 1 &&
            scene->selection.savedCount[0] == extraCounts[i]);
        assert(scene->selection.position.current == extraSelections[i]);
        assert(SavedDifficulty() == 2 && g_SecondaryActorDifficulty == 4 &&
            g_TitleMainDifficulty == 4 && g_StageResourceFlags == 0x20);
    }

    // Return to the menu with existing background VMs and saved practice
    // bit: opening is immediate, but must not recreate the background.
    Reset();
    g_StageResourceFlags = 0x10;
    menu->previousPage = 3;
    Slot(99) = CreateSceneAnimationVmId(scene, 99, 23, 0, 0).value;
    Slot(107) = CreateSceneAnimationVmId(scene, 107, 23, 0, 0).value;
    const unsigned int oldBackground = Slot(99);
    Step();
    assert(menu->state == 1 && scene->time.current == 180 && scene->time.fraction == 180.0f);
    assert(Slot(99) == oldBackground && Slot(0) && AtId(0x720));
    assert(scene->selection.position.current == 2 && !(g_StageResourceFlags & 0x10));
    assert(Find(oldBackground)->event == 0);
    menu->state = 3; ClearEvents(); Step(); assert(!notifyCount && !soundCount);
    menu->state = 4; scene->time.current = 20;
    scene->selection.position.current = 0;
    g_TitleMainDifficulty = g_SecondaryActorDifficulty = 4;
    Step();
    assert(g_TitleMainDifficulty == 1 && g_SecondaryActorDifficulty == 1);
    assert(scene->selection.position.current == 1 && menu->page == 5);

    free(stored); free(registry); free(vms); free(scene);
    return 0;
}
