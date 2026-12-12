#include "SessionReferenceActive.hpp"
#include "SessionReferencesDrawing.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmEvents.hpp"
extern "C" int __stdcall SessionReferenceActiveProbe(int operation,
    SessionReferencesLifetimePrefixView *self, SceneAnimationFileView *file,
    SceneAnimationVmView *vm, int script, unsigned int id, short event,
    RenderBatchView *renderer, int layer, const CameraVector *position, unsigned int flags)
{
    switch(operation)
    {
    case 0: return UpdateSessionReferences(self);
    case 1: return UpdateReferenceActiveState(self);
    case 2: BeginReferenceDefeatState(self); break;
    case 3: file->BindScript(vm, script); break;
    case 4: return CreateSceneAnimationVmId(file,script,layer,position,flags).value;
    case 5: return FindAnimationVmById(renderer,AnimationVmId(id))!=0;
    default: SignalSecondaryAnimationEvent(AnimationVmId(id),event); break;
    }
    return 0;
}
