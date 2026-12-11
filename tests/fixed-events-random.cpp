#include "AnimationVmFixedEvents.hpp"
#include "RandomFourSteps.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <string.h>

MainRuntimeView g_MainRuntime = {0};

namespace
{
AnimationEventVmView *expectedVm;
int expectedEvent, oldEvent, calls;
void __fastcall ObserveEvent(AnimationEventVmView *vm, int event)
{
    assert(vm == expectedVm && event == expectedEvent);
    assert(vm->event == oldEvent);
    ++calls;
    vm->event = -99;
    vm->callback = 0;
}
void CheckEvent(int event, bool callback)
{
    AnimationEventVmView vm, child, expected;
    memset(&vm, 0x5a, sizeof(vm));
    memset(&child, 0x6b, sizeof(child));
    AnimationEventNodeView node = { &child, 0 };
    vm.related = &node;
    vm.marker018 = 0;
    vm.event = -12;
    vm.callback = callback ? ObserveEvent : 0;
    expected = vm;
    expected.event = static_cast<short>(event);
    if (callback) expected.callback = 0;
    expectedVm = &vm;
    expectedEvent = event;
    oldEvent = vm.event;
    calls = 0;
    if (event == 2) NotifyAnimationVmEvent2(&vm);
    else NotifyAnimationVmEvent3(&vm);
    assert(calls == (callback ? 1 : 0));
    assert(!memcmp(&vm, &expected, sizeof(vm)));
    assert(child.event == 0x6b6b && node.vm == &child && node.next == 0);
}
unsigned short NextSeed(unsigned short seed)
{
    unsigned int v = ((seed ^ 0x9630u) - 0x6553u) & 0xffffu;
    return static_cast<unsigned short>((v << 2) | (v >> 14));
}
void CheckRandom(unsigned short seed, unsigned int count)
{
    RandomStateView state = {seed, 0x1234, count};
    unsigned short a = NextSeed(seed), b = NextSeed(a);
    unsigned short c = NextSeed(b), d = NextSeed(c);
    unsigned int value = RandomFourSteps(&state);
    assert(value == (static_cast<unsigned int>(b) << 16 | a));
    assert(state.seed == d && state.calls == count + 4u);
    assert(state.unknown02 == 0x1234);
    assert(g_MainRuntime.criticalDepth[10] == 0);
}
}

int main()
{
    CheckEvent(2, false); CheckEvent(2, true);
    CheckEvent(3, false); CheckEvent(3, true);
    CheckRandom(0, 0); CheckRandom(0xffff, 0xfffffffeu);
    CheckRandom(0x9630, 100);
    InitializeCriticalSection(&g_MainRuntime.criticalSections[10]);
    g_MainRuntime.flags = 0x8000;
    CheckRandom(0x1234, 13); CheckRandom(0xabcd, 42);
    assert(g_MainRuntime.criticalDepth[10] == 0);
    DeleteCriticalSection(&g_MainRuntime.criticalSections[10]);
    g_MainRuntime.flags = 0;
    return 0;
}
