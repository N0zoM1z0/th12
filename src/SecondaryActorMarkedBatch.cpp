#include "SecondaryActorMarkedBatch.hpp"
#include "SecondaryActorGlobals.hpp"
#include "SecondaryMasterLifecycle.hpp"

namespace
{
__forceinline SecondaryActorConstructionState &State(SecondaryMasterActorNodeView *node)
{
    return reinterpret_cast<SecondaryActorConstructionView *>(node->actor)->state;
}
}

int __cdecl SubtractMarkedSecondaryActorCounters()
{
    SecondaryMasterActorNodeView *node = g_SecondaryMaster->first;
    while (node)
    {
        SecondaryActorConstructionState &state = State(node);
        SecondaryMasterActorNodeView *next = node->next;
        if (state.flags & 0x400)
        {
            SecondaryCounterView &counter = state.counter;
            if (counter.flags & 1)
            {
                int baseline = counter.baseline;
                counter.scaled = static_cast<int>(static_cast<unsigned int>(counter.scaled) - 99999u);
                int difference = static_cast<int>(static_cast<unsigned int>(counter.scaled) -
                    static_cast<unsigned int>(baseline) * 7u);
                counter.value = static_cast<int>(static_cast<unsigned int>(difference / 7) + baseline);
            }
            else
                counter.value = static_cast<int>(static_cast<unsigned int>(counter.value) - 99999u);
        }
        node = next;
    }
    return 0;
}

int __cdecl RequestMarkedSecondaryActorState()
{
    SecondaryMasterActorNodeView *node = g_SecondaryMaster->first;
    while (node)
    {
        SecondaryMasterActorNodeView *next = node->next;
        SecondaryActorConstructionState &state = State(node);
        if (state.flags & 0x400)
            reinterpret_cast<SecondaryActorVariables *>(state.unknown23c)->integers[1] = 1;
        node = next;
    }
    return 0;
}

int __cdecl TransitionMarkedSecondaryActors()
{
    SecondaryMasterActorNodeView *node = g_SecondaryMaster->first;
    while (node)
    {
        SecondaryMasterActorNodeView *next = node->next;
        SecondaryActorConstructionState &state = State(node);
        unsigned int flags = state.flags;
        if (flags & 0x400)
            state.flags = (flags & ~0x400u) | 0x100u;
        node = next;
    }
    return 0;
}
