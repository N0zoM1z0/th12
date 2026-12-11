#include "SessionHostLifetime.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "AsciiSceneLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmEvents.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <new>

MainRuntimeView g_MainRuntime;
SessionSettingsPrefixView g_SessionSettings;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
void *g_SessionOwner43e4;
unsigned int g_StageVariant, g_StageResourceFlags;
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
float g_AnimationTimeScale = 1.0f;
void __cdecl SuspendScriptViewerHost();

namespace
{
SceneAnimationFileView attached, retained, asciiFile;
unsigned char instruction;
unsigned char *scripts[128];
SceneVmRegistryView *registry;
int runs, callbacks;
struct Observation { SceneAnimationVmView *vm; short previous, value; } events[128];
int &Setting(unsigned int offset)
{
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_SessionSettings) + offset);
}
int &Runtime(unsigned int offset)
{
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + offset);
}
unsigned int &Id(SessionHostStorageView *host, unsigned int offset)
{
    return *reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(host) + offset);
}
SceneAnimationVmView *Lookup(unsigned int id)
{
    return reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch, AnimationVmId(id)));
}
void __fastcall ObserveEvent(AnimationEventVmView *vm, int value)
{
    assert(callbacks < 128);
    events[callbacks].vm = reinterpret_cast<SceneAnimationVmView *>(vm);
    events[callbacks].previous = vm->event;
    events[callbacks++].value = static_cast<short>(value);
}
void CheckVm(SceneAnimationVmView *vm, AnimationDocumentView *file, int script, int event)
{
    assert(vm && vm->file == file && vm->scriptId == script && vm->event == event);
}
void CheckPublished(unsigned int id, AnimationDocumentView *file, int script, int event)
{
    SceneAnimationVmView *vm = Lookup(id);
    CheckVm(vm, file, script, event);
    assert(vm->layer == 23 && !vm->offset.x && !vm->offset.y && !vm->offset.z);
}
void AssertLocks()
{
    for (int i = 0; i < 12; ++i) assert(g_MainRuntime.criticalDepth[i] == 0);
}
}

// The real script binding/VM reset, event, allocator, publication and lookup
// owners execute. Only the lower animation interpreter is observed here;
// it supplies the callback that a test script would install.
int __stdcall ExecuteAnimationVm(AnimationVmView *raw)
{
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(raw);
    assert(vm->file == &attached || vm->file == &retained || vm->file == &asciiFile);
    assert(vm->instruction == &instruction);
    vm->callback = ObserveEvent;
    ++runs;
    return 0;
}

