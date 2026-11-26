#include "SceneAnimationVm.hpp"
#include "SceneAnimationFactory.hpp"

SceneAnimationVmView *__cdecl AllocateSceneAnimationVm()
{
    SceneVmPoolView *pool = reinterpret_cast<SceneVmPoolView *>(g_RenderBatch);
    int index = pool->cursor;
    SceneAnimationVmView *vm = &pool->vms[index];
    if (pool->used[index])
    {
        pool->cursor = (index + 1) % 4096;
        index = pool->cursor;
        vm = &pool->vms[index];
        if (pool->used[index])
        {
            vm = new SceneAnimationVmView;
            vm->Reset();
        }
        else
        {
            vm->Reset();
            pool->used[pool->cursor] = 1;
        }
    }
    else pool->used[index] = 1;
    pool->cursor = (pool->cursor + 1) % 4096;
    return vm;
}
