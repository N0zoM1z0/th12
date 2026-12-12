#include "SecondaryEndingSpawn.hpp"
#include "SecondaryEndingController.hpp"
#include "SecondaryActorFactory.hpp"
#include "SecondaryEffectFactory.hpp"
#include "SessionValueAnimationEvents.hpp"
#include "SceneAnimationFactory.hpp"
#include "SoundEffectEnqueue.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

// The source reads the physical session settings beyond its public prefix.
extern "C" { unsigned int EndingSpawnSettings[0x98 / sizeof(unsigned int)]; }
#pragma comment(linker,"/alternatename:?g_SessionSettings@@3USessionSettingsPrefixView@@A=_EndingSpawnSettings")
MainRuntimeView g_MainRuntime = {0};
SecondaryHostFilesView *g_SecondaryActorFiles;
void *g_SessionOwner43e4;
RenderBatchView *g_RenderBatch;
SoundManagerQueueView g_SoundManagerQueue;
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];
float g_AnimationTimeScale = 1.0f;

namespace
{
SecondaryEndingControllerView *owner;
SecondaryActorConstructionView *actor;
SessionHostStorageView *firstHost, *liveHost;
SceneVmRegistryView *registry;
SceneAnimationVmView *slots;
SceneAnimationFileView *file;
int phase, mode, expectedCounter;
const char *expectedScript;
bool locking;

void __fastcall ObserveBanner(AnimationEventVmView *vm, int event)
{
    assert(phase == 5 && vm->event == 77);
    assert(event == (mode == -1 ? 10 : mode + 6));
    assert(owner->time.current == 123);
    vm->event = -99;
    ++phase;
}

void Check(int selected, const char *name, int bucket, int counter, const bool lock)
{
    mode = selected;
    expectedScript = name;
    expectedCounter = counter;
    locking = lock;
    phase = 0;
    EndingSpawnSettings[2] = bucket * 17 + 16; // Use the quotient, not the remainder.
    EndingSpawnSettings[0x94 / 4] = 17;
    memset(owner, 0, sizeof(*owner));
    memset(slots, 0, 4 * sizeof(*slots));
    memset(file, 0, sizeof(*file));
    registry->first = registry->firstTail = 0;
    registry->nextId = 0;
    owner->time.current = 123;
    owner->time.previous = 122;
    owner->firstCount = 82;
    owner->secondCount = 67;
    owner->factor = 2.25f;
    owner->mode = 99;
    owner->countdownEndFrame = -1;
    g_SessionOwner43e4 = firstHost;
    g_MainRuntime.flags = lock ? 0x8000u : 0u;
    memset(&g_SoundManagerQueue, 0, sizeof(g_SoundManagerQueue));
    for (int i = 0; i < 12; ++i) g_SoundManagerQueue.effects.ids[i] = -1;

    BeginSecondaryEndingController(owner, selected);
    assert(phase == 10 && slots[0].event == (mode == -1 ? 10 : mode + 6));
    assert(owner->unknown02c == 1 && owner->actor == actor && owner->mode == mode);
    assert(owner->secondaryActorId == 700 && owner->countdownEndFrame == 720);
    assert(owner->animationId == 2 && owner->unknown040 == 3 && owner->notificationVmId == 4);
    assert(owner->time.current == 0 && owner->time.previous == -1 && owner->time.fraction == 0.0f);
    assert(owner->time.flags == 1 && owner->time.scale == &g_AnimationTimeScale);
    assert(owner->factor == 0.0f && !owner->firstCount && !owner->secondCount);
    assert(registry->first == &slots[0].updateNode && registry->firstTail == &slots[3].updateNode);
    assert(slots[0].updateNode.next == &slots[1].updateNode && slots[1].updateNode.next == &slots[2].updateNode);
    assert(!g_MainRuntime.criticalDepth[9] && file->unknown130 == 1);
    assert(g_SoundManagerQueue.effects.ids[0] == 52 && g_SoundManagerQueue.effects.pans[0][0] == 0);
    assert(g_SoundManagerQueue.effects.ids[1] == 54 && g_SoundManagerQueue.effects.pans[1][0] == 104);

    // A second update in this phase does not rerun any provider or rewrite state.
    BeginSecondaryEndingController(owner, -2);
    assert(phase == 10 && owner->mode == selected && registry->nextId == 4);
}
}

