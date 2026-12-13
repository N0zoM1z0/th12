#include "SecondaryShotBeamUpdate.hpp"
#include "SecondaryShotFactory.hpp"
#include "SessionReferencesLifetime.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "SessionHostLifetime.hpp"
#include "AnimationVmEvents.hpp"
#include "SoundEffectEnqueue.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

SecondaryActorReferencesView *g_SecondaryActorReferences;
SecondaryMasterView *g_SecondaryMaster;
void *g_SessionOwner43e4;
RenderBatchView *g_RenderBatch;
SoundManagerQueueView g_SoundManagerQueue;
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];

namespace
{
SessionReferencesLifetimePrefixView *reference;
SessionHostStorageView *host;
SessionRetentionAnimationsPrefixView retention = {0};
SecondaryShotView shot;
SecondaryShotDescriptor descriptor;
AnimationBindingListsView *lists;
AnimationEventVmView vms[2];
AnimationBindingNodeView nodes[2];
void *methods[21];
struct BufferFixture { void **methods; } buffer;
int panCalls, eventCalls, events[2], eventIds[2];
LONG expectedPan;

HRESULT WINAPI SetPan(SoundBufferView *self, LONG pan)
{
    assert(self == reinterpret_cast<SoundBufferView *>(&buffer));
    assert(pan == expectedPan && shot.state != 2 && !eventCalls);
    assert(shot.motion.position.x == 17.5f && shot.motion.position.y == -4.25f);
    assert(shot.motion.position.z == 0);
    ++panCalls;
    return E_FAIL; // The native callback ignores the COM result.
}
void __fastcall Event(AnimationEventVmView *vm, int event)
{
    assert(eventCalls < 2 && panCalls == 1);
    assert(vm->event == -99);
    if (event == 1)
    {
        assert(shot.state == 2);
        assert(SecondaryShotBeamActive(g_SecondaryActorReferences, descriptor.emitter) == 1);
        assert(g_SoundManagerQueue.effects.ids[0] == -1);
    }
    else
    {
        assert(event == 3 && shot.state == 1 && shot.signaled == 1 && !shot.hit);
    }
    eventIds[eventCalls] = vm->id;
    events[eventCalls++] = event;
}
void Reset()
{
    memset(reference, 0, sizeof(*reference));
    memset(host, 0, sizeof(*host));
    memset(&shot, 0, sizeof(shot));
    memset(&descriptor, 0, sizeof(descriptor));
    memset(&g_SoundManagerQueue, 0, sizeof(g_SoundManagerQueue));
    for (int i = 0; i < 12; ++i) g_SoundManagerQueue.effects.ids[i] = -1;
    reinterpret_cast<SoundEffectRuntimeView *>(g_SoundManagerQueue.unknown1988)[21].buffer =
        reinterpret_cast<SoundBufferView *>(&buffer);
    g_SessionOwner43e4 = host;
    g_SecondaryMaster = reinterpret_cast<SecondaryMasterView *>(reference); // Non-null gate only.
    descriptor.emitter = 2;
    descriptor.update = UpdateSecondaryBeamShot;
    shot.descriptor = &descriptor;
    shot.state = 1;
    shot.animationId = 11; shot.auxiliaryAnimationId = 12;
    shot.height = 430;
    shot.signaled = 1;
    reference->timeC420.current = 0;
    reference->unknownc41c = 2;
    reference->position.x = -96;
    SecondaryShotEmitterView &emitter = SecondaryShotEmitter(g_SecondaryActorReferences, 2);
    emitter.x = 2240; emitter.y = -544;
    SecondaryShotBeamActive(g_SecondaryActorReferences, 2) = 1;
    for (int i = 0; i < 2; ++i)
    {
        memset(&vms[i], 0, sizeof(vms[i]));
        vms[i].id = 11 + i; vms[i].event = -99; vms[i].callback = Event;
        nodes[i].vm = reinterpret_cast<AnimationBindingVmView *>(&vms[i]);
        nodes[i].next = i == 0 ? &nodes[1] : 0;
    }
    lists->first = nodes; lists->second = 0;
    panCalls = eventCalls = 0;
    expectedPan = -500;
}
void CheckPosition()
{
    assert(shot.motion.position.x == 17.5f && shot.motion.position.y == -4.25f &&
        shot.motion.position.z == 0);
}
void Update()
{
    assert(descriptor.update(0, &shot) == 0); // Unused ECX owner.
    CheckPosition();
}
void ReleaseCases()
{
    for (int gate = 0; gate < 4; ++gate)
    {
        Reset();
        switch (gate)
        {
        case 0: reference->timeC420.current = -1; break;
        case 1: reference->unknownc41c = 1; break;
        case 2: host->animations = &retention; break;
        case 3: g_SecondaryMaster = 0; break;
        }
        Update();
        assert(shot.state == 2 && shot.height == 458 && shot.signaled == 1);
        assert(panCalls == 1 && eventCalls == 2 && events[0] == 1 && events[1] == 1);
        assert(eventIds[0] == 11 && eventIds[1] == 12);
        assert(vms[0].event == 1 && vms[1].event == 1);
        assert(!SecondaryShotBeamActive(g_SecondaryActorReferences, 2));
        assert(g_SoundManagerQueue.effects.ids[0] == 21 && g_SoundManagerQueue.effects.counts[0] == -1);
        Update(); // Release state still follows the emitter, but does not pan or notify again.
        assert(panCalls == 1 && eventCalls == 2 && shot.height == 458);
    }
}
void ActiveCases()
{
    Reset(); g_SessionOwner43e4 = 0;
    Update();
    assert(shot.state == 1 && shot.height == 458 && !shot.signaled && panCalls == 1);
    assert(eventCalls == 1 && events[0] == 3 && eventIds[0] == 11);
    assert(vms[0].event == 3 && vms[1].event == -99);
    assert(SecondaryShotBeamActive(g_SecondaryActorReferences, 2) == 1);
    assert(g_SoundManagerQueue.effects.ids[0] == -1);
    Reset(); shot.hit = 1; shot.height = 448;
    reference->position.x = 96; expectedPan = 500;
    Update(); assert(shot.height == 448 && shot.signaled == 1 && !eventCalls);
    Reset(); shot.signaled = 2; shot.height = 449;
    Update(); assert(shot.height == 449 && shot.signaled == 2 && !eventCalls);
    Reset(); shot.state = 3;
    Update(); assert(shot.state == 3 && shot.height == 458 && !eventCalls);
    Reset(); shot.state = 2;
    Update(); assert(!panCalls && !eventCalls && shot.height == 430);
}
}
int __stdcall ExecuteAnimationVm(AnimationVmView *)
{
    assert(false); // The notify-only beam path must never execute the interpreter.
    return 0;
}
int main()
{
    reference = static_cast<SessionReferencesLifetimePrefixView *>(calloc(1, sizeof(*reference)));
    host = static_cast<SessionHostStorageView *>(calloc(1, sizeof(*host)));
    lists = static_cast<AnimationBindingListsView *>(calloc(1, sizeof(*lists)));
    assert(reference && host && lists);
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(reference);
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(lists);
    buffer.methods = methods;
    methods[16] = reinterpret_cast<void *>(SetPan);
    ReleaseCases(); ActiveCases();
    free(lists); free(host); free(reference);
    return 0;
}
