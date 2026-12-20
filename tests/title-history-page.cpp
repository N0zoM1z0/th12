#include "TitleHistoryPage.hpp"
#include "TitleHistoryData.hpp"
#include "TitleCardPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "MenuKeyboardSnapshot.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "SessionDistortion.hpp"
#include "title-animation-factory-stub.hpp"
#include "AsciiSceneLifetime.hpp"
#include "MainRuntime.hpp"
#include "StoredCardCategoryCount.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stdio.h>

RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
MainRuntimeView g_MainRuntime;
InputStateView g_InputState;
float g_AnimationTimeScale = 1.0f;
unsigned int g_InputRuntimeFlags;
int g_KeyboardPollingEnabled;
DirectInputDeviceView *g_KeyboardDevice;

namespace
{
TitleSceneView *scene;
MenuJoystickView *menu;
ScoreRecordingWorkspaceView *workspace;
SceneVmRegistryView *registry;
SceneAnimationVmView *vms;
SceneVmNodeView nodes[64];
DirectInputDeviceVtableView keyboardVtable;
DirectInputDeviceView keyboard;
unsigned char keyboardInput[256];
char labels[64][128];
COLORREF colors[64];
int used, sound, sounds, executes;
void *textFile;

unsigned int &Slot(int index)
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8)[index];
}
unsigned int &Row(int row)
{
    return reinterpret_cast<unsigned int *>(scene->unknown670)[row];
}
SessionDistortionRecord &Card(int shot, int index)
{
    return *reinterpret_cast<SessionDistortionRecord *>(&workspace->records[shot].cards[index]);
}
SceneAnimationVmView *Find(unsigned int id)
{
    return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch, AnimationVmId(id)));
}
const char *Label(int row)
{
    assert(Row(row) >= 100 && Row(row) < 100u + used);
    return labels[Row(row) - 100];
}
COLORREF Color(int row) { return colors[Row(row) - 100]; }

HRESULT __stdcall KeyboardState(DirectInputDeviceView *device, DWORD size, void *output)
{
    assert(device == &keyboard && size == 256);
    for (unsigned int i = 0; i < size; ++i)
        assert(static_cast<unsigned char *>(output)[i] == 0);
    memcpy(output, keyboardInput, size);
    return S_OK;
}
HRESULT __stdcall AcquireKeyboard(DirectInputDeviceView *)
{
    assert(!"unexpected acquire");
    return E_FAIL;
}
void Reset()
{
    memset(scene, 0, sizeof(*scene));
    memset(workspace, 0, sizeof(*workspace));
    memset(vms, 0, 64 * sizeof(*vms));
    memset(nodes, 0, sizeof(nodes));
    memset(labels, 0, sizeof(labels));
    memset(colors, 0, sizeof(colors));
    memset(&g_MainRuntime, 0, sizeof(g_MainRuntime));
    memset(&g_InputState, 0, sizeof(g_InputState));
    memset(keyboardInput, 0, sizeof(keyboardInput));
    memset(g_TitleHistoryKeys, 0, sizeof(g_TitleHistoryKeys));
    memset(g_TitleHistoryPreviousKeys, 0, sizeof(g_TitleHistoryPreviousKeys));
    memset(g_TitleHistoryPressedKeys, 0, sizeof(g_TitleHistoryPressedKeys));
    g_TitleHistoryUnlockProgress = 0;
    g_TitleHistoryUnlockFrames = 0;
    registry->first = registry->second = 0;
    textFile = &g_MainRuntime;
    *reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x588) = textFile;
    scene->menuFile = scene;
    scene->selection.position.count = 8;
    scene->selection.position.current = 4;
    scene->selection.wrapEnabled = 1;
    PushMenuSelection(&scene->selection);
    menu->page = 10; menu->state = 0;
    used = sound = sounds = executes = 0;
    g_KeyboardPollingEnabled = 1; g_InputRuntimeFlags = 0x400;
    g_KeyboardDevice = &keyboard;
}
void Step(int frame = 8, unsigned int pressed = 0, unsigned int repeat = 0)
{
    scene->time.current = frame;
    g_InputState.pressed = pressed;
    g_InputState.repeat = repeat;
    assert(UpdateTitleState10(scene) == 1);
}
void Open()
{
    Step(0);
    assert(menu->state == 1 && used == 13);
    assert(scene->selection.position.count == 6 && scene->selection.position.current == 0);
    assert(scene->selection100.position.count == 5 && scene->selection100.position.current == 1);
    assert(scene->selection1d8.position.current == 0 && scene->selection1d8.position.count == 4);
    Step(6); assert(menu->state == 1);
    Step(7); assert(menu->state == 2);
}
void PressKey(int key)
{
    keyboardInput[key] = 0x80;
    Step();
    keyboardInput[key] = 0;
    Step();
}
}

