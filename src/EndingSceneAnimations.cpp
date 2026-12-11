#include "EndingSceneCreation.hpp"
#include "SceneAnimationVm.hpp"
#include "SceneAnimationFactory.hpp"
#include "RuntimeSurfaceCapture.hpp"
#include "MainRuntime.hpp"
#include <string.h>

namespace
{
__forceinline SceneAnimationVmView *FindEndingVm(SceneVmRegistryView *renderer, unsigned int &id)
{
    if (id)
    {
        for (SceneVmNodeView *node = renderer->first; node; node = node->next)
            if (node->vm->id == id) return node->vm;
        for (SceneVmNodeView *node = renderer->second; node; node = node->next)
            if (node->vm->id == id) return node->vm;
    }
    id = 0;
    return 0;
}
__forceinline void InitializeEndingTimer(EndingSceneTimer &timer)
{
    if (!(timer.flags & 1))
    {
        timer.fraction = 0.0f;
        timer.current = 0;
        timer.previous = -999999;
        timer.scale = &g_AnimationTimeScale;
        timer.flags |= 1;
    }
    timer.fraction = 0.0f;
    timer.current = 0;
    timer.previous = -1;
}
}

EndingSceneAnimationsView::EndingSceneAnimationsView(unsigned char *script)
{
    memset(this, 0, sizeof(*this));
    for (unsigned int i = 0; i < 5; ++i)
    {
        ids[i] = CreateSceneAnimationVmId(reinterpret_cast<RuntimeSurfaceCaptureView *>(&g_MainRuntime)->animation,
            i + 0x44, 23, 0, 0).value;
        SceneVmRegistryView *renderer = reinterpret_cast<SceneVmRegistryView *>(g_RenderBatch);
        SceneAnimationVmView *vm = FindEndingVm(renderer, ids[i]);
        vm->unknown498[4] = 16;
        vm = FindEndingVm(renderer, ids[i]);
        vm->unknown498[5] = 16;
        vm = FindEndingVm(renderer, ids[i]);
        vm->flags2 |= 8;
    }
    instruction = script;
    InitializeEndingTimer(time);
    InitializeEndingTimer(scriptTime);
    InitializeEndingTimer(waitTime);
    stateFlags |= 1;
    textColor = 0xffffff;
}
