#include "SecondaryActorConstruction.hpp"
#include "SecondaryActorPublicationOperands.hpp"
#include "SecondaryScriptValues.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

namespace
{
struct Arguments
{
    SecondaryInstruction instruction;
    SecondaryValue values[40];
};
unsigned int FloatBits(float value)
{ unsigned int result;memcpy(&result,&value,4);return result; }
void FloatCell(SecondaryVm *vm,int offset,float value)
{ memcpy(vm->stack.data+offset,&value,4); }
void IntCell(SecondaryVm *vm,int offset,int value)
{ memcpy(vm->stack.data+offset,&value,4); }
void PushInt(SecondaryVm *vm,int value)
{ IntCell(vm,0,'i');IntCell(vm,4,value);vm->stack.top=8; }
void PushFloat(SecondaryVm *vm,float value)
{ IntCell(vm,0,'f');FloatCell(vm,4,value);vm->stack.top=8; }

struct PublicationOperandCallback : SecondaryGlobalInterface
{
    SecondaryActorConstructionState *state;
    SecondaryActorConstructionView *ownerAfterRead;
    SecondaryVm *vmAfterRead;
    int reads;
    virtual void UnknownSlotZero() { assert(false); }
    virtual int ReadGlobalInt(int reference)
    {
        assert(reference == -23);
        ++reads;
        state->owner = ownerAfterRead;
        ownerAfterRead->current = vmAfterRead;
        return 146;
    }
    virtual int *GlobalIntPointer(int) { assert(false); return 0; }
    virtual float ReadGlobalFloat(int) { assert(false); return 0.0f; }
    virtual float *GlobalFloatPointer(int) { assert(false); return 0; }
};

void CheckPublicationOperands(SecondaryActorConstructionView *actor,
    SecondaryVm *initial, SecondaryVm *replacement)
{
    SecondaryActorConstructionView *otherOwner = static_cast<SecondaryActorConstructionView *>(
        calloc(1, sizeof(SecondaryActorConstructionView)));
    assert(otherOwner);
    Arguments before, after;
    memset(&before, 0, sizeof(before));
    memset(&after, 0, sizeof(after));
    before.instruction.references = 2;
    before.values[1].integer = -23;
    before.values[0].integer = 7;
    after.values[0].integer = 13;
    after.values[1].integer = 19;
    initial->instruction = &before.instruction;
    replacement->instruction = &after.instruction;
    PublicationOperandCallback callback;
    callback.state = &actor->state;
    callback.vmAfterRead = replacement;
    initial->owner = reinterpret_cast<SecondaryManager *>(&callback);
    for (int replaceOwner = 0; replaceOwner != 2; ++replaceOwner)
    {
        actor->state.owner = actor;
        actor->current = initial;
        callback.ownerAfterRead = replaceOwner ? otherOwner : actor;
        callback.reads = 0;
        int script, file;
        ReadPublicationOperands(&actor->state, script, file);
        assert(callback.reads == 1 && script == 146 && file == 13);
        assert(actor->state.owner == callback.ownerAfterRead);
        assert(callback.ownerAfterRead->current == replacement);
    }
    actor->state.owner = actor;
    free(otherOwner);
}
}

int main()
{
    // Prepared layout only. The publication test supplies its own global
    // callback; no game constructor or full dispatcher is invoked.
    SecondaryActorConstructionView *actor=static_cast<SecondaryActorConstructionView *>(calloc(1,0x27b8));
    SecondaryVm *vm=static_cast<SecondaryVm *>(calloc(1,sizeof(*vm)));
    SecondaryVm *other=static_cast<SecondaryVm *>(calloc(1,sizeof(*other)));
    assert(actor && vm && other);
    Arguments input;memset(&input,0,sizeof(input));
    actor->current=vm;actor->state.owner=actor;vm->owner=actor;vm->instruction=&input.instruction;
    SecondaryActorConstructionState *state=&actor->state;
    input.values[3].integer=-73;
    assert(state->ReadIntArgument(3)==-73);
    input.values[2].real=-2.75f;
    assert(state->ReadFloatArgument(2)==-2.75f);
    assert(!state->IntDestination() && !state->FloatDestination(2));
    assert(state->ResolveIntArgument(3,-1)==-1);
    assert(FloatBits(state->ResolveFloatArgument(2,-0.0f))==0x80000000);
    assert(vm->stack.top==0);

    vm->stack.frame=16;
    input.instruction.references=1;
    input.values[0].integer=20;IntCell(vm,36,0x12345678);
    assert(state->ReadIntArgument(0)==0x12345678);
    assert(reinterpret_cast<unsigned char *>(state->IntDestination())==reinterpret_cast<unsigned char *>(vm)+8+36);
    *state->IntDestination()=-81;
    assert(state->ReadIntArgument(0)==-81);
    input.instruction.references=1<<2;
    input.values[2].real=28.75f;FloatCell(vm,44,5.25f);
    assert(state->ReadFloatArgument(2)==5.25f);
    assert(reinterpret_cast<unsigned char *>(state->FloatDestination(2))==reinterpret_cast<unsigned char *>(vm)+8+44);
    *state->FloatDestination(2)=-7.75f;
    assert(state->ResolveFloatArgument(2,28.75f)==-7.75f);
    input.instruction.references=1<<3;IntCell(vm,40,-701);
    assert(state->ResolveIntArgument(3,24)==-701);

    // The native i386 shift masks CL. Argument 32 tests bit zero and reads its
    // own payload cell; it does not accidentally read argument zero's payload.
    input.instruction.references=1;input.values[32].integer=24;
    assert(state->ReadIntArgument(32)==-701);
    assert(state->ResolveIntArgument(32,24)==-701);
    input.instruction.references=0;
    assert(state->ReadIntArgument(32)==24);

    input.instruction.references=1<<3;input.values[3].integer=-1;
    PushFloat(vm,-3.75f);
    assert(state->ReadIntArgument(3)==-3 && vm->stack.top==0);
    PushFloat(vm,9.75f);
    assert(state->ResolveIntArgument(3,-1)==9 && vm->stack.top==0);
    vm->stack.top=0;
    assert(state->ReadIntArgument(3)==3 && vm->stack.top==0);
    assert(state->ResolveIntArgument(3,-1)==-1 && vm->stack.top==0);
    input.values[3].real=-1.0f;
    PushInt(vm,-6);
    assert(state->ReadFloatArgument(3)==-6.0f && vm->stack.top==0);
    PushInt(vm,19);
    assert(state->ResolveFloatArgument(3,-1.0f)==19.0f && vm->stack.top==0);
    vm->stack.top=0;
    assert(FloatBits(state->ReadFloatArgument(3))==3 && vm->stack.top==0);
    assert(state->ResolveFloatArgument(3,-1.0f)==-1.0f && vm->stack.top==0);

    Arguments replacement;memset(&replacement,0,sizeof(replacement));replacement.values[3].integer=214;
    other->instruction=&replacement.instruction;other->owner=actor;actor->current=other;
    assert(state->ReadIntArgument(3)==214);
    actor->current=vm;input.instruction.references=0;input.values[3].integer=-73;
    assert(state->ReadIntArgument(3)==-73);
    CheckPublicationOperands(actor, vm, other);
    free(other);free(vm);free(actor);
    return 0;
}
