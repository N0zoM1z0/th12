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
    // Tags are byte-addressed, but value cells use the advancing word index.
    unsigned int wordOffset = static_cast<unsigned int>(Add(offset, 4));
    // VC9 i386 uses the native hardware-masked shift count for the reference bit.
    for (int i = Add(skip, 1); i < caller->instruction->arguments;
        i = Add(i, 1), offset = Add(offset, 8), wordOffset += 8, ++output)
    {
        unsigned char *payload = Payload(caller->instruction);
        char sourceType = payload[offset];
        int result;
        if (sourceType == 'f' || sourceType == 'g')
        {
            float value = reinterpret_cast<SecondaryValue *>(payload)[wordOffset >> 2].real;
            float resolved = ((static_cast<unsigned int>(caller->instruction->references) >> i) & 1u) ? ReadSecondaryFloatReference(caller, value) : value;
            if (Payload(caller->instruction)[offset + 1] == 'f')
            {
                *reinterpret_cast<float *>(output) = resolved;
                continue;
            }
            result = static_cast<int>(resolved);
        }
        else
        {
            int value = reinterpret_cast<SecondaryValue *>(payload)[wordOffset >> 2].integer;
            int resolved = ((static_cast<unsigned int>(caller->instruction->references) >> i) & 1u) ? ReadSecondaryIntReference(caller, value) : value;
            if (Payload(caller->instruction)[offset + 1] == 'f')
            {
                *reinterpret_cast<float *>(output) = static_cast<float>(resolved);
                continue;
            }
            result = resolved;
        }
        // Both integer destinations join the same raw-word publication.
        *output = static_cast<unsigned int>(result);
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
    // Capture the live return word and slot only after the final capacity check.
    // Both fresh and existing frames publish the last metadata word here.
    SecondaryInstruction *word;
    unsigned char *slot;
    if (savedTop)
    {
        PushRawWord(&self->stack, &caller->time);
        if (Add(self->stack.top, 4) >= 4096) goto Lookup;
        word = caller->instruction;
        slot = self->stack.data + self->stack.top;
    }
    else
    {
        PushRaw(&self->stack, 0);
        if (Add(self->stack.top, 4) >= 4096) goto Lookup;
        word = 0;
        slot = self->stack.data + self->stack.top;
    }
    memcpy(slot, &word, sizeof(word));
    self->stack.top = Add(self->stack.top, 4);
Lookup:
    SecondaryManager *owner = caller->owner;
    SecondaryVm *previous = owner->current;
    owner->current = self;
    // Capture the lookup owner again after publishing the destination.
    owner = caller->owner;
    SecondaryInstruction *instruction = FindSecondarySubroutine(owner->program,
        reinterpret_cast<const char *>(Payload(caller->instruction) + 4));
    owner->current->instruction = instruction;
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
