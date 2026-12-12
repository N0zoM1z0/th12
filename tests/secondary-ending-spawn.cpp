#include "SecondaryEndingSpawn.hpp"
#include "SecondaryEndingUpdate.hpp"
#include "SecondaryEndingController.hpp"
#include "SessionOwner4534Initialization.hpp"
#include "SessionValueQueue.hpp"
#include "SecondaryMasterLifecycle.hpp"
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
SecondaryMasterView *g_SecondaryMaster;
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
int spriteWrites, slotChecks;
bool hasSlots;

SessionValueQueueView &Queue()
{
    return *reinterpret_cast<SessionValueQueueView *>(EndingSpawnSettings + 3);
}

struct PanBuffer : SoundBufferView
{
    LONG pan;
    int calls;
    HRESULT WINAPI SetPan(LONG value) { pan = value; ++calls; return S_OK; }
#define UNUSED_METHOD(type, name, args) type WINAPI name args { return (abort(), 0); }
    UNUSED_METHOD(HRESULT, QueryInterface, (const GUID &, void **))
    UNUSED_METHOD(ULONG, AddRef, ())
    UNUSED_METHOD(ULONG, Release, ())
    UNUSED_METHOD(HRESULT, GetCaps, (SoundBufferCapabilities *))
    UNUSED_METHOD(HRESULT, GetCurrentPosition, (DWORD *, DWORD *))
    UNUSED_METHOD(HRESULT, GetFormat, (SoundWaveFormatView *, DWORD, DWORD *))
    UNUSED_METHOD(HRESULT, GetVolume, (LONG *))
    UNUSED_METHOD(HRESULT, GetPan, (LONG *))
    UNUSED_METHOD(HRESULT, GetFrequency, (DWORD *))
    UNUSED_METHOD(HRESULT, GetStatus, (DWORD *))
    UNUSED_METHOD(HRESULT, Initialize, (SoundDeviceView *, const SoundBufferDescription *))
    UNUSED_METHOD(HRESULT, Lock, (DWORD, DWORD, void **, DWORD *, void **, DWORD *, DWORD))
    UNUSED_METHOD(HRESULT, Play, (DWORD, DWORD, DWORD))
    UNUSED_METHOD(HRESULT, SetCurrentPosition, (DWORD))
    UNUSED_METHOD(HRESULT, SetFormat, (const SoundWaveFormatView *))
    UNUSED_METHOD(HRESULT, SetVolume, (LONG))
    UNUSED_METHOD(HRESULT, SetFrequency, (DWORD))
    UNUSED_METHOD(HRESULT, Stop, ())
    UNUSED_METHOD(HRESULT, Unlock, (void *, DWORD, void *, DWORD))
    UNUSED_METHOD(HRESULT, Restore, ())
#undef UNUSED_METHOD
};

void __fastcall ObserveBanner(AnimationEventVmView *vm, int event)
{
    assert(phase == 5 && vm->event == 77);
    assert(event == (mode == -1 ? 10 : mode + 6));
    assert(owner->time.current == 123);
    vm->event = -99;
    ++phase;
}

