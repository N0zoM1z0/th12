#include "TitleOptionsPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationSpriteBinding.hpp"
#include "SoundEffectEnqueue.hpp"
#include "SoundQueue.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;
MainRuntimeView g_MainRuntime;
InputStateView g_InputState;
float g_AnimationTimeScale = 1.0f;
int g_MusicVolume, g_SoundEffectVolume;

// The maintained queue declaration is only a prefix. Supply the native
// attenuation cell beyond that prefix in this test's backing allocation.
struct OptionsSoundStorage
{
    SoundManagerQueueView queue;
    unsigned char unknown[0x529c - sizeof(SoundManagerQueueView)];
    int attenuation;
};
typedef char FixtureSoundLayout[offsetof(OptionsSoundStorage, attenuation) == 0x529c ? 1 : -1];
extern "C" { OptionsSoundStorage FixtureOptionsSound; }
#pragma comment(linker,"/alternatename:?g_SoundManagerQueue@@3USoundManagerQueueView@@A=_FixtureOptionsSound")

namespace
{
TitleSceneView *scene;
MenuJoystickView *menu;
SceneVmRegistryView *registry;
SceneAnimationVmView *vms;
SceneVmNodeView nodes[27];
AnimationDocumentView file;
AnimationChunkHeaderView header;
AnimationSpriteView sprites[96];
struct Event { int script; short value; };
Event notifications[256], executions[256];
int notifyCount, executeCount, sounds[32], soundCount, creates, volumeCommands;
signed char &Setting(int offset)
{
    return reinterpret_cast<signed char *>(&g_MainRuntime)[offset];
}
unsigned int &RootId()
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[1];
}
SceneAnimationVmView &Vm(int script)
{
    assert(script >= 0x13 && script <= 0x2c);
    return vms[1 + script - 0x13];
}
void __fastcall OnEvent(AnimationEventVmView *raw, int value)
{
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(raw);
    assert(notifyCount < 256);
    notifications[notifyCount].script = vm->scriptId;
    notifications[notifyCount++].value = static_cast<short>(value);
    vm->event = -7;
}
void ClearEvents()
{
    notifyCount = executeCount = soundCount = 0;
}
void Reset()
{
    memset(scene, 0, sizeof(*scene));
    memset(&g_MainRuntime, 0, sizeof(g_MainRuntime));
    memset(&g_InputState, 0, sizeof(g_InputState));
    memset(&FixtureOptionsSound, 0, sizeof(FixtureOptionsSound));
    memset(vms, 0, 27 * sizeof(*vms));
    memset(nodes, 0, sizeof(nodes));
    registry->first = registry->second = 0;
    for (int i = 0; i < 27; ++i)
    {
        SceneAnimationVmView &vm = vms[i];
        vm.id = 100 + i;
        vm.scriptId = static_cast<short>(i ? 0x12 + i : 1);
        vm.file = &file;
        vm.callback = OnEvent;
        vm.event = -1;
        vm.flags.value = 0x400;
        vm.drawNode.vm = &vm;
        vm.drawNode.next = i < 26 ? &vms[i + 1].drawNode : 0;
        // Mark this explicit related chain so root notifications do not
        // automatically broadcast to the individual options children.
        vm.drawNode.previous = &vm.drawNode;
        nodes[i].vm = &vm;
        SceneVmNodeView *&head = i % 2 ? registry->first : registry->second;
        nodes[i].next = head;
        head = &nodes[i];
    }
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(registry);
    RootId() = vms[0].id;
    scene->menuFile = &file;
    scene->selection.position.count = 5;
    scene->selection.wrapEnabled = 1;
    scene->time.scale = &g_AnimationTimeScale;
    scene->time.flags = 1;
    menu->page = 3; menu->state = 2;
    Setting(0x1e8) = 50; Setting(0x1e9) = 80; Setting(0x1ea) = 7;
    g_MusicVolume = g_SoundEffectVolume = -1;
    creates = volumeCommands = 0;
    ClearEvents();
}
void ExpectDigit(int script, int index)
{
    SceneAnimationVmView &vm = Vm(script);
    assert(vm.spriteId == index && vm.sprite == &sprites[index]);
    assert(vm.file == &file && vm.width == 32.0f && vm.height == 16.0f);
}
void ExpectVolume(int start, int value)
{
    int first = start, second = start + 4;
    for (int copy = 0; copy < 2; ++copy)
    {
        int base = copy ? 0x37 : 0x2c;
        int script = copy ? second : first;
        ExpectDigit(script, base + value / 100);
        ExpectDigit(script + 1, base + (value / 10) % 10);
        ExpectDigit(script + 2, base + value % 10);
        assert(Vm(script).flags.value == (value >= 100 ? 0x402u : 0x400u));
        assert(Vm(script + 1).flags.value == (value >= 10 ? 0x402u : 0x400u));
        assert(Vm(script + 2).flags.value == 0x400u);
    }
}
void ExpectHighlightEvent(int &index, int script, short event)
{
    assert(index < notifyCount && index < executeCount);
    assert(notifications[index].script == script && notifications[index].value == event);
    assert(executions[index].script == script && executions[index].value == event);
    ++index;
}
void CheckHighlight(int selected)
{
    scene->selection.position.current = selected;
    ClearEvents();
    HighlightTitleOptions(scene);
    int index = 0;
    for (int row = 0; row < 5; ++row)
        if (row != selected)
        {
            short event = row < selected ? 30 : 31;
            ExpectHighlightEvent(index, row + 0x13, event);
            ExpectHighlightEvent(index, row + 0x18, event);
        }
    if (selected > 0)
        for (int script = 0x1d; script <= 0x24; ++script)
            ExpectHighlightEvent(index, script, 30);
    if (selected != 1)
        for (int script = 0x25; script <= 0x2c; ++script)
            ExpectHighlightEvent(index, script, selected > 1 ? 30 : 31);
    assert(index == notifyCount && index == executeCount);
}
void Step(unsigned int pressed = 0, unsigned int repeat = 0)
{
    g_InputState.pressed = pressed; g_InputState.repeat = repeat;
    assert(UpdateTitleState3(scene) == 1);
}
}

