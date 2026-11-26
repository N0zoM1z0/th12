#include "StageSceneObjects.hpp"

static __forceinline void LayerState(D3DRENDERSTATETYPE state,DWORD value)
{
    FlushRenderBatch(g_RenderBatch);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(state,value);
}
int __stdcall DrawStageSceneLayer(StageSceneStorageView *self,int layer)
{
    StageSceneInstanceView *entry=reinterpret_cast<StageSceneInstanceView *>(self->instances);
    int zWrites=1;
    StageRuntimeView &runtime=StageRuntime(&g_MainRuntime);
    StagePerspectiveCameraView *camera=&runtime.cameras[2];
    runtime.activeCamera=&camera->view;
    ApplyStagePerspectiveCamera(camera);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetViewport(&runtime.activeCamera->viewport);
    runtime.activeCameraIndex=2;
    reinterpret_cast<StageLayerRenderFlagView *>(g_RenderBatch)->enabled=1;
    for(;entry->objectIndex>=0;++entry)
    {
        StageSceneObjectView *object=self->objects[entry->objectIndex];
        if(object->layer!=layer) continue;
        CameraVector offset;
        offset.x=entry->offset.x;offset.y=entry->offset.y;offset.z=entry->offset.z;
        if(CullStageSceneObject(object,&offset,self->distanceSquared,camera))
        { ++StageCounters(self).rejectedObjects;entry->flags&=0xfffe;continue; }
        object->flags|=2;
        StageScenePrimitiveView *command=reinterpret_cast<StageScenePrimitiveView *>(object+1);
        while(command->kind>=0)
        {
            SceneAnimationVmView *vm=self->objectVms+command->vmIndex;
            if(command->kind==0)
            {
                unsigned int flags=vm->flags.value;
                if((flags&0x0f800000)>=0x02000000)
                {
                    vm->offset.x=command->offset.x+entry->offset.x;
                    vm->offset.y=command->offset.y+entry->offset.y;
                    vm->offset.z=command->offset.z+entry->offset.z;
                    if(command->scaleX!=0.0f)
                    { flags|=8;vm->flags.value=flags;vm->scaleX=command->scaleX/vm->sprite->width; }
                    if(command->scaleY!=0.0f)
                    { vm->flags.value|=8;vm->scaleY=command->scaleY/vm->sprite->height; }
                }
                if((vm->flags.value&0x0f800000)==0x04000000)
                {
                    if(runtime.fogEnabled!=1)
                    { FlushRenderBatch(g_RenderBatch);runtime.fogEnabled=1;
                      static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_FOGENABLE,1); }
                }
                else if(runtime.fogEnabled!=0)
                { FlushRenderBatch(g_RenderBatch);runtime.fogEnabled=0;
                  static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_FOGENABLE,0); }
                unsigned int disableZ=(vm->flags.value>>12)&1;
                if(disableZ && zWrites)
                { LayerState(D3DRS_ZWRITEENABLE,FALSE);zWrites=0; }
                else if(!disableZ && !zWrites)
                { LayerState(D3DRS_ZWRITEENABLE,TRUE);zWrites=1; }
                DrawSceneAnimationVm(g_RenderBatch,vm);
                ++StageCounters(self).drawnPrimitives;
            }
            command=reinterpret_cast<StageScenePrimitiveView *>(
                reinterpret_cast<unsigned char *>(command)+command->byteSize);
        }
        entry->flags|=1;++StageCounters(self).acceptedObjects;
    }
    if(!zWrites) LayerState(D3DRS_ZWRITEENABLE,TRUE);
    return 0;
}
