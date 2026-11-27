#include "SecondaryActorServices.hpp"
#include "SceneAnimationVm.hpp"

void __stdcall RebindSecondaryAnimation(const unsigned int *id, int script)
{
    AnimationVmView *vm = FindAnimationVmById(g_RenderBatch, AnimationVmId(*id));
    if (vm)
    {
        SceneAnimationVmView *self = reinterpret_cast<SceneAnimationVmView *>(vm);
        static_cast<SceneAnimationFileView *>(self->file)->RebindScript(self, script);
    }
}
