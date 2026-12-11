#include "SceneAnimationFactory.hpp"
#include "SceneAnimationVm.hpp"
#include "SceneAnimationRelations.hpp"
#include "TitleAnimationSlotCreation.hpp"

// Retain independent real file, VM, position, layer and publication inputs.
// The native caller/callee register choices are left to LTCG.
extern "C" unsigned int __stdcall SceneAnimationFactoryProbe(int operation,
    void *file, int script, int layer, const CameraVector *position,
    unsigned int flags, SceneAnimationVmView *vm, TitleSceneView *scene)
{
    switch (operation)
    {
    case 0: return CreateSceneAnimationVmId(file, script, layer, position, flags).value;
    case 1: return PublishSceneVmPrimaryBack(vm).value;
    case 2: return PublishSceneVmPrimaryFront(vm).value;
    case 3: return PublishSceneVmSecondaryBack(vm).value;
    case 4: return PublishSceneVmSecondaryFront(vm).value;
    case 5: static_cast<SceneAnimationFileView *>(file)->BindScript(vm, script); break;
    case 6: static_cast<SceneAnimationFileView *>(file)->BindScriptAtPosition(vm, script, position); break;
    case 7: CreateTitleAnimationSlot(scene, script); break;
    case 8: return CreateRelatedSceneAnimationVmId(static_cast<SceneAnimationFileView *>(file), script, vm, flags).value;
    case 9: return CreateInheritedSceneAnimationVmId(static_cast<SceneAnimationFileView *>(file), script, vm).value;
    default: return reinterpret_cast<unsigned int>(AllocateSceneAnimationVm());
    }
    return 0;
}
