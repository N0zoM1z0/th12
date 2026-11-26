#include "SecondaryActorLifetime.hpp"
#include <new>

// Real independent object/storage inputs. This diagnostic image is not run.
extern "C" void *__stdcall SecondaryActorLifetimeProbe(int kind,
    SecondaryActorConstructionView *actor, VmBindingBlockView *block,
    void *storage, const char *name)
{
    switch (kind)
    {
    // Native detach is called only by actor destruction; that body is called
    // only by its scalar deleting wrapper. Preserve those actual boundaries.
    case 0: delete actor; break;
    case 1: block->~VmBindingBlockView(); break;
    case 2: return new (storage) SecondaryActorConstructionView(name);
    }
    return 0;
}
