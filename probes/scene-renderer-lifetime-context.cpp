#include "SceneRendererConstruction.hpp"
#include <new>

// Non-runnable diagnostic address-anchor image with real lifetime operations.
extern "C" void *__stdcall SceneRendererLifetimeProbe(void *storage,int operation)
{
    if(operation==0)return new(storage) SceneRendererView;
    static_cast<SceneRendererView *>(storage)->~SceneRendererView();
    return storage;
}