// Device command, menu audio, allocation and script execution are the
// observation boundaries. Lookup, sprite binding, VM events, menu stack,
// timer predicate and both display owners are actual maintained sources.
AnimationVmId __stdcall CreateSceneAnimationVmId(void *owner, int script,
    int layer, const CameraVector *position, unsigned int flags)
{
    assert(owner == &file && script == 1 && layer == 23 && !position && !flags);
    ++creates;
    return AnimationVmId(vms[0].id);
}
void __stdcall EnqueueSoundCommand(SoundManagerQueueView *self, int opcode, int value, const char *text)
{
    assert(self == &FixtureOptionsSound.queue && opcode == 8 && !value && !strcmp(text, "SetVol"));
    assert(g_MusicVolume == Setting(0x1e8));
    ++volumeCommands;
}
void __fastcall QueueMenuSound(int ignored, int sound)
{
    assert(!ignored && soundCount < 32); sounds[soundCount++] = sound;
}
int __stdcall ExecuteAnimationVm(AnimationVmView *raw)
{
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(raw);
    assert(executeCount < 256);
    executions[executeCount].script = vm->scriptId;
    executions[executeCount++].value = vm->event;
    return 0;
}

int main()
{
    scene = static_cast<TitleSceneView *>(calloc(1, sizeof(TitleSceneView)));
    registry = static_cast<SceneVmRegistryView *>(calloc(1, sizeof(SceneVmRegistryView)));
    vms = static_cast<SceneAnimationVmView *>(calloc(27, sizeof(SceneAnimationVmView)));
    assert(scene && registry && vms);
    menu = reinterpret_cast<MenuJoystickView *>(scene);
    file.data = &header; file.sprites = sprites; file.spriteCount = 96;
    for (int i = 0; i < 96; ++i)
    {
        sprites[i].width = 32.0f; sprites[i].height = 16.0f;
        sprites[i].textureWidth = sprites[i].textureHeight = 256.0f;
        sprites[i].scaleX = sprites[i].scaleY = 1.0f;
    }
    assert(reinterpret_cast<void *>(&g_SoundManagerQueue) == &FixtureOptionsSound);

    Reset(); ApplyTitleOptions(scene);
    assert(volumeCommands == 1 && g_MusicVolume == 50 && g_SoundEffectVolume == 80);
    assert(FixtureOptionsSound.attenuation == -313);
    ExpectVolume(0x1d, 50); ExpectVolume(0x25, 80);
    Setting(0x1e8) = 5; Setting(0x1e9) = 100; ApplyTitleOptions(scene);
    ExpectVolume(0x1d, 5); ExpectVolume(0x25, 100);
    Setting(0x1e8) = 100; Setting(0x1e9) = 0; ApplyTitleOptions(scene);
    ExpectVolume(0x1d, 100); ExpectVolume(0x25, 0);
    assert(FixtureOptionsSound.attenuation == -10000);
    Setting(0x1e9) = 5; ApplyTitleOptions(scene);
    assert(FixtureOptionsSound.attenuation == 0);

    const signed char thresholds[] = {9, 10, 99, 100};
    for (int i = 0; i < 4; ++i)
    {
        Setting(0x1e8) = thresholds[i];
        Setting(0x1e9) = thresholds[3 - i];
        ApplyTitleOptions(scene);
        ExpectVolume(0x1d, thresholds[i]);
        ExpectVolume(0x25, thresholds[3 - i]);
    }
    for (int row = 0; row < 5; ++row) CheckHighlight(row);

    Reset(); menu->state = 0; scene->selection.position.current = 4; RootId() = 0;
    Step(); assert(creates == 1 && volumeCommands == 1 && menu->state == 1);
    assert(RootId() == vms[0].id && scene->selection.position.current == 0);
    scene->time.current = 6; Step(); assert(menu->state == 1);
    scene->time.current = 7; Step(); assert(menu->state == 2);
    assert(notifications[0].script == 1 && notifications[0].value == 3);
    assert(notifications[1].script == 1 && notifications[1].value == 17);
    ClearEvents(); Setting(0x1e8) = 3;
    Step(0x40); assert(Setting(0x1e8) == 0);
    Setting(0x1e8) = 98; Step(0, 0x80); assert(Setting(0x1e8) == 100);
    scene->time.current = 1; scene->time.previous = 0;
    Step(0x20); assert(scene->selection.position.current == 1 && sounds[soundCount - 1] == 10);
    scene->time.current = 60; scene->time.previous = 59;
    Step(); assert(sounds[soundCount - 1] == 2);
    int before = soundCount; scene->time.previous = 60; Step(); assert(soundCount == before);
    Setting(0x1e9) = 2; Step(0x40); assert(Setting(0x1e9) == 0);
    scene->selection.position.current = 3; Step(1);
    assert(Setting(0x1e8) == 100 && Setting(0x1e9) == 80 && Setting(0x1ea) == 0);
    assert(menu->state == 2 && sounds[soundCount - 1] == 7);
    Step(0x102); assert(scene->selection.position.current == 4 && menu->state == 2);
    Step(0x102); assert(menu->state == 4 && sounds[soundCount - 1] == 9);
    scene->time.current = 9; Step(); assert(menu->page == 3);
    scene->time.current = 10; Step(); assert(menu->page == 1);

    Reset(); scene->selection.position.current = 2; Step(1);
    assert(menu->state == 4 && sounds[soundCount - 1] == 7);
    scene->time.current = 10; Step();
    assert(menu->page == 4 && scene->selection.depth == 1 && scene->selection.savedCurrent[0] == 2);

    free(vms); free(registry); free(scene); return 0;
}
