#include "TitleMusicPage.hpp"
#include "TitleSceneLifetime.hpp"
#include "MenuJoystick.hpp"
#include "AsciiSceneLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmPositionTweenSetup.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "MainRuntime.hpp"
#include "SoundQueue.hpp"
#include "SoundEffectEnqueue.hpp"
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
SoundManagerQueueView g_SoundManagerQueue;
extern const char g_TitleMusicWaveFilename[] = "bgm/th12_01.wav";
extern const char g_TitleMusicLockedTrackFormat[] = "No.%2d ??????";
const char *g_TitleMusicLockedComments[8] = {
    "locked0", "locked1", "locked2", "locked3",
    "locked4", "locked5", "locked6", "locked7"
};

namespace
{
TitleSceneView *scene;
MenuJoystickView *menu;
SceneVmRegistryView *registry;
SceneAnimationVmView *vms;
SceneVmNodeView nodes[32];
unsigned char *stored;
int used, soundCount, lastSound, commands, opcode, plays, requests, loads;
int lastTrack, lastIndex;
char lastRequest[64];
char labels[32][128];
COLORREF colors[32];
void *textFile;
bool failLoad;

template<class T> T &Field(int offset)
{
    return *reinterpret_cast<T *>(reinterpret_cast<unsigned char *>(scene) + offset);
}
unsigned int &Track(int index) { return Field<unsigned int>(0x6b0 + index * 4); }
unsigned int &Comment(int index) { return Field<unsigned int>(0x700 + index * 4); }
int &TrackCount() { return Field<int>(0x724); }
int &CommentLine() { return Field<int>(0x728); }
int &CommentTrack() { return Field<int>(0x72c); }
int &LockedPreview() { return Field<int>(0x730); }
int &FirstVisible() { return Field<int>(0x5974); }
unsigned char &Heard(int index) { return stored[0x1e9da + index]; }
SceneAnimationVmView *Vm(unsigned int id)
{
    return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch, AnimationVmId(id)));
}
const char *Label(unsigned int id)
{
    assert(id >= 100 && id < 100u + used);
    return labels[id - 100];
}
void Reset()
{
    memset(scene, 0, sizeof(*scene));
    memset(&g_MainRuntime, 0, sizeof(g_MainRuntime));
    memset(&g_InputState, 0, sizeof(g_InputState));
    memset(stored, 0, 0x1ea10);
    memset(vms, 0, 32 * sizeof(*vms));
    memset(nodes, 0, sizeof(nodes));
    memset(labels, 0, sizeof(labels));
    registry->first = registry->second = 0;
    used = soundCount = lastSound = commands = opcode = plays = requests = loads = 0;
    failLoad = false;
    textFile = &g_MainRuntime;
    *reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x588) = textFile;
    scene->menuFile = scene;
    scene->selection.position.count = 8;
    scene->selection.position.current = 5;
    scene->selection.wrapEnabled = 1;
    PushMenuSelection(&scene->selection);
    PushMenuSelection(&scene->selection);
    menu->page = 13;
    menu->state = 0;
    scene->time.current = 1;
    Heard(0) = 1;
}
void Step(int frame, unsigned int pressed = 0, unsigned int repeat = 0)
{
    scene->time.current = frame;
    g_InputState.pressed = pressed;
    g_InputState.repeat = repeat;
    assert(UpdateTitleState13(scene) == 0);
}
void Open()
{
    for (int frame = 1; frame <= 10; ++frame) Step(frame);
    assert(loads == 1 && TrackCount() == 12 && menu->state == 1);
    assert(scene->selection.position.count == 12 && used == 22);
    assert(!strcmp(Label(Track(0)), "Track 0"));
    assert(!strcmp(Label(Track(1)), "No. 2 ??????"));
    assert((Vm(Track(9))->flags.value & 2) && !(Vm(Track(10))->flags.value & 2));
    for (int frame = 0; frame <= 5; ++frame) Step(frame);
    assert(menu->state == 2 && CommentLine() == 3);
}
}

unsigned char *__stdcall LoadResourceFile(const char *name, unsigned int *size, int fromDisk)
{
    assert(!strcmp(name, "musiccmt.txt") && fromDisk == 0);
    ++loads;
    if (failLoad) return 0;
    char *data = static_cast<char *>(calloc(8192, 1));
    assert(data);
    char *out = data;
    out += sprintf(out, "# test header\r\n");
    for (int track = 0; track < 12; ++track)
    {
        out += sprintf(out, "@bgm/track%d.wav\r\nTrack %d\n", track, track);
        for (int line = 0; line < 8; ++line)
            out += sprintf(out, "Comment %d/%d\r\n", track, line);
    }
    // Native parsing skips each @ without decrementing the remaining count.
    // Supply readable zero storage past the final record as in the loader's
    // allocation; do not pass an unterminated, exact-size synthetic buffer.
    *size = static_cast<unsigned int>(out - data);
    return reinterpret_cast<unsigned char *>(data);
}