// Actual menu, category table, card refresh, lookup, slot helpers, events,
// keyboard conversion and stored-flag initializer run. Rendering/allocation,
// audio and interpreter effects are observed at the fixture boundary.
AnimationVmId __stdcall CreateSceneAnimationVmId(void *file, int script, int layer,
    const CameraVector *position, unsigned int flags)
{
    assert(layer == 23 && !position && !flags && used < 64);
    assert(file == (script == 20 ? g_AsciiScene->transitionFile :
        (script >= 25 && script <= 34 ? textFile : scene->menuFile)));
    SceneAnimationVmView *vm = &vms[used];
    vm->id = 100 + used;
    vm->scriptId = static_cast<short>(script);
    vm->drawNode.vm = vm;
    vm->drawNode.previous = &vm->drawNode;
    vm->event = -1;
    SceneVmNodeView *node = &nodes[used++];
    node->vm = vm;
    SceneVmNodeView *&head = used % 2 ? registry->first : registry->second;
    node->next = head; head = node;
    return AnimationVmId(vm->id);
}
void __cdecl SceneAnimationVmView::FormatCenteredText(COLORREF foreground,
    COLORREF shadow, int font, unsigned int spacing, const char *format, ...)
{
    assert(!shadow && !font && !spacing && id >= 100 && id < 100u + used);
    va_list args; va_start(args, format);
    vsprintf(labels[id - 100], format, args);
    va_end(args);
    colors[id - 100] = foreground;
}
int __stdcall ExecuteAnimationVm(AnimationVmView *vm) { assert(vm); ++executes; return 0; }
void __fastcall QueueMenuSound(int ignored, int value) { assert(!ignored); sound = value; ++sounds; }
extern "C" BOOL WINAPI GetKeyboardState(PBYTE output)
{
    for (int i = 0; i < 256; ++i) assert(!output[i]);
    memcpy(output, keyboardInput, 256);
    return TRUE;
}

