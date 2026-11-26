#include "SceneRendererConstruction.hpp"
#include <new>

// Non-runnable address-anchor image. The placement address is a real input.
extern "C" SceneRendererView *__stdcall SceneRendererConstructionProbe(void *storage)
{
    return new(storage) SceneRendererView;
}