void Check(int selected, const char *name, int bucket, int counter, bool lock, bool fromUpdate = false)
{
    mode = selected;
    expectedScript = name;
    expectedCounter = counter;
    locking = lock;
    phase = 0;
    EndingSpawnSettings[2] = bucket * 17 + 16; // Use the quotient, not the remainder.
    EndingSpawnSettings[0x94 / 4] = 17;
    memset(owner, 0, sizeof(*owner));
    memset(slots, 0, 5 * sizeof(*slots));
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

    if (fromUpdate)
    {
        Queue().phase = 3; Queue().reset = 0; Queue().lastMatch = selected;
        assert(SessionOwner4534UpdateCallback(owner) == 1);
    }
    else BeginSecondaryEndingController(owner, selected);
    assert(phase == 10 && slots[0].event == (mode == -1 ? 10 : mode + 6));
    assert(owner->unknown02c == 1 && owner->actor == actor && owner->mode == mode);
    assert(owner->secondaryActorId == 700 && owner->countdownEndFrame == 720);
    assert(owner->animationId == 2 && owner->unknown040 == 3 && owner->notificationVmId == 4);
    assert(owner->time.current == static_cast<int>(fromUpdate));
    assert(owner->time.previous == (fromUpdate ? 0 : -1));
    assert(owner->time.fraction == (fromUpdate ? 1.0f : 0.0f));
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

void CheckLiveAndRetire()
{
    PanBuffer buffer;
    buffer.calls = 0;
    reinterpret_cast<SoundEffectRuntimeView *>(g_SoundManagerQueue.unknown1988)[54].buffer = &buffer;
    SecondaryMasterActorNodeView node = {reinterpret_cast<SecondaryActorDeleteView *>(actor), 0};
    g_SecondaryMaster->first = &node;
    slots[1].drawNode.vm = &slots[1];
    slots[1].scriptId = 207;
    slots[1].drawNode.next = &slots[4].drawNode;
    slots[4].drawNode.vm = &slots[4];
    slots[4].scriptId = 206;
    liveHost->auxiliaryVms[3].file = liveHost->auxiliaryVms[2].file = firstHost->attachedFile;
    liveHost->auxiliaryVms[1].file = 0;
    liveHost->unknown6788 = 2;
    liveHost->animations = reinterpret_cast<SessionRetentionAnimationsPrefixView *>(firstHost);
    Queue().values[0] = 5;
    Queue().values[1] = 6;
    Queue().values[2] = 7;
    Queue().count = Queue().phase = 3;
    Queue().reset = 4;
    Queue().lastMatch = -1;
    spriteWrites = slotChecks = 0;
    hasSlots = false;
    owner->notificationDuration = 5;
    owner->factor = 0.5f;
    assert(owner->time.current == 1);
    actor->state.world.position.x = -96.0f;
    actor->state.world.position.y = 3.0f;
    assert(SessionOwner4534UpdateCallback(owner) == 1);
    assert(spriteWrites == 2 && slotChecks == 1 && owner->time.current == 2);
    assert(buffer.calls == 1 && buffer.pan == -500 && owner->notificationDuration == 4);
    assert(*reinterpret_cast<int *>(actor->state.unknown23c) == -999);
    assert(actor->state.counter.flags & 2);
    assert(slots[1].offset.x == 128.0f && slots[1].offset.y == 19.0f && slots[1].offset.z == 9.0f);
    assert(slots[4].rotation.x == 3.14159274f && (slots[4].flags.value & 4));

    owner->time.current = 420;
    assert(SessionOwner4534UpdateCallback(owner) == 1);
    assert(slotChecks == 1 && *reinterpret_cast<int *>(actor->state.unknown23c) == 999);
    assert(owner->notificationDuration == 3);
    g_SecondaryMaster->first = 0;
    phase = 20;
    assert(SessionOwner4534UpdateCallback(owner) == 1);
    assert(phase == 24 && !owner->secondaryActorId && !owner->actor && !owner->unknown02c && !owner->animationId);
    assert(owner->notificationDuration == 3 && owner->time.current == 422);
    assert(Queue().reset == 4 && Queue().lastMatch == -1);
    assert(!g_MainRuntime.criticalDepth[9]);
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
    if (phase == 20)
    {
        assert(host == liveHost && selected == -1 && g_SoundManagerQueue.effects.counts[1] == -1);
        assert(!Queue().values[0] && !Queue().values[1] && !Queue().values[2]);
        assert(!Queue().count && !Queue().phase && !owner->unknown02c);
        ++phase;
        return;
    }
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

void __stdcall ReleaseSecondaryAnimation(AnimationVmId id)
{
    assert(phase == 21 && id.value == 2 && owner->animationId == 2);
    ++phase;
}
void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id, short event)
{
    assert((phase == 22 || phase == 23) && id.value == static_cast<unsigned int>(phase - 19));
    assert(event == 1 && !owner->animationId);
    ++phase;
}
int __cdecl HasSecondaryMasterSlot()
{
    ++slotChecks;
    return hasSlots;
}
int AnimationDocumentView::BindSprite(AnimationVmView *vm, int sprite)
{
    assert(this == firstHost->attachedFile && spriteWrites < 2);
    assert(vm == reinterpret_cast<AnimationVmView *>(&liveHost->auxiliaryVms[spriteWrites ? 2 : 3]));
    assert(sprite == (spriteWrites ? 70 : 68));
    ++spriteWrites;
    return 0;
}

int main()
{
    SecondaryEndingControllerView controller;
    owner = &controller;
    actor = static_cast<SecondaryActorConstructionView *>(calloc(1, sizeof(*actor)));
    firstHost = static_cast<SessionHostStorageView *>(calloc(1, sizeof(*firstHost)));
    liveHost = static_cast<SessionHostStorageView *>(calloc(1, sizeof(*liveHost)));
    registry = static_cast<SceneVmRegistryView *>(calloc(1, sizeof(*registry)));
    slots = static_cast<SceneAnimationVmView *>(calloc(5, sizeof(*slots)));
    file = static_cast<SceneAnimationFileView *>(calloc(2, sizeof(*file)));
    g_SecondaryActorFiles = static_cast<SecondaryHostFilesView *>(calloc(1, sizeof(*g_SecondaryActorFiles)));
    g_SecondaryMaster = static_cast<SecondaryMasterView *>(calloc(1, sizeof(*g_SecondaryMaster)));
    assert(actor && firstHost && liveHost && registry && slots && file && g_SecondaryActorFiles && g_SecondaryMaster);
    g_SecondaryActorFiles->file = reinterpret_cast<AnimationFileView *>(file);
    liveHost->attachedFile = file;
    firstHost->attachedFile = &file[1];
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(registry);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[9]);
    Check(1, "UFO_Red", 0, 1600, false);
    Check(2, "UFO_Blue", 1, 1900, true);
    Check(3, "UFO_Green", 2, 2100, false);
    Check(-1, "UFO_Rainbow", 3, 2300, true, true);
    CheckLiveAndRetire();
    DeleteCriticalSection(&g_MainRuntime.criticalSections[9]);
    free(g_SecondaryMaster); free(g_SecondaryActorFiles); free(file); free(slots); free(registry);
    free(liveHost); free(firstHost); free(actor);
    return 0;
}
