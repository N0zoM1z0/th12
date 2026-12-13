#include "SoundTestMenu.hpp"
#include "AsciiTextQueue.hpp"
#include "InputBackend.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SoundEffectEnqueue.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
InputStateView g_InputState;
AsciiSceneView *g_AsciiScene;
SoundManagerQueueView g_SoundManagerQueue;
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];
extern const char g_ScriptViewerQuit[] = "Quit";
extern const char g_ScriptViewerCursor[] = ">";

namespace
{
SoundTestMenuView *menu;
AsciiTextQueueFields *queue;
SessionMainRuntimePrefixView *runtime;

void ClearInput()
{
    memset(&g_InputState, 0, sizeof(g_InputState));
}
void Reset()
{
    // Physical owner fixture: no worker thread or automatic object lifetime.
    memset(menu, 0, sizeof(*menu));
    memset(g_AsciiScene, 0, sizeof(*g_AsciiScene));
    memset(&g_SoundManagerQueue, 0, sizeof(g_SoundManagerQueue));
    for (int i = 0; i < 12; ++i) g_SoundManagerQueue.effects.ids[i] = -1;
    g_AsciiScene->selectedIndex = 0xff123456u;
    runtime->mode = 9;
    g_MainRuntime.flags = 0;
    ClearInput();
}
void Draw()
{
    assert(SoundTestDrawCallback(menu) == 1);
}
void Update()
{
    assert(SoundTestUpdateCallback(menu) == 1);
}
void Text(int index, const char *text, float x, float y)
{
    const AsciiQueuedText &entry = queue->requests[index];
    assert(!strcmp(entry.text, text));
    assert(entry.position.x == x && entry.position.y == y && entry.position.z == 0);
    assert(entry.font == 1);
}
void Drawing()
{
    Reset();
    Draw();
    assert(queue->count == 1 && g_AsciiScene->selectedIndex == 0xff123456u);
    Text(0, "Sound Test\n", 0, 0);
    for (int choice = 0; choice < 2; ++choice)
    {
        queue->count = 0;
        menu->state = 1;
        menu->choices.position.current = choice;
        menu->sounds.position.current = 59;
        g_AsciiScene->selectedIndex = 0xffabcdefu;
        Draw();
        assert(queue->count == 4 && g_AsciiScene->selectedIndex == -1);
        Text(0, "Sound Test\n", 0, 0);
        Text(1, "S.E. 59", 42, 16);
        Text(2, "Quit", 42, 26);
        Text(3, ">", 32, 16.0f + choice * 10.0f);
    }
}
void InputAndSound()
{
    Reset();
    menu->choices.position.count = menu->sounds.position.count = 999;
    Update();
    assert(menu->state == 1 && menu->choices.position.count == 2 &&
           menu->sounds.position.count == 60 && menu->choices.wrapEnabled && menu->sounds.wrapEnabled);
    assert(!menu->choices.position.current && !menu->sounds.position.current);
    assert(menu->unusedSelection.position.count == 0);
    g_InputState.repeat = 0x40;
    Update();
    assert(menu->sounds.position.current == 59 && !menu->sounds.position.previous);
    ClearInput();
    g_InputState.pressed = 0x80001;
    Update();
    assert(g_SoundManagerQueue.effects.ids[0] == 59 && g_SoundManagerQueue.effects.counts[0] == 1);
    assert(menu->sounds.position.previous == 59);
    ClearInput();
    g_InputState.pressed = 0x102;
    Update();
    assert(g_SoundManagerQueue.effects.counts[0] == -1);
    ClearInput();
    g_InputState.pressed = 0x80;
    Update();
    assert(!menu->sounds.position.current && menu->sounds.position.previous == 59);
    ClearInput();
    g_InputState.repeat = 0x20;
    Update();
    assert(menu->choices.position.current == 1 && menu->choices.position.previous == 0);
    ClearInput();
    g_InputState.repeat = 0x80001;
    Update();
    assert(runtime->mode == 9); // confirmation requires a pressed bit.
    ClearInput();
    g_InputState.pressed = 1;
    Update();
    assert(runtime->mode == 3);
    runtime->mode = 9;
    g_MainRuntime.flags = 0x2000;
    Update();
    assert(runtime->mode == 2);
    ClearInput();
    g_InputState.pressed = 0x10;
    Update();
    assert(menu->choices.position.current == 0);
    ClearInput();
    menu->state = 7;
    g_InputState.pressed = 0xffffffff;
    int previous = menu->sounds.position.current;
    Update();
    assert(menu->state == 7 && menu->sounds.position.current == previous);
}
}
int main()
{
    menu = static_cast<SoundTestMenuView *>(calloc(1, sizeof(*menu)));
    g_AsciiScene = static_cast<AsciiSceneView *>(calloc(1, sizeof(*g_AsciiScene)));
    assert(menu && g_AsciiScene);
    queue = reinterpret_cast<AsciiTextQueueFields *>(g_AsciiScene);
    runtime = reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime);
    Drawing();
    InputAndSound();
    free(g_AsciiScene); free(menu);
    return 0;
}
