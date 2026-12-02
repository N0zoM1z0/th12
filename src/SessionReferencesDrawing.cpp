#include "SessionReferencesDrawing.hpp"
#include "StageSceneDrawing.hpp"

int DrawSessionReferences(SessionReferencesLifetimePrefixView *self)
{
    if (self->state!=2)
    {
        RenderBatchView *renderer=g_RenderBatch;
        SceneAnimationVmView &vm=self->primaryVm;
        vm.offset.x=static_cast<float>((self->position.x+32.0)+192.0);
        vm.offset.y=static_cast<float>(self->position.y+16.0);
        vm.offset.z=self->position.z;
        DrawSceneAnimationVm(renderer,&vm);
    }
    return 1;
}

int __fastcall SessionReferencesDrawCallback(void *context)
{
    return DrawSessionReferences(static_cast<SessionReferencesLifetimePrefixView *>(context));
}
