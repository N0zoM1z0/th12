#include "AnimationVmEvents.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

RenderBatchView *g_RenderBatch;
static AnimationEventVmView parent, first, second, replacement, later, nested;
static AnimationEventNodeView n0, n1, n2, n3;
static int trace[32], traceSize, mode, expectedEvent;
enum { Normal, SuppressInCallback, ReplaceHead, ReplacePayloadAndNext, SuppressInExecute };

static short OriginalEvent(unsigned int id)
{
    return static_cast<short>(id + 10);
}

static void __fastcall EventFixture(AnimationEventVmView *vm, int event)
{
    assert(event == expectedEvent); // Negative SHORT is sign-extended.
    assert(vm->event == OriginalEvent(vm->id)); // Callback precedes the store.
    trace[traceSize++] = 100 + vm->id;
    if (vm == &parent && mode == SuppressInCallback) vm->marker018 = vm;
    if (vm == &parent && mode == ReplaceHead) vm->related = &n1;
    if (vm == &first && mode == ReplacePayloadAndNext)
    {
        n0.vm = &replacement;
        n0.next = &n2;
    }
}

// Explicit service fixture: this is not the original 12544-byte interpreter.
int __stdcall ExecuteAnimationVm(AnimationVmView *opaque)
{
    AnimationEventVmView *vm = reinterpret_cast<AnimationEventVmView *>(opaque);
    if (vm == &replacement)
        assert(vm->event == OriginalEvent(vm->id));
    else
        assert(vm->event == expectedEvent); // Store precedes interpreter call.
    trace[traceSize++] = 200 + vm->id;
    if (vm == &parent && mode == SuppressInExecute) vm->marker018 = vm;
    return 0;
}

static void Reset(int setting, short event)
{
    AnimationEventVmView *vms[] = { &parent, &first, &second, &replacement, &later, &nested };
    for (int i = 0; i < 6; ++i)
    {
        memset(vms[i], 0, sizeof(*vms[i]));
        vms[i]->id = i == 0 ? 77 : i;
        vms[i]->event = OriginalEvent(vms[i]->id);
        vms[i]->callback = EventFixture;
    }
    n0.vm = &first; n0.next = &n1;
    n1.vm = &second; n1.next = 0;
    n2.vm = &later; n2.next = 0;
    n3.vm = &nested; n3.next = 0;
    parent.related = &n0;
    first.related = &n3;
    traceSize = 0;
    mode = setting;
    expectedEvent = event;
}

static void Expect(const int *expected, int count)
{
    assert(traceSize == count);
    for (int i = 0; i < count; ++i) assert(trace[i] == expected[i]);
    assert(nested.event == OriginalEvent(nested.id)); // No recursive propagation.
}

int main()
{
    AnimationBindingListsView *lists = static_cast<AnimationBindingListsView *>(
        calloc(1, sizeof(AnimationBindingListsView)));
    assert(lists != 0);
    AnimationBindingNodeView root = { reinterpret_cast<AnimationBindingVmView *>(&parent), 0 };
    lists->first = &root;
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(lists);
    Reset(Normal, -1234);
    SignalSecondaryAnimationEvent(AnimationVmId(77), -1234);
    const int notified[] = { 177, 101, 102 };
    Expect(notified, 3);
    assert(parent.event == -1234 && first.event == -1234 && second.event == -1234);

    Reset(SuppressInCallback, 5);
    SignalSecondaryAnimationEvent(AnimationVmId(77), 5);
    const int parentOnly[] = { 177 };
    Expect(parentOnly, 1);
    assert(first.event == OriginalEvent(first.id));
    Reset(ReplaceHead, 5);
    SignalSecondaryAnimationEvent(AnimationVmId(77), 5);
    const int changedHead[] = { 177, 102 };
    Expect(changedHead, 2);
    assert(first.event == OriginalEvent(first.id) && second.event == 5);

    Reset(ReplacePayloadAndNext, -2);
    SignalSecondaryAnimationEvent(AnimationVmId(77), -2);
    const int changedNext[] = { 177, 101, 104 };
    Expect(changedNext, 3);
    assert(first.event == -2 && replacement.event == OriginalEvent(replacement.id));
    assert(second.event == OriginalEvent(second.id) && later.event == -2);

    Reset(Normal, -2);
    SignalAndExecuteAnimationEvent(AnimationVmId(77), -2);
    const int executed[] = { 177, 277, 101, 201, 102, 202 };
    Expect(executed, 6);
    Reset(SuppressInExecute, 7);
    SignalAndExecuteAnimationEvent(AnimationVmId(77), 7);
    const int executedParent[] = { 177, 277 };
    Expect(executedParent, 2);
    Reset(ReplacePayloadAndNext, -2);
    SignalAndExecuteAnimationEvent(AnimationVmId(77), -2);
    const int reloadedPayload[] = { 177, 277, 101, 203, 104, 204 };
    Expect(reloadedPayload, 6);
    assert(first.event == -2 && replacement.event == OriginalEvent(replacement.id));

    Reset(Normal, 1);
    parent.callback = first.callback = second.callback = 0;
    SignalAndExecuteAnimationEvent(AnimationVmId(77), 1);
    const int noCallbacks[] = { 277, 201, 202 };
    Expect(noCallbacks, 3);
    Reset(Normal, 1);
    SignalSecondaryAnimationEvent(AnimationVmId(99), 1);
    SignalAndExecuteAnimationEvent(AnimationVmId(0), 1);
    Expect(0, 0);
    free(lists);
    return 0;
}
