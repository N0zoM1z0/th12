#include "TitleStageSelection.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "MenuKeyboardSnapshot.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneTransitionCreation.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SessionHostState.hpp"
#include "SessionMusicFade.hpp"
#include "SoundEffectEnqueue.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

// The session-settings declaration is a prefix, so provide a complete
// test-only backing block for the additional observed field at ACh.
struct PracticeSettingsStorage
{
    unsigned int words[0xb0 / 4];
};
extern "C" { PracticeSettingsStorage FixturePracticeSettings; }
#pragma comment(linker,"/alternatename:?g_SessionSettings@@3USessionSettingsPrefixView@@A=_FixturePracticeSettings")

MainRuntimeView g_MainRuntime;
InputStateView g_InputState;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
int g_TitlePracticeStageIndex;
unsigned char g_TitlePracticeKeyboardKeys[256];
int g_SecondaryActorDifficulty, g_SessionHostPrimarySelection, g_SessionHostSecondarySelection;
const char *g_SessionHostAssetTables[8][16];
const char **g_SessionHostAssetTable;
unsigned int g_StageVariant, g_NextStageVariant, g_InputRuntimeFlags;
int g_KeyboardPollingEnabled;
DirectInputDeviceView *g_KeyboardDevice;
float g_AnimationTimeScale = 1.0f;

namespace
{
TitleSceneView *scene;
MenuJoystickView *menu;
ScoreRecordingWorkspaceView *workspace;
unsigned char keys[256];
DirectInputDeviceVtableView keyboardVtable;
DirectInputDeviceView keyboard;
int sound, soundCount, created, retired, overlay, transition, fade;
char events[16];
int eventCount;

void Event(char event)
{
    assert(eventCount < 15);
    events[eventCount++] = event;
    events[eventCount] = 0;
}
unsigned int *Ids()
{
    return reinterpret_cast<unsigned int *>(scene->unknown2c8);
}
unsigned int &Number()
{
    return FixturePracticeSettings.words[0xac / 4];
}
int &Mode()
{
    return reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode;
}
StoredStageCellView &Cell(int stage)
{
    return workspace->records[2 * g_SessionHostPrimarySelection +
        g_SessionHostSecondarySelection].stages[g_SecondaryActorDifficulty][stage];
}
void Step()
{
    assert(UpdateTitleState8(scene) == 1);
}
void Reset()
{
    memset(scene, 0, sizeof(*scene));
    memset(workspace, 0, sizeof(*workspace));
    memset(&g_InputState, 0, sizeof(g_InputState));
    memset(&g_MainRuntime, 0, sizeof(g_MainRuntime));
    memset(&FixturePracticeSettings, 0, sizeof(FixturePracticeSettings));
    memset(keys, 0, sizeof(keys));
    memset(g_TitlePracticeKeyboardKeys, 0xa5, sizeof(g_TitlePracticeKeyboardKeys));
    scene->menuFile = scene;
    scene->selection.wrapEnabled = 1;
    scene->selection.position.count = 6;
    menu->page = 8;
    menu->state = 2;
    g_TitlePracticeStageIndex = 0;
    g_SessionHostPrimarySelection = 1;
    g_SessionHostSecondarySelection = 1;
    g_SecondaryActorDifficulty = 2;
    g_StageVariant = g_NextStageVariant = 0;
    g_SessionHostAssetTable = 0;
    g_KeyboardPollingEnabled = 1;
    g_InputRuntimeFlags = 0x400;
    g_KeyboardDevice = &keyboard;
    sound = soundCount = created = retired = overlay = transition = fade = 0;
    eventCount = 0; events[0] = 0;
}
HRESULT __stdcall KeyboardState(DirectInputDeviceView *device, DWORD size, void *output)
{
    assert(device == &keyboard && size == sizeof(keys));
    const unsigned char *buffer = static_cast<unsigned char *>(output);
    for (unsigned int i = 0; i < size; ++i) assert(buffer[i] == 0);
    memcpy(output, keys, size);
    return S_OK;
}
HRESULT __stdcall AcquireKeyboard(DirectInputDeviceView *)
{
    assert(!"unexpected acquire");
    return E_FAIL;
}
}

