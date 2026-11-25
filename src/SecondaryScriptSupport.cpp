#include "SecondaryScriptCore.hpp"
#include <string.h>

namespace
{
__forceinline int Add(int left, int right)
{
    return static_cast<int>(static_cast<unsigned int>(left) + right);
}
__forceinline void PushRaw(SecondaryStack *stack, unsigned int value)
{
    if (Add(stack->top, 4) < 4096)
    {
        *reinterpret_cast<unsigned int *>(stack->data + stack->top) = value;
        stack->top = Add(stack->top, 4);
    }
}
}

SecondaryThread *__stdcall FindSecondaryThread(SecondaryManager *self, int id)
{
    for (SecondaryThread *node = &self->threads; node; node = node->next)
        if (node->vm->id == id) return node;
    return 0;
}

void __stdcall StopSecondaryThreads(SecondaryManager *self)
{
    SecondaryThread *node = self->threads.next;
    while (node)
    {
        SecondaryThread *next = node->next;
        node->vm->instruction = 0;
        node = next;
    }
}

SecondaryInstruction *__stdcall FindSecondarySubroutine(SecondaryProgramView *self,
    const char *name)
{
    int low = 0, high = self->subroutineCount - 1;
    while (low <= high)
    {
        int middle = (high - low) / 2 + low;
        int order = strcmp(name, self->subroutines[middle].name);
        if (!order)
            return reinterpret_cast<SecondaryInstruction *>(self->subroutines[middle].body + 16);
        if (order < 0) high = middle - 1;
        else low = middle + 1;
    }
    return 0;
}

int __stdcall BeginSecondaryStackFrame(SecondaryStack *self, int bytes)
{
    int previous = self->top;
    int top = Add(previous, bytes);
    if (top >= 4096) return -1;
    self->top = top;
    PushRaw(self, self->frame);
    self->frame = previous;
    return 0;
}

int __stdcall EndSecondaryStackFrame(SecondaryStack *self)
{
    int previous = self->frame;
    if (self->top - 4 >= 0)
    {
        self->top -= 4;
        self->frame = *reinterpret_cast<int *>(self->data + self->top);
    }
    self->top = previous;
    return 0;
}
