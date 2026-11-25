#include "SecondaryActorConstruction.hpp"
#include <new>

// Independent real storage/name inputs retain the actual constructor caller.
// This address-anchor diagnostic image is never executed.
extern "C" void *__stdcall SecondaryActorConstructionProbe(int kind, void *storage, const char *name)
{
    if (kind == 0) return new (storage) SecondaryActorConstructionView(name);
    return new (storage) SecondaryActorConstructionState;
}
