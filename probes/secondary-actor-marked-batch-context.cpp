#include "SecondaryActorMarkedBatch.hpp"

extern "C" int __stdcall SecondaryActorMarkedBatchProbe(int operation)
{
    switch (operation)
    {
    case 0: return SubtractMarkedSecondaryActorCounters();
    case 1: return RequestMarkedSecondaryActorState();
    default: return TransitionMarkedSecondaryActors();
    }
}