// Test-only substitutions for the external lifecycle boundaries. The real
// list publisher, ID lookup, sound queue and Win32 lock still execute.
SecondaryActorConstructionView *__stdcall CreateSecondaryActor(const char *name,
    const SecondaryActorCreationParameters *parameters)
{
    assert(phase == 0 && owner->unknown02c == 1 && !owner->actor && owner->mode == 99);
    assert(!strcmp(expectedScript, name));
    SecondaryActorCreationParameters expected;
    memset(&expected, 0, sizeof(expected));
    expected.position.y = 128.0f;
    expected.counterValue = expectedCounter;
    assert(!memcmp(&expected, parameters, sizeof(expected)));
    actor->unknown27b4 = 700;
    actor->state.world.position.x = 20.0f;
    actor->state.world.position.y = 64.0f;
    actor->state.world.position.z = 9.0f;
    ++phase;
    return actor;
}
int __fastcall SecondaryActorEndingCallback(SecondaryActorConstructionView *)
{
    abort(); // The real startup installs the callback; it does not run it.
    return -1;
}
void __stdcall RefreshSessionValueAnimationEvents(SessionHostStorageView *host, int selected)
{
    assert(phase == 1 && host == firstHost && selected == -1);
    assert(owner->actor == actor && owner->secondaryActorId == 700 && owner->mode == mode);
    assert(actor->unknown103c == reinterpret_cast<unsigned int>(&SecondaryActorEndingCallback));
    g_SessionOwner43e4 = liveHost;
    ++phase;
}
AnimationVmId __stdcall CreateSecondaryRetainedEffect(int type, const void *raw)
{
    const CameraVector &position = *static_cast<const CameraVector *>(raw);
    assert(phase == 2 && type == 2 && position.x == 0.0f && position.y == 128.0f && position.z == 0.0f);
    phase = 4;
    return AnimationVmId(501);
}
AnimationVmId __stdcall CreateSceneAnimationVmId(void *ownerFile, int script, int layer,
    const CameraVector *position, unsigned int flags)
{
    assert(ownerFile == liveHost->attachedFile && layer == 23 && !position && !flags);
    if (phase == 4)
    {
        assert(script == 82);
        slots[0].event = 77;
        slots[0].callback = ObserveBanner;
        ++phase;
        return PublishSceneVmPrimaryBack(&slots[0]);
    }
    assert(phase == 8 || phase == 9);
    assert(script == (phase == 8 ? 134 : 136));
    assert(owner->animationId == 2 && !owner->firstCount && !owner->secondCount && owner->factor == 0.0f);
    assert(owner->countdownEndFrame == -1 && !g_MainRuntime.criticalDepth[9]);
    if (phase == 9) assert(owner->unknown040 == 3);
    SceneAnimationVmView *slot = &slots[phase - 6];
    ++phase;
    return PublishSceneVmPrimaryBack(slot);
}
SceneAnimationVmView *AllocateSceneAnimationVm()
{
    assert(phase == 6 && file->unknown130 == 1);
    assert(g_MainRuntime.criticalDepth[9] == (locking ? 1 : 0));
    assert(owner->time.current == 0 && owner->time.previous == -1);
    assert(g_SoundManagerQueue.effects.ids[0] == 52 && g_SoundManagerQueue.effects.ids[1] == 54);
    ++phase;
    return &slots[1];
}
void SceneAnimationFileView::BindScript(SceneAnimationVmView *vm, int script)
{
    assert(phase == 7 && this == file && vm == &slots[1] && script == 207);
    assert(g_MainRuntime.criticalDepth[9] == (locking ? 1 : 0));
    assert(vm->layer == 23 && (vm->flags2 & 1));
    assert(vm->offset.x == 244.0f && vm->offset.y == 80.0f && vm->offset.z == 9.0f);
    assert(!owner->animationId && registry->nextId == 1);
    ++phase;
}

int main()
{
    SecondaryEndingControllerView controller;
    owner = &controller;
    actor = static_cast<SecondaryActorConstructionView *>(calloc(1, sizeof(*actor)));
    firstHost = static_cast<SessionHostStorageView *>(calloc(1, sizeof(*firstHost)));
    liveHost = static_cast<SessionHostStorageView *>(calloc(1, sizeof(*liveHost)));
    registry = static_cast<SceneVmRegistryView *>(calloc(1, sizeof(*registry)));
    slots = static_cast<SceneAnimationVmView *>(calloc(4, sizeof(*slots)));
    file = static_cast<SceneAnimationFileView *>(calloc(1, sizeof(*file)));
    g_SecondaryActorFiles = static_cast<SecondaryHostFilesView *>(calloc(1, sizeof(*g_SecondaryActorFiles)));
    assert(actor && firstHost && liveHost && registry && slots && file && g_SecondaryActorFiles);
    g_SecondaryActorFiles->file = reinterpret_cast<AnimationFileView *>(file);
    liveHost->attachedFile = file;
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(registry);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    Check(1, "UFO_Red", 0, 1600, false);
    Check(2, "UFO_Blue", 1, 1900, true);
    Check(3, "UFO_Green", 2, 2100, false);
    Check(-1, "UFO_Rainbow", 3, 2300, true);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);
    free(g_SecondaryActorFiles); free(file); free(slots); free(registry);
    free(liveHost); free(firstHost); free(actor);
    return 0;
}
