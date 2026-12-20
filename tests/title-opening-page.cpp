#include "TitleOpeningPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "title-animation-factory-stub.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;
InputStateView g_InputState;
float g_AnimationTimeScale = 1.0f;

namespace
{
TitleSceneView *scene;
MenuJoystickView *menu;
SceneVmRegistryView *registry;
SceneAnimationVmView *vms;
SceneVmNodeView nodes[4];
int used, sounds, lastSound;
unsigned int &Slot(int index)
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[index];
}
void *&VerticalFile()
{
    return *reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(scene) + 0x18);
}
unsigned int &VerticalId()
{
    return *reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(scene) + 0x720);
}
SceneAnimationVmView *Find(unsigned int id)
{
    return reinterpret_cast<SceneAnimationVmView *>(
        FindAnimationVmById(g_RenderBatch, AnimationVmId(id)));
}
void Reset()
{
    memset(scene, 0, sizeof(*scene));
    memset(vms, 0, 4 * sizeof(*vms));
    memset(nodes, 0, sizeof(nodes));
    memset(&g_InputState, 0, sizeof(g_InputState));
    registry->first = registry->second = 0;
    used = sounds = lastSound = 0;
    scene->menuFile = scene;
    VerticalFile() = registry;
    menu->page = 0;
    menu->state = 0;
    scene->selection.position.count = 8;
    scene->selection.position.current = 5;
}
void Step(int frame, unsigned int pressed = 0)
{
    scene->time.current = frame;
    g_InputState.pressed = pressed;
    assert(UpdateTitleOpeningPage(scene) == 1);
}
}

// The real slot helper, lookup, menu state setters and event service run.
// Allocation, audio and interpreter effects are fixture boundaries.
AnimationVmId __stdcall CreateSceneAnimationVmId(void *file, int script,
    int layer, const CameraVector *position, unsigned int flags)
{
    assert(layer == 23 && !position && !flags && used < 4);
    assert((script == 99 || script == 106) ? file == scene->menuFile :
        script == 0 && file == VerticalFile());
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
int __stdcall ExecuteAnimationVm(AnimationVmView *)
{
    assert(!"unexpected interpreter execution");
    return 0;
}
void __fastcall QueueMenuSound(int ignored, int sound)
{
    assert(!ignored);
    ++sounds;
    lastSound = sound;
}

int main()
{
    scene = static_cast<TitleSceneView *>(calloc(1, sizeof(TitleSceneView)));
    menu = reinterpret_cast<MenuJoystickView *>(scene);
    registry = static_cast<SceneVmRegistryView *>(calloc(1, sizeof(SceneVmRegistryView)));
    vms = static_cast<SceneAnimationVmView *>(calloc(4, sizeof(SceneAnimationVmView)));
    assert(scene && registry && vms);
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(registry);
    Reset();

    Step(0);
    assert(menu->state == 1 && used == 3);
    assert(Find(Slot(99))->scriptId == 99 && Find(Slot(106))->scriptId == 106);
    assert(Find(VerticalId())->scriptId == 0 && scene->selection.position.current == 0);
    assert(scene->time.current == 0 && scene->time.previous == -1);
    Step(10); assert(menu->state == 1);
    Step(11); assert(menu->state == 2);
    Step(12, 0x20); assert(menu->state == 2 && !sounds);
    Step(12, 1);
    assert(menu->state == 4 && sounds == 1 && lastSound == 14);
    assert(Find(Slot(106))->event == 6 && Find(VerticalId())->event == 1);
    Step(29); assert(menu->page == 0 && menu->state == 4);
    Step(30); assert(menu->page == 1 && menu->state == 0);

    // A present root suppresses all three creation calls.
    unsigned int root = Slot(99), vertical = VerticalId();
    scene->selection.position.count = -2;
    scene->selection.position.current = 5;
    Step(0);
    assert(used == 3 && Slot(99) == root && VerticalId() == vertical);
    assert(scene->selection.position.current == -3 && menu->state == 1);
    menu->state = 3;
    Step(99, 0x80103);
    assert(menu->state == 3 && sounds == 1);
    menu->state = 5;
    Step(99, 0x80103);
    assert(menu->state == 5 && sounds == 1);

    free(vms); free(registry); free(scene);
    return 0;
}