AnimationVmId __stdcall CreateSceneAnimationVmId(void *file, int script, int layer,
    const CameraVector *position, unsigned int flags)
{
    assert(layer == 23 && !position && !flags && used < 32);
    assert(file == (script == 20 ? g_AsciiScene->transitionFile :
        (script >= 41 && script <= 48 ? textFile : scene->menuFile)));
    SceneAnimationVmView *vm = &vms[used];
    vm->id = 100 + used;
    vm->scriptId = static_cast<short>(script);
    vm->drawNode.vm = vm;
    vm->drawNode.previous = &vm->drawNode;
    SceneVmNodeView *node = &nodes[used++];
    node->vm = vm;
    node->next = registry->first;
    registry->first = node;
    return AnimationVmId(vm->id);
}
void __cdecl SceneAnimationVmView::FormatPositionedText(int font, COLORREF foreground,
    COLORREF shadow, int x, unsigned int spacing, const char *format, ...)
{
    assert(!font && !shadow && !x && !spacing);
    assert(id >= 100 && id < 100u + used);
    va_list args; va_start(args, format);
    vsprintf(labels[id - 100], format, args);
    va_end(args);
    colors[id - 100] = foreground;
}
void __stdcall ConfigureAnimationPositionTween(AnimationVmExecutionView *vm, int duration,
    unsigned char mode, const CameraVector *initial, const CameraVector *target)
{
    assert(duration == 4 && !mode);
    SceneAnimationVmView *sceneVm = reinterpret_cast<SceneAnimationVmView *>(vm);
    assert(target == &sceneVm->position);
    sceneVm->position = *initial;
}
int __stdcall ExecuteAnimationVm(AnimationVmView *) { assert(!"unexpected interpreter"); return 0; }
void __fastcall QueueMenuSound(int ignored, int sound)
{
    assert(!ignored); ++soundCount; lastSound = sound;
}
void __stdcall EnqueueSoundCommand(SoundManagerQueueView *queue, int op, int value, const char *text)
{
    assert(queue == &g_SoundManagerQueue && !value && !strcmp(text, "dummy"));
    ++commands; opcode = op;
}
int __stdcall QueueMusicWaveRequest(int selection, const char *filename)
{
    assert(!selection); ++requests; strcpy(lastRequest, filename); return 0;
}
int __stdcall PlaySessionMusic(int track, int index)
{
    ++plays; lastTrack = track; lastIndex = index; return 0;
}

int main()
{
    scene = static_cast<TitleSceneView *>(calloc(1, sizeof(TitleSceneView)));
    menu = reinterpret_cast<MenuJoystickView *>(scene);
    registry = static_cast<SceneVmRegistryView *>(calloc(1, sizeof(SceneVmRegistryView)));
    vms = static_cast<SceneAnimationVmView *>(calloc(32, sizeof(SceneAnimationVmView)));
    stored = static_cast<unsigned char *>(calloc(1, 0x1ea10));
    g_AsciiScene = static_cast<AsciiSceneView *>(calloc(1, sizeof(AsciiSceneView)));
    assert(scene && registry && vms && stored && g_AsciiScene);
    g_AsciiScene->transitionFile = stored;
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(registry);
    g_ReplayRecordingWorkspace = reinterpret_cast<ReplayRecordingWorkspacePrefixView *>(stored);

    Reset(); Open();
    assert(!strcmp(Label(Comment(0)), "Comment 0/0"));
    assert(colors[Comment(0) - 100] == 0xffffff && Vm(Comment(0))->event == 2);
    Step(5, 0x10);
    assert(scene->selection.position.current == 11 && FirstVisible() == 2);
    assert(!(Vm(Track(0))->flags.value & 2) && (Vm(Track(11))->flags.value & 2));
    assert(Vm(Track(11))->event == 2 && lastSound == 10);
    Step(7, 1);
    assert(commands == 1 && opcode == 3 && !requests && LockedPreview() == 1);
    assert(CommentTrack() == 11 && CommentLine() == 0 && scene->time.current == 0);
    Step(0);
    assert(!strcmp(Label(Comment(0)), "locked0") && colors[Comment(0)-100] == 0x8080ff);
    Step(1, 1);
    assert(requests == 1 && !strcmp(lastRequest, "bgm/track11.wav") && opcode == 2);
    assert(!LockedPreview() && Heard(0) && !Heard(11));
    Step(0);
    assert(!strcmp(Label(Comment(0)), "Comment 11/0"));
    Step(1, 0x102);
    assert(menu->state == 3 && !scene->pendingStorage && lastSound == 9);
    assert(Vm(Track(11))->event == 1 && Vm(Comment(7))->event == 1);
    assert(scene->selection.depth == 1);
    unsigned int exitId = scene->exitVmId;
    Step(9); assert(!plays);
    Step(10);
    assert(menu->page == 1 && !scene->exitVmId && Vm(exitId)->event == 1);
    assert(plays == 1 && lastTrack == 0 && lastIndex == 0);
    assert(!strcmp(lastRequest, g_TitleMusicWaveFilename) && !scene->selection.depth);

    Reset(); failLoad = true;
    Step(1);
    assert(loads == 1 && menu->state == 3 && !scene->pendingStorage);
    assert(scene->selection.depth == 1 && lastSound == 9);
    Step(10);
    assert(menu->page == 1 && !scene->selection.depth && plays == 1);

    free(g_AsciiScene); free(stored); free(vms); free(registry); free(scene);
    return 0;
}
