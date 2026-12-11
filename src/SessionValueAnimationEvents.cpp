#include "SessionValueAnimationEvents.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SessionValueQueue.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmEvents.hpp"

namespace
{
__forceinline SessionValueQueueView &Values()
{
    return *reinterpret_cast<SessionValueQueueView *>(reinterpret_cast<unsigned char *>(&g_SessionSettings) + 0xc);
}
__forceinline void NotifyAndExecute(SceneAnimationVmView *vm, short event)
{
    vm->Notify(event);
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm));
}
}

void __stdcall RefreshSessionValueAnimationEvents(SessionHostStorageView *self, int selected)
{
    int index = static_cast<int>(self->unknown6788 + 1u);
    SceneAnimationVmView *vm = &self->auxiliaryVms[index];
    NotifyAndExecute(vm, static_cast<short>(Values().values[0] + 10));
    if (selected == 0)
        NotifyAndExecute(vm, 17);
    if (++index >= 4) index = 1;
    vm = &self->auxiliaryVms[index];
    NotifyAndExecute(vm, static_cast<short>(Values().values[1] + 10));
    if (selected == 1)
        NotifyAndExecute(vm, 17);
    if (++index >= 4) index = 1;
    vm = &self->auxiliaryVms[index];
    NotifyAndExecute(vm, static_cast<short>(Values().values[2] + 10));
    if (selected == 2)
        NotifyAndExecute(vm, 17);
    else if (selected < 0)
        return;

    AnimationVmId id = CreateSceneAnimationVmId(self->attachedFile, 81, 23, 0, 0);
    vm = reinterpret_cast<SceneAnimationVmView *>(FindAnimationVmById(g_RenderBatch, id));
    NotifyAndExecute(vm, static_cast<short>(selected + 7));
    NotifyAndExecute(vm, static_cast<short>(Values().values[selected] + 10));
}