int main()
{
    memset(&g_MainRuntime, 0, sizeof(g_MainRuntime));
    g_MainRuntime.flags = 0x8000;
    for (int i = 0; i < 12; ++i) InitializeCriticalSection(&g_MainRuntime.criticalSections[i]);
    registry = static_cast<SceneVmRegistryView *>(calloc(1, sizeof(*registry)));
    assert(registry);
    SceneVmPoolView *pool = reinterpret_cast<SceneVmPoolView *>(registry);
    for (int i = 0; i < 4096; ++i) new (&pool->vms[i]) SceneAnimationVmView;
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(registry);
    for (int i = 0; i < 128; ++i) scripts[i] = &instruction;
    memset(&attached, 0, sizeof(attached)); memset(&retained, 0, sizeof(retained)); memset(&asciiFile, 0, sizeof(asciiFile));
    attached.scripts = retained.scripts = asciiFile.scripts = scripts;
    g_AsciiScene = static_cast<AsciiSceneView *>(calloc(1, sizeof(AsciiSceneView)));
    assert(g_AsciiScene); g_AsciiScene->transitionFile = &asciiFile;
    SessionHostStorageView *host = static_cast<SessionHostStorageView *>(calloc(1, sizeof(SessionHostStorageView)));
    assert(host); g_SessionOwner43e4 = host;
    for (int i = 0; i < 8; ++i)
    {
        new (&host->primaryVms[i]) SceneAnimationVmView;
        new (&host->secondaryVms[i]) SceneAnimationVmView;
    }
    for (int i = 0; i < 2; ++i) new (&host->pairedVms[i]) SceneAnimationVmView;
    for (int i = 0; i < 4; ++i) new (&host->auxiliaryVms[i]) SceneAnimationVmView;
    new (&host->finalVm) SceneAnimationVmView;
    host->attachedFile = &attached;
    host->retainedFile = reinterpret_cast<AnimationFileView *>(&retained);
    ChainElement update, draw, overlay;
    memset(&update, 0, sizeof(update)); memset(&draw, 0, sizeof(draw)); memset(&overlay, 0, sizeof(overlay));
    update.flags = 1; draw.flags = 4; overlay.flags = 8;
    host->updateChain = &update; host->drawChain = &draw; host->overlayChain = &overlay;
    host->unknown6788 = 2;
    host->cleanupState = 99;
    SecondaryDialogueSessionView dialogue;
    memset(&dialogue, 0, sizeof(dialogue)); g_SecondaryDialogueSession = &dialogue;
    Setting(12) = 1; Setting(16) = 2; Setting(20) = 3;
    Setting(0x58) = 2; Setting(0x5c) = 4;
    Setting(0x60) = 1; Setting(0x64) = 2;
    Setting(0x68) = 2; Setting(0x84) = 0;
    Runtime(0x558) = 3; Runtime(0x564) = 1;
    g_StageVariant = 1; g_StageResourceFlags = 0;
    SuspendScriptViewerHost();
    assert(update.flags == 3 && draw.flags == 6 && overlay.flags == 10 && !host->cleanupState);
    assert(registry->nextId == 5 && registry->executedScripts == 28 && runs == 34);
    assert(attached.unknown130 == 4 && retained.unknown130 == 1);
    CheckPublished(Id(host, 0x6cbc), &attached, 0, 0);
    CheckPublished(2, &retained, 1, 0);
    CheckPublished(3, &attached, 0x33, 0);
    assert(Id(host, 0x6ca4) == 4 && Id(host, 0x6ca8) == 5);
    CheckPublished(4, &attached, 0x42, 3);
    CheckPublished(5, &attached, 0x47, 0);
    for (int i = 0; i < 8; ++i)
    {
        CheckVm(&host->primaryVms[i], &attached, 13 + i, i < 2 ? 2 : i == 2 ? 11 : 3);
        CheckVm(&host->secondaryVms[i], &attached, 21 + i, i == 0 ? 2 : i == 1 ? 9 : 3);
    }
    CheckVm(&host->pairedVms[0], &asciiFile, 3, 0); CheckVm(&host->pairedVms[1], &asciiFile, 4, 0);
    CheckVm(&host->auxiliaryVms[0], &attached, 0x4f, 0);
    CheckVm(&host->auxiliaryVms[1], &attached, 0x50, 12);
    CheckVm(&host->auxiliaryVms[2], &attached, 0x50, 13);
    CheckVm(&host->auxiliaryVms[3], &attached, 0x50, 11);
    CheckVm(&host->finalVm, &asciiFile, 0, 0);
    assert(callbacks == 24);
    assert(events[0].vm == &host->auxiliaryVms[1] && events[0].value == 7 && events[0].previous == 0);
    assert(events[1].vm == &host->auxiliaryVms[2] && events[1].value == 8);
    assert(events[2].vm == &host->auxiliaryVms[3] && events[2].value == 9);
    assert(events[3].vm == &host->auxiliaryVms[3] && events[3].value == 11 && events[3].previous == 9);
    assert(events[4].vm == &host->auxiliaryVms[1] && events[4].value == 12 && events[4].previous == 7);
    assert(events[5].vm == &host->auxiliaryVms[2] && events[5].value == 13 && events[5].previous == 8);
    assert(events[22].vm == Lookup(4) && events[22].value == 3 && events[23].vm == Lookup(4) && events[23].value == 3);
    AssertLocks();

    // An already active bank skips rebinding, but counters, final binding,
    // flag20 publication and the mandatory second difficulty ID still run.
    host->primaryVms[0].flags.value |= 1;
    host->cleanupState = 17;
    host->drawChain = 0;
    Runtime(0x558) = 8; Runtime(0x564) = 0;
    g_StageVariant = 2; g_StageResourceFlags = 0x20;
    SuspendScriptViewerHost();
    assert(registry->nextId == 7 && registry->executedScripts == 31 && runs == 37);
    assert(attached.unknown130 == 6 && retained.unknown130 == 1);
    assert(Id(host, 0x6cbc) == 1 && Id(host, 0x6ca4) == 4 && Id(host, 0x6ca8) == 7);
    CheckPublished(6, &attached, 0x4d, 0); CheckPublished(7, &attached, 0x47, 0);
    assert(callbacks == 41 && events[40].vm == Lookup(4) && events[40].value == 3);
    assert(!host->cleanupState); AssertLocks();

    // Mode8 without flag20 skips both of the optional middle publications.
    g_StageResourceFlags = 0;
    SuspendScriptViewerHost();
    assert(registry->nextId == 8 && registry->executedScripts == 33 && runs == 39);
    CheckPublished(8, &attached, 0x47, 0); AssertLocks();
    free(host); free(registry); free(g_AsciiScene);
    for (int i = 0; i < 12; ++i) DeleteCriticalSection(&g_MainRuntime.criticalSections[i]);
    return 0;
}
