#pragma once
#include "SecondaryItemFactory.hpp"
#include "SceneAnimationFactory.hpp"
#include "MainRuntime.hpp"

namespace
{
struct AreaEffectOwnerView
{
    unsigned char unknown000[0x488];
    SceneAnimationFileView *file;
};
__forceinline void EmitAreaItem(const CameraVector &at)
{
    CreateSecondaryItem(9, &at, -1.5707963705062866f, 0.6000000238418579f);
}

// The native area owners inline these operations. Preserve the real allocation,
// binding and publication providers, and reread the lock flag after callbacks.
__forceinline void EmitAreaEffect(const CameraVector &at, int script)
{
    SceneAnimationFileView *file = static_cast<AreaEffectOwnerView *>(g_SessionOwner44f4)->file;
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[9]);
        ++g_MainRuntime.criticalDepth[9];
    }
    ++file->unknown130;
    SceneAnimationVmView *vm = AllocateSceneAnimationVm();
    vm->flags2 |= 1;
    vm->layer = 23;
    vm->offset.x = at.x + 32.0 + 192.0;
    vm->offset.y = at.y + 16.0;
    vm->offset.z = at.z;
    file->BindScript(vm, script);
    PublishSceneVmPrimaryBack(vm);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[9]);
        --g_MainRuntime.criticalDepth[9];
    }
}

}
