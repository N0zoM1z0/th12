#include "StageSceneObjects.hpp"

int __stdcall UpdateStageSceneObjects(StageSceneStorageView *self)
{
    for(int index=0;index<self->data->objectCount;++index)
    {
        StageSceneObjectView *object=self->objects[index];
        if(object->flags&1)
        {
            StageScenePrimitiveView *primitive=reinterpret_cast<StageScenePrimitiveView *>(object+1);
            int live=0;
            while(primitive->kind>=0)
            {
                SceneAnimationVmView *vm=self->objectVms+primitive->vmIndex;
                ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(vm));
                if(vm->instruction) ++live;
                primitive=reinterpret_cast<StageScenePrimitiveView *>(
                    reinterpret_cast<unsigned char *>(primitive)+primitive->byteSize);
            }
            if(!live) object->flags&=0xfe;
        }
    }
    return 0;
}
