#include "SecondaryShotAlignmentUpdate.hpp"
#include "SecondaryMasterLifecycle.hpp"
#include "SecondaryActorConstruction.hpp"
#include "AnimationVmEvents.hpp"
#include <assert.h>
#include <float.h>
#include <stdlib.h>
#include <string.h>

SecondaryMasterView *g_SecondaryMaster;
RenderBatchView *g_RenderBatch;
float g_AnimationTimeScale = 1.0f;

namespace
{
SecondaryShotView shot;
SecondaryActorConstructionView *actor;
AnimationEventVmView vm;
int notifications;
bool moveOnEvent;

void __fastcall Event(AnimationEventVmView *self, int event)
{
    assert(self == &vm && event == 2 && vm.event == -99);
    assert(shot.time.current == 5 && shot.motion.speed == 0);
    assert(shot.motion.velocity.x == 0 && shot.motion.velocity.y == 0);
    assert(shot.motion.velocity.z == 8.0f && shot.state == 1);
    if (moveOnEvent) actor->state.world.position.x = -20.0f;
    ++notifications;
}
void Reset(int frame, float x, float y)
{
    memset(&shot, 0, sizeof(shot));
    shot.state = 1;
    shot.time.current = frame;
    shot.animationId = 11;
    shot.motion.speed = 10.0f;
    shot.motion.velocity.x = 4.0f;
    shot.motion.velocity.y = 6.0f;
    shot.motion.velocity.z = 8.0f;
    shot.motion.angle = 0.5f;
    shot.unknown070 = 0x12345678;
    vm.event = -99;
    notifications = 0;
    moveOnEvent = false;
    actor->state.flags = 0;
    actor->state.world.position.x = x;
    actor->state.world.position.y = y;
}
void Update()
{
    assert(UpdateSecondaryAlignmentShot(0, &shot) == 0);
}
void CheckWait(unsigned int direction)
{
    assert(shot.trackedActor == actor && shot.trackedSerial == 73);
    assert(shot.time.current == 1000 && shot.time.previous == 999 &&
        shot.time.fraction == 1000.0f && shot.time.scale == &g_AnimationTimeScale);
    assert(shot.unknown070 == direction && shot.motion.angle == 0.5f);
    assert(notifications == 1 && vm.event == 2);
    shot.time.current = 1003;
    Update();
    assert(shot.motion.speed == 0 && notifications == 1);
    shot.time.current = 1004;
    Update();
    assert(shot.motion.speed == 24.0f && notifications == 1);
    unsigned int angleBits;
    memcpy(&angleBits, &shot.motion.angle, sizeof(angleBits));
    assert(angleBits == direction);
}
}

int __stdcall ExecuteAnimationVm(AnimationVmView *)
{
    assert(false); // The real notify-only event must not execute an animation.
    return 0;
}
int main()
{
    SecondaryMasterView *master = static_cast<SecondaryMasterView *>(calloc(1, sizeof(*master)));
    actor = static_cast<SecondaryActorConstructionView *>(calloc(1, sizeof(*actor)));
    AnimationBindingListsView *lists = static_cast<AnimationBindingListsView *>(calloc(1, sizeof(*lists)));
    assert(master && actor && lists);
    SecondaryMasterActorNodeView actorNode = {reinterpret_cast<SecondaryActorDeleteView *>(actor), 0};
    master->first = &actorNode;
    g_SecondaryMaster = master;
    actor->unknown27b4 = 73;
    vm.id = 11;
    vm.callback = Event;
    AnimationBindingNodeView node = {reinterpret_cast<AnimationBindingVmView *>(&vm), 0};
    lists->first = &node;
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(lists);

    Reset(5, 20.0f, -16.0f);
    Update(); CheckWait(0);
    Reset(5, -20.0f, 32.0f);
    Update(); CheckWait(0x40490fdbu);
    Reset(5, 20.0f, 0.0f);
    moveOnEvent = true;
    Update(); CheckWait(0x40490fdbu); // Direction is chosen after notification.

    const float misses[] = {-16.01f, 32.01f};
    for (int i = 0; i < 2; ++i)
    {
        Reset(5, 20.0f, misses[i]);
        Update();
        assert(shot.trackedActor == actor && shot.time.current == 5 && !notifications);
        assert(shot.motion.speed == 10.0f && shot.unknown070 == 0x12345678u);
    }
    Reset(5, 192.0f, 0.0f);
    shot.trackedSerial = 74;
    Update();
    assert(!shot.trackedActor && !shot.trackedSerial && !notifications);
    Reset(5, 20.0f, 0.0f);
    actor->state.flags = 0x20;
    Update();
    assert(!shot.trackedActor && !shot.trackedSerial && !notifications);
    Reset(4, 20.0f, 0.0f);
    Update(); assert(!shot.trackedActor && !notifications);
    Reset(1000, 20.0f, 0.0f);
    Update(); assert(!shot.trackedActor && !notifications);
    Reset(5, 20.0f, 0.0f);
    shot.state = 2;
    SecondaryShotView before = shot;
    Update(); assert(memcmp(&shot, &before, sizeof(shot)) == 0 && !notifications);
    Reset(5, 20.0f, 0.0f);
    g_SecondaryMaster = 0;
    shot.trackedActor = actor;
    Update(); assert(!shot.trackedActor && !shot.trackedSerial && !notifications);

    free(lists); free(actor); free(master);
    return 0;
}
