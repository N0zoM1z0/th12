#include "StageSceneControl.hpp"
#include "StageSceneObjects.hpp"
#include "StageTimerFrame.hpp"
#include "SceneTransitionCreation.hpp"

void __cdecl ActivateStageSceneStorage()
{
    StageSceneStorageView *self=reinterpret_cast<StageSceneStorageView *>(g_StagePrimary);
    self->updateChain->flags|=2;
    self->drawChain->flags|=2;
    self->overlayChain->flags|=2;
    int vmIndex=0;
    for(int index=0;index<self->data->objectCount;++index)
    {
        self->objects[index]->flags=1;
        StageScenePrimitiveView *primitive=reinterpret_cast<StageScenePrimitiveView *>(self->objects[index]+1);
        while(primitive->kind>=0)
        {
            SceneAnimationVmView *vm=self->objectVms+vmIndex;
            SceneAnimationFileView *file=reinterpret_cast<SceneAnimationFileView *>(self->animation);
            int script=primitive->scriptId;
            vm->Reset();
            reinterpret_cast<unsigned char *>(vm)[0x49d]=0x10;
            reinterpret_cast<unsigned char *>(vm)[0x49c]=0x10;
            file->BindScript(vm,script);
            primitive->vmIndex=static_cast<short>(vmIndex);
            ++vmIndex;
            primitive=reinterpret_cast<StageScenePrimitiveView *>(
                reinterpret_cast<unsigned char *>(primitive)+primitive->byteSize);
        }
    }
    self->instruction=reinterpret_cast<StageScriptInstruction *>(self->scriptBase);
}

void __cdecl BeginRetainedStageSceneTransition()
{
    StageSceneStorageView *self=reinterpret_cast<StageSceneStorageView *>(g_StageSecondary);
    CreateStageTransition(2,30,0,0,0,11);
    AssignStageTimerFrame(&self->timer35c0,30);
    self->scriptFlags|=2;
}

void __cdecl BeginPrimaryStageSceneTransition()
{
    StageSceneStorageView *self=reinterpret_cast<StageSceneStorageView *>(g_StagePrimary);
    AssignStageTimerFrame(&self->timer35c0,60);
    self->scriptFlags|=4;
}
