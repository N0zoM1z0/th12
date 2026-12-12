#include "SecondaryActorConstruction.hpp"
#include "SecondaryScriptValues.hpp"

int SecondaryActorConstructionState::ReadIntArgument(int index)
{
    // Keep the independent live owner and current-VM reads at the call boundary.
    SecondaryActorConstructionView *volatile &liveOwner=owner;
    SecondaryActorConstructionView *manager=liveOwner;
    SecondaryVm *volatile &current=manager->current;
    return ReadSecondaryIntArgument(current,index);
}

int *SecondaryActorConstructionState::IntDestination()
{
    SecondaryVm *current=owner->current;
    if(current->instruction->references&1)
    {
        int reference=*reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(current->instruction)+16);
        if(reference>=0)
        {
            SecondaryStack *stack=&current->stack;
            unsigned int offset=static_cast<unsigned int>(stack->frame)+static_cast<unsigned int>(reference);
            return reinterpret_cast<int *>(stack->data+offset);
        }
        return reinterpret_cast<SecondaryGlobalInterface *>(current->owner)->GlobalIntPointer(reference);
    }
    return NULL;
}

float SecondaryActorConstructionState::ReadFloatArgument(int index)
{
    SecondaryActorConstructionView *volatile &liveOwner=owner;
    SecondaryActorConstructionView *manager=liveOwner;
    SecondaryVm *volatile &current=manager->current;
    return ReadSecondaryFloatArgument(current,index);
}

float *SecondaryActorConstructionState::FloatDestination(int index)
{
    SecondaryActorConstructionView *volatile &liveOwner=owner;
    SecondaryActorConstructionView *manager=liveOwner;
    SecondaryVm *volatile &current=manager->current;
    return SecondaryFloatDestination(current,index);
}

int SecondaryActorConstructionState::ResolveIntArgument(int index,int value)
{
    SecondaryVm *current=owner->current;
    // The pinned VC9 i386 shift retains the hardware-masked count, as in the
    // existing generic argument owners. The instruction mask itself is 16 bits.
    if(current->instruction->references&(1u<<index))
        return ReadSecondaryIntReference(current,value);
    return value;
}

float SecondaryActorConstructionState::ResolveFloatArgument(int index,float value)
{
    SecondaryVm *current=owner->current;
    float result=(current->instruction->references&(1u<<index)) ?
        ReadSecondaryFloatReference(current,value) : value;
    return result;
}
