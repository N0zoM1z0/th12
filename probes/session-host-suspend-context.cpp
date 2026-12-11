#include "SessionHostLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmEvents.hpp"

void __cdecl SuspendScriptViewerHost();
extern "C" int __stdcall SessionHostSuspendProbe(int operation, SceneAnimationFileView *file,
    SceneAnimationVmView *vm, int script, int layer, const CameraVector *position, unsigned int flags,
    unsigned int id, short event)
{
    switch (operation)
    {
    case 0: SuspendScriptViewerHost(); return 0;
    case 1: file->BindScript(vm, script); return 0;
    case 2: return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    case 3: return ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm));
    case 4: return PublishSceneVmPrimaryBack(vm).value;
    default: SignalSecondaryAnimationEvent(AnimationVmId(id), event); return 0;
    }
}
