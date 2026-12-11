#include "SecondaryItemEndingTransition.hpp"

// The real pool update calls the transition with an existing indexed item.
extern "C" int __stdcall SecondaryItemEndingTransitionProbe(SecondaryItemPoolView *pool, int index)
{
    return TrySecondaryItemEndingTransition(&pool->records[index]);
}
