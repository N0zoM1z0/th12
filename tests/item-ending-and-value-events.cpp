#include "SecondaryItemEndingTransition.hpp"
#include "SecondaryEndingController.hpp"
#include "SessionValueAnimationEvents.hpp"
#include "SessionValueQueue.hpp"
#include "SceneAnimationFactory.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

SessionSettingsPrefixView g_SessionSettings = {0};
void *g_SessionOwner4534;
RenderBatchView *g_RenderBatch;

namespace
{
SessionHostStorageView *host;
SceneAnimationVmView *effect;
SessionValueQueueView &Values()
{
    return *reinterpret_cast<SessionValueQueueView *>(reinterpret_cast<unsigned char *>(&g_SessionSettings) + 0xc);
}
struct ExpectedEvent
{
    SceneAnimationVmView *vm;
    short event;
    short oldEvent;
};
ExpectedEvent expected[6];
int expectedCount, executed, notified, created;
bool changeQueue;
void Append(SceneAnimationVmView *vm, short event)
{
    short previous = vm->event;
    for (int i = 0; i < expectedCount; ++i)
        if (expected[i].vm == vm) previous = expected[i].event;
    ExpectedEvent e = {vm, event, previous};
    expected[expectedCount++] = e;
}
void __fastcall ObserveNotify(AnimationEventVmView *vm, int event)
{
    assert(executed < expectedCount);
    const ExpectedEvent &e = expected[executed];
    assert(reinterpret_cast<SceneAnimationVmView *>(vm) == e.vm);
    assert(event == e.event && vm->event == e.oldEvent);
    ++notified;
    // The wrapper must overwrite even an event changed by the callback.
    vm->event = -99;
    if (changeQueue && executed == 0) Values().values[1] = 123;
}
void TestTransition()
{
    SecondaryEndingControllerView controller;
    memset(&controller, 0, sizeof(controller));
    g_SessionOwner4534 = &controller;
    SecondaryItemView *item = static_cast<SecondaryItemView *>(calloc(1, sizeof(SecondaryItemView)));
    SecondaryItemView *expectedItem = static_cast<SecondaryItemView *>(calloc(1, sizeof(SecondaryItemView)));
    assert(item && expectedItem);
    for (int age = 59; age <= 60; ++age)
        for (int mode = -2; mode <= 4; ++mode)
            for (int type = 0; type <= 3; ++type)
            {
                memset(item, 0x5a, sizeof(*item));
                item->state = 4;
                item->type = type;
                item->velocity.x = 2.0f;
                item->velocity.y = -3.0f;
                controller.time.current = age;
                controller.mode = mode;
                memcpy(expectedItem, item, sizeof(*item));
                bool accepted = age >= 60 && (mode == -1 || (mode >= 1 && mode <= 3)) && (type == 1 || type == 2);
                if (accepted)
                {
                    expectedItem->state = 7;
                    expectedItem->velocity.x = 0;
                    expectedItem->velocity.y = 0;
                    expectedItem->unknown9bc = 0;
                }
                assert(TrySecondaryItemEndingTransition(item) == static_cast<int>(accepted));
                assert(!memcmp(item, expectedItem, sizeof(*item)));
            }
    free(expectedItem); free(item);
    g_SessionOwner4534 = 0;
}
void TestRefresh(int selected, unsigned int cursor, bool mutate)
{
    Values().values[0] = 11; Values().values[1] = 22; Values().values[2] = 33;
    host->unknown6788 = cursor;
    for (int i = 0; i < 4; ++i)
    {
        host->auxiliaryVms[i].event = static_cast<short>(90 + i);
        host->auxiliaryVms[i].callback = i == 3 ? 0 : ObserveNotify;
    }
    effect->event = 77;
    effect->callback = ObserveNotify;
    expectedCount = executed = notified = created = 0;
    changeQueue = mutate;
    int index = cursor + 1;
    // Ensure the first callback exists in the mutation case.
    if (mutate) assert(host->auxiliaryVms[index].callback);
    short values[3] = {21, static_cast<short>(mutate ? 133 : 32), 43};
    for (int i = 0; i < 3; ++i)
    {
        SceneAnimationVmView *vm = &host->auxiliaryVms[index];
        Append(vm, values[i]);
        if (selected == i) Append(vm, 17);
        if (++index >= 4) index = 1;
    }
    if (selected >= 0)
    {
        Append(effect, static_cast<short>(selected + 7));
        Append(effect, values[selected]);
    }
    RefreshSessionValueAnimationEvents(host, selected);
    int expectedCallbacks = 0;
    for (int i = 0; i < expectedCount; ++i)
        if (expected[i].vm->callback) ++expectedCallbacks;
    assert(executed == expectedCount && notified == expectedCallbacks);
    assert(created == (selected >= 0 ? 1 : 0));
    assert(host->unknown6788 == cursor && host->auxiliaryVms[0].event == 90);
    if (selected < 0) assert(effect->event == 77);
    else assert(effect->event == values[selected]);
}
}

// Test-only observation boundary for the interpreter and factory. The real
// lookup and actual VM event callbacks are linked and executed in this test.
int __stdcall ExecuteAnimationVm(AnimationVmView *plain)
{
    assert(executed < expectedCount);
    SceneAnimationVmView *vm = reinterpret_cast<SceneAnimationVmView *>(plain);
    assert(vm == expected[executed].vm && vm->event == expected[executed].event);
    ++executed;
    return -1;
}
AnimationVmId __stdcall CreateSceneAnimationVmId(void *file, int script, int layer,
    const CameraVector *position, unsigned int flags)
{
    assert(!created && executed == 4);
    assert(file == host->attachedFile && script == 81 && layer == 23 && !position && !flags);
    ++created;
    return AnimationVmId(effect->id);
}

int main()
{
    TestTransition();
    host = static_cast<SessionHostStorageView *>(calloc(1, sizeof(SessionHostStorageView)));
    effect = static_cast<SceneAnimationVmView *>(calloc(1, sizeof(SceneAnimationVmView)));
    AnimationBindingListsView *lists = static_cast<AnimationBindingListsView *>(calloc(1, sizeof(AnimationBindingListsView)));
    assert(host && effect && lists);
    effect->id = 700;
    host->attachedFile = reinterpret_cast<AnimationDocumentView *>(&host->auxiliaryVms[0]);
    AnimationBindingNodeView node = {reinterpret_cast<AnimationBindingVmView *>(effect), 0};
    lists->first = &node;
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(lists);
    TestRefresh(-1, 2, false);
    TestRefresh(0, 0, false);
    TestRefresh(1, 1, true);
    TestRefresh(2, 2, false);
    free(lists); free(effect); free(host);
    return 0;
}