// Rendering, transitions and audio are observation boundaries. The actual
// page, menu selection/state, keyboard provider and slot-retirement source
// are linked into this ordinary runnable test, not diagnostic anchors.
AnimationVmId __stdcall CreateSceneAnimationVmId(void *file, int script, int layer,
    const CameraVector *position, unsigned int flags)
{
    assert(file == scene->menuFile && layer == 23 && !position && !flags);
    assert(script == (created ? 120 : 118));
    ++created;
    return AnimationVmId(1000 + script);
}
void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id, short event)
{
    assert(event == 1 && id.value == (retired ? 1120u : 1118u));
    ++retired;
}
void __stdcall SignalAndExecuteAnimationEvent(AnimationVmId, short)
{
    assert(!"unexpected event execution");
}
void __fastcall QueueMenuSound(int ignored, int value)
{
    assert(!ignored); sound = value; ++soundCount;
}
void __stdcall ShowSessionTransitionOverlay(float x, float y)
{
    assert(x == 480.0f && y == 392.0f);
    ++overlay; Event('O');
}
void *__stdcall CreateStageTransition(int kind, int duration, int v0, int v1, int v2, int priority)
{
    assert(kind == 5 && duration == 32 && !v0 && !v1 && !v2 && priority == 59);
    ++transition; Event('T'); return 0;
}
int __stdcall QueueSessionMusicFade(float seconds)
{
    assert(seconds == 6.0f); ++fade; Event('F'); return 0;
}
extern "C" BOOL WINAPI GetKeyboardState(PBYTE output)
{
    for (int i = 0; i < 256; ++i) assert(output[i] == 0);
    memcpy(output, keys, sizeof(keys)); return TRUE;
}

int main()
{
    scene = static_cast<TitleSceneView *>(calloc(1, sizeof(TitleSceneView)));
    workspace = static_cast<ScoreRecordingWorkspaceView *>(calloc(1, sizeof(ScoreRecordingWorkspaceView)));
    assert(scene && workspace);
    menu = reinterpret_cast<MenuJoystickView *>(scene);
    g_ReplayRecordingWorkspace = workspace;
    keyboard.vtable = &keyboardVtable;
    keyboardVtable.GetDeviceState = KeyboardState;
    keyboardVtable.Acquire = AcquireKeyboard;
    assert(reinterpret_cast<void *>(&g_SessionSettings) == &FixturePracticeSettings);

    Reset();
    menu->state = 0; g_TitlePracticeStageIndex = 99;
    Step();
    assert(menu->state == 1 && scene->selection.position.current == 5);
    assert(created == 2 && Ids()[118] == 1118 && Ids()[120] == 1120);
    assert(scene->time.current == 0 && scene->time.scale == &g_AnimationTimeScale);
    scene->time.current = 10; Step(); assert(menu->state == 1);
    scene->time.current = 11; Step(); assert(menu->state == 2);
    g_InputState.repeat = 0x20; Step();
    assert(scene->selection.position.previous == 5 && scene->selection.position.current == 0);
    assert(sound == 10 && soundCount == 1);

    // A locked stage still captures the number selection. First active
    // digit wins, and the availability cell uses the correct shot/rank.
    g_InputState.repeat = 0; g_InputState.pressed = 1;
    keys[3] = keys[7] = 0x80;
    Number() = 99; Step();
    assert(menu->state == 2 && sound == 17 && Number() == 2);
    assert(g_TitlePracticeStageIndex == 0);
    // Native nonzero backend selection uses scan-code positions even for
    // Win32's return value of 2; a VK-only digit is therefore not chosen.
    g_InputRuntimeFlags = 0; memset(keys, 0, sizeof(keys)); keys[0x31] = 0x80;
    Step(); assert(Number() == 0);
    g_KeyboardPollingEnabled = 0; Number() = 99; Step(); assert(Number() == 0);
    g_KeyboardPollingEnabled = 1; g_InputRuntimeFlags = 0x400;
    memset(keys, 0, sizeof(keys)); keys[10] = 0x80;
    scene->selection.position.current = 3;
    Cell(3).available = 1; Step();
    assert(menu->state == 3 && sound == 7 && Number() == 9);
    assert(g_TitlePracticeStageIndex == 3);
    g_InputState.pressed = 0;
    scene->time.current = 10; Step();
    assert(overlay == 1 && transition == 1 && strcmp(events, "OT") == 0);
    scene->time.current = 39; Step(); assert(!Mode() && !fade);
    scene->time.current = 40; Step();
    assert(menu->page == 2 && Mode() == 7 && fade == 1);
    assert(g_StageVariant == 4 && g_NextStageVariant == 4);
    assert(g_SessionHostAssetTable == g_SessionHostAssetTables[4]);
    assert(scene->selection.depth == 1 && strcmp(events, "OTF") == 0);

    Reset();
    scene->selection.position.current = 1; PushMenuSelection(&scene->selection);
    scene->selection.position.current = 4;
    Ids()[118] = 1118; Ids()[120] = 1120;
    g_InputState.pressed = 0x102; Step();
    assert(menu->state == 4 && sound == 9 && g_TitlePracticeStageIndex == 4);
    g_InputState.pressed = 0; scene->time.current = 5; Step(); assert(!retired);
    scene->time.current = 6; Step();
    assert(retired == 2 && !Ids()[118] && !Ids()[120]);
    assert(menu->page == 7 && scene->selection.position.current == 1 && !scene->selection.depth);

    free(workspace); free(scene); return 0;
}
