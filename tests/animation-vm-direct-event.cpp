#include "AnimationVmDirectEvent.hpp"
#include "AnimationVmOffsetEvent.hpp"
#include "AnimationVmEvents.hpp"
#include <assert.h>
#include <limits.h>
#include <string.h>

namespace
{
AnimationEventVmView *expectedVm;
int expectedEvent;
short expectedPrevious;
int callbackCount;

void __fastcall ObserveEvent(AnimationEventVmView *vm, int event)
{
    assert(vm == expectedVm);
    assert(event == expectedEvent);
    assert(vm->event == expectedPrevious);
    ++callbackCount;
    vm->event = 99;
    vm->callback = 0;
}
}

int main()
{
    AnimationEventVmView vm, child;
    memset(&vm, 0, sizeof(vm));
    memset(&child, 0, sizeof(child));
    AnimationEventNodeView node = {&child, 0};
    vm.related = &node;
    child.event = 17;

    vm.event = 5;
    NotifyAnimationVmDirectEvent(&vm, -1);
    assert(vm.event == -1 && callbackCount == 0);
    assert(child.event == 17);

    const short events[] = {0, 1, -1, 32767, -32768};
    for (unsigned int i = 0; i < sizeof(events) / sizeof(events[0]); ++i)
    {
        expectedVm = &vm;
        expectedEvent = events[i];
        expectedPrevious = vm.event;
        vm.callback = ObserveEvent;
        NotifyAnimationVmDirectEvent(&vm, events[i]);
        assert(vm.event == events[i]);
        assert(vm.callback == 0);
        assert(callbackCount == static_cast<int>(i + 1));
        assert(vm.related == &node && child.event == 17);
    }
    // Offset addition occurs before narrowing and sign extension.
    struct OffsetCase { int selector; short event; };
    const OffsetCase cases[] = {
        {0, 7}, {-7, 0}, {-8, -1}, {32760, 32767},
        {32761, -32768}, {65529, 0}, {65535, 6},
        {INT_MAX, 6}, {INT_MIN, 7}
    };
    int initialCount = callbackCount;
    NotifyAnimationVmOffsetEvent(&vm, -7);
    assert(vm.event == 0 && callbackCount == initialCount);
    for (unsigned int i = 0; i < sizeof(cases) / sizeof(cases[0]); ++i)
    {
        expectedEvent = cases[i].event;
        expectedPrevious = vm.event;
        vm.callback = ObserveEvent;
        NotifyAnimationVmOffsetEvent(&vm, cases[i].selector);
        assert(vm.event == cases[i].event && vm.callback == 0);
        assert(callbackCount == initialCount + static_cast<int>(i + 1));
        assert(vm.related == &node && child.event == 17);
    }
    return 0;
}