int main()
{
    scene = static_cast<TitleSceneView *>(calloc(1, sizeof(TitleSceneView)));
    menu = reinterpret_cast<MenuJoystickView *>(scene);
    workspace = static_cast<ScoreRecordingWorkspaceView *>(calloc(1, sizeof(ScoreRecordingWorkspaceView)));
    registry = static_cast<SceneVmRegistryView *>(calloc(1, sizeof(SceneVmRegistryView)));
    vms = static_cast<SceneAnimationVmView *>(calloc(64, sizeof(SceneAnimationVmView)));
    g_AsciiScene = static_cast<AsciiSceneView *>(calloc(1, sizeof(AsciiSceneView)));
    assert(scene && workspace && registry && vms && g_AsciiScene);
    g_AsciiScene->transitionFile = workspace;
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(registry);
    g_ReplayRecordingWorkspace = workspace;
    keyboard.vtable = &keyboardVtable;
    keyboardVtable.GetDeviceState = KeyboardState;
    keyboardVtable.Acquire = AcquireKeyboard;

    const int counts[5] = {23, 25, 26, 26, 13};
    for (int category = 0; category < 5; ++category)
        assert(CountStoredCardCategory(category) == counts[category]);
    assert(strlen(g_TitleCardKnownFormat) == 17 && strlen(g_TitleCardUnknownFormat) == 57);

    Reset();
    Card(6, 3).attempts = 3; strcpy(Card(6, 3).name, "First card");
    Card(0, 3).clears = 2; Card(0, 3).attempts = 3;
    Card(1, 3).clears = 0; Card(1, 3).attempts = 1;
    Open();
    Step(8, 1);
    assert(scene->selection1d8.position.current == 1 && scene->unknown2b0 == 10);
    assert(used == 23 && sound == 7 && Color(0) == 0xffff80);
    assert(!strncmp(Label(0), "No.  4 First card", 17));
    assert(strlen(Label(0)) == 59 && strstr(Label(0), "   2/   3"));
    assert(Color(1) == 0x808080 && !strncmp(Label(1), "No.  8 ", 7));
    Step(8, 0x80);
    assert(scene->selection.position.current == 1 && Color(0) == 0xefefef);
    assert(strstr(Label(0), "   0/   1") && sound == 10 && executes == 1);
    Step(8, 1); Step(8, 1);
    assert(scene->selection1d8.position.current == 3 && scene->unknown2b0 == 5);
    for (int row = 5; row < 10; ++row)
        assert(!strcmp(Label(row), " ") && Color(row) == 0xffffffff);
    Step(8, 1);
    assert(scene->selection1d8.position.current == 0 && Find(Row(0))->event == 1);
    Step(8, 0x10); Step(8, 0x10);
    assert(scene->selection100.position.current == 4 && scene->selection1d8.position.count == 3);
    Step(8, 1); Step(8, 1);
    assert(scene->selection1d8.position.current == 2 && scene->unknown2b0 == 3);
    for (int row = 3; row < 10; ++row) assert(!strcmp(Label(row), " "));
    Step(8, 0x20);
    assert(scene->selection100.position.current == 0 && scene->selection1d8.position.current == 1 &&
        scene->selection1d8.position.count == 4 && scene->unknown2b0 == 10);

    unsigned int exitId = scene->exitVmId, lastRow = Row(9);
    Step(8, 0x102);
    assert(menu->state == 3 && sound == 9 && !Slot(206) && Find(lastRow)->event == 1);
    Step(5); assert(scene->exitVmId == exitId);
    Step(6);
    assert(menu->page == 1 && !scene->exitVmId && Find(exitId)->event == 1 &&
        scene->selection.position.current == 4 && !scene->selection.depth);

    Reset(); Open();
    scene->selection100.position.current = 4;
    scene->selection.position.current = 2;
    // Win32 polling is converted to scan-code positions before edge detection.
    g_InputRuntimeFlags = 0;
    keyboardInput['P'] = 0x80; Step();
    assert(g_TitleHistoryUnlockProgress == 1);
    Step(); assert(g_TitleHistoryUnlockProgress == 1);
    keyboardInput['P'] = 0; Step();
    keyboardInput['A'] = 0x80; Step();
    assert(g_TitleHistoryUnlockProgress == 0);
    keyboardInput['A'] = 0; Step();

    g_InputRuntimeFlags = 0x400;
    PressKey(g_TitleHistoryUnlockKeys[0]);
    assert(g_TitleHistoryUnlockProgress == 1);
    g_TitleHistoryUnlockFrames = 300; Step();
    assert(!g_TitleHistoryUnlockProgress && !g_TitleHistoryUnlockFrames);
    for (int i = 0; i < 12; ++i) PressKey(g_TitleHistoryUnlockKeys[i]);
    assert(g_TitleHistoryUnlockProgress == 0 && sound == 18);
    for (int i = 0; i < 16; ++i)
        assert(reinterpret_cast<unsigned char *>(workspace)[0x1e9ca + i] == 0x11);
    assert(workspace->records[0].stages[0][0].available == 1 &&
        workspace->records[5].stages[3][5].available == 1);

    free(g_AsciiScene); free(vms); free(registry); free(workspace); free(scene);
    return 0;
}
