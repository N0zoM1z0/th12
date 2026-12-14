#include "SecondaryScriptCore.hpp"
#include <assert.h>
#include <string.h>

static void StackExamples()
{
    SecondaryStack stack;
    memset(&stack, 0, sizeof(stack));
    SecondaryValue input, output;
    input.integer = -17;
    output.bits = 0x12345678;
    assert(PopSecondaryValue(&stack, 'i', &output) == -1);
    assert(stack.top == 0 && output.bits == 0x12345678);

    assert(PushSecondaryValue(&stack, 'i', &input) == 0);
    assert(stack.top == 8 && stack.data[0] == 'i');
    assert(PopSecondaryValue(&stack, 'f', &output) == 0);
    assert(stack.top == 0 && output.real == -17.0f);

    input.real = -3.75f;
    assert(PushSecondaryValue(&stack, 'f', &input) == 0);
    assert(PopSecondaryValue(&stack, 'i', &output) == 0);
    assert(output.integer == -3 && stack.top == 0);

    input.bits = 0xDEADBEEF;
    assert(PushSecondaryValue(&stack, 'x', &input) == 0);
    assert(PopSecondaryValue(&stack, 'i', &output) == 0);
    assert(output.bits == input.bits && stack.top == 0);
    assert(PushSecondaryValue(&stack, 0, &input) == 0);
    assert(stack.top == 4);
    assert(PopSecondaryValue(&stack, 0, &output) == 0);
    assert(output.bits == input.bits && stack.top == 0);

    // A dynamic typed push stores its tag and advances top before reading
    // the source word. The source can be a live word in the same stack.
    stack.top = 0;
    memset(stack.data, 0xa5, 8);
    assert(PushSecondaryValue(&stack, 'i', stack.data) == 0);
    assert(stack.top == 8 && stack.data[0] == 'i');
    assert(PopSecondaryValue(&stack, 'i', &output) == 0);
    assert(output.bits == 0xa5a5a569u && stack.top == 0);
    assert(PushSecondaryValue(&stack, 'i', &stack.top) == 0);
    assert(PopSecondaryValue(&stack, 'i', &output) == 0);
    assert(output.integer == 4 && stack.top == 0);

    stack.top = 4088;
    assert(PushSecondaryValue(&stack, 'i', &input) == 0);
    assert(stack.top == 4096);
    assert(PopSecondaryValue(&stack, 'i', &output) == 0);
    assert(stack.top == 4088 && output.bits == input.bits);
    assert(PushSecondaryValue(&stack, 0, &input) == 0);
    assert(stack.top == 4092);
    unsigned char before[sizeof(stack)];
    memcpy(before, &stack, sizeof(stack));
    assert(PushSecondaryValue(&stack, 'f', &input) == -1);
    assert(memcmp(before, &stack, sizeof(stack)) == 0);

    stack.top = 0;
    stack.frame = 64;
    assert(BeginSecondaryStackFrame(&stack, 12) == 0);
    assert(stack.top == 16 && stack.frame == 0);
    assert(EndSecondaryStackFrame(&stack) == 0);
    assert(stack.top == 0 && stack.frame == 64);
    stack.top = 4092;
    assert(BeginSecondaryStackFrame(&stack, 0) == 0);
    assert(stack.top == 4092 && stack.frame == 4092);
}

static void ThreadExamples()
{
    SecondaryManager manager;
    const void *vtable = *reinterpret_cast<const void **>(&manager);
    memset(&manager, 0xA5, sizeof(manager));
    *reinterpret_cast<const void **>(&manager) = vtable;
    manager.program = 0;
    manager.main.flags = 0x12345679;
    manager.main.stack.top = 32;
    manager.main.stack.frame = 16;
    manager.main.difficulty = 7;
    ResetSecondaryMainThread(&manager);
    assert(manager.main.flags == 0x12345678);
    assert(manager.main.time == 0.0f && manager.main.instruction == 0);
    assert(manager.main.owner == &manager && manager.main.id == -1);
    assert(manager.main.unknown1018 == 0);
    assert(manager.current == &manager.main && manager.threads.vm == &manager.main);
    assert(manager.threads.next == 0 && manager.threads.previous == 0);
    assert(manager.main.stack.top == 32 && manager.main.stack.frame == 16);
    assert(manager.main.difficulty == 7);
    assert(manager.main.stack.data[0] == 0xA5);
    assert(*reinterpret_cast<const void **>(&manager) == vtable && manager.program == 0);

    SecondaryThread *first = new SecondaryThread;
    SecondaryThread *second = new SecondaryThread;
    first->vm = new SecondaryVm;
    second->vm = new SecondaryVm;
    first->vm->id = 23;
    second->vm->id = 41;
    first->vm->instruction = reinterpret_cast<SecondaryInstruction *>(&manager);
    second->vm->instruction = first->vm->instruction;
    first->next = second;
    first->previous = &manager.threads;
    second->next = 0;
    second->previous = first;
    manager.threads.next = first;
    assert(FindSecondaryThread(&manager, -1) == &manager.threads);
    assert(FindSecondaryThread(&manager, 41) == second);
    StopSecondaryThreads(&manager);
    assert(first->vm->instruction == 0 && second->vm->instruction == 0);
    ReleaseSecondaryAuxiliaryThreads(&manager);
    // Release leaves the root links untouched; reset is the required next step.
    assert(manager.threads.next == first);
    ResetSecondaryMainThread(&manager);
    assert(manager.threads.next == 0 && manager.threads.vm == &manager.main);
    ReleaseSecondaryAuxiliaryThreads(&manager);
}

int main()
{
    StackExamples();
    ThreadExamples();
    return 0;
}
