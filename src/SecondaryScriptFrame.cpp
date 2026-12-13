#include "SecondaryScriptCalls.hpp"

namespace
{
__forceinline unsigned char *Payload(SecondaryInstruction *instruction)
{ return reinterpret_cast<unsigned char *>(instruction) + sizeof(*instruction); }
__forceinline int Add(int first, int second)
{ return static_cast<int>(static_cast<unsigned int>(first) + second); }
__forceinline void PushRaw(SecondaryStack *stack, unsigned int value)
{
    if (Add(stack->top, 4) < 4096)
    {
        *reinterpret_cast<unsigned int *>(stack->data + stack->top) = value;
        stack->top = Add(stack->top, 4);
    }
}
__forceinline void PushRawWord(SecondaryStack *stack, const void *word)
{
    if (Add(stack->top, 4) < 4096)
    {
        memcpy(stack->data + stack->top, word, sizeof(unsigned int));
        stack->top = Add(stack->top, 4);
    }
}
__forceinline void PopRaw(SecondaryStack *stack, unsigned int *value)
{
    if (stack->top - 4 >= 0)
    {
        stack->top -= 4;
        *value = *reinterpret_cast<unsigned int *>(stack->data + stack->top);
    }
}
}

int __stdcall EnterSecondaryScriptFrame(SecondaryVm *self, SecondaryVm *caller, int skip)
{
    int savedTop = self->stack.top;
    int offset = Add(*reinterpret_cast<int *>(Payload(caller->instruction)),
        Add(4, static_cast<int>(static_cast<unsigned int>(skip) * 4u)));
    unsigned int savedFrame = 0;
    int destination = Add(savedTop, 12);
    if (!savedTop)
    {
        PushRaw(&self->stack, 0);
        destination = 16;
    }
    unsigned int *output = reinterpret_cast<unsigned int *>(self->stack.data + destination);
    for (int i = Add(skip, 1); i < caller->instruction->arguments;
        i = Add(i, 1), offset = Add(offset, 8), ++output)
    {
        unsigned char *payload = Payload(caller->instruction);
        char sourceType = payload[offset];
        SecondaryValue value = *reinterpret_cast<SecondaryValue *>(payload + (Add(offset, 4) & ~3));
        if (sourceType == 'f' || sourceType == 'g')
        {
            if (caller->instruction->references & (1u << i))
                value.real = ReadSecondaryFloatReference(caller, value.real);
            if (Payload(caller->instruction)[offset + 1] == 'f')
                *reinterpret_cast<float *>(output) = value.real;
            else
                *reinterpret_cast<int *>(output) = static_cast<int>(value.real);
        }
        else
        {
            if (caller->instruction->references & (1u << i))
                value.integer = ReadSecondaryIntReference(caller, value.integer);
            if (Payload(caller->instruction)[offset + 1] == 'f')
                *reinterpret_cast<float *>(output) = static_cast<float>(value.integer);
            else
                *output = value.bits;
        }
    }
    int previousTop = self->stack.top;
    if (savedTop)
    {
        PopRaw(&self->stack, &savedFrame);
        self->stack.top = savedTop;
        *reinterpret_cast<unsigned int *>(self->stack.data + savedTop - 4) = savedFrame;
    }
    else
        self->stack.top = 4;
    PushRaw(&self->stack, static_cast<unsigned int>(previousTop));
    if (savedTop)
    {
        // Frame metadata takes the live words only after each capacity check.
        PushRawWord(&self->stack, &caller->time);
        PushRawWord(&self->stack, &caller->instruction);
    }
    else
    {
        PushRaw(&self->stack, 0);
        PushRaw(&self->stack, 0);
    }
    SecondaryManager *owner = caller->owner;
    SecondaryVm *previous = owner->current;
    owner->current = self;
    owner->current->instruction = FindSecondarySubroutine(owner->program,
        reinterpret_cast<const char *>(Payload(caller->instruction) + 4));
    owner->current->time = 0.0f;
    if (!owner->current->instruction)
    {
        TraceSecondaryScript(Payload(caller->instruction) + 4);
        caller->instruction = 0;
        return -1;
    }
    caller->owner->current = previous;
    return 0;
}
