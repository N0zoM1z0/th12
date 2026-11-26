#include "StageSceneDrawing.hpp"

static __forceinline CameraVector *CameraCross(CameraVector *output,
    const CameraVector *left,const CameraVector *right)
{
    CameraVector result;
    result.x=left->y*right->z-left->z*right->y;
    result.y=right->x*left->z-left->x*right->z;
    result.z=right->y*left->x-right->x*left->y;
    *output=result;
    return output;
}
void __stdcall ApplyStagePerspectiveCamera(StagePerspectiveCameraView *self)
{
    if(g_RenderBatch) FlushRenderBatch(g_RenderBatch);
    StageCameraVectorsView &vectors=*reinterpret_cast<StageCameraVectorsView *>(&self->view);
    CameraVector at={vectors.targetOffset.x+vectors.position.x,
        vectors.targetOffset.y+vectors.position.y,vectors.targetOffset.z+vectors.position.z};
    CameraVector eye={vectors.eyeOffset.x+vectors.position.x,
        vectors.eyeOffset.y+vectors.position.y,vectors.eyeOffset.z+vectors.position.z};
    D3DXMatrixLookAtLH(&self->view.view,&eye,&at,&vectors.up);
    float aspect=static_cast<float>(self->view.viewport.Width)/static_cast<float>(self->view.viewport.Height);
    D3DXMatrixPerspectiveFovLH(&self->view.projection,vectors.fieldOfView,aspect,30.0f,1800.0f);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTransform(D3DTS_VIEW,&self->view.view);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTransform(D3DTS_PROJECTION,&self->view.projection);
    D3DXVec3Normalize(&vectors.right,CameraCross(&vectors.right,&vectors.targetOffset,&vectors.up));
    if(g_RenderBatch)
    { g_RenderBatch->cameraOffsetX=self->view.offsetX;g_RenderBatch->cameraOffsetY=self->view.offsetY; }
}
void __stdcall SelectRuntimeCamera(MainRuntimeView *self,int index)
{
    StageRuntimeView &runtime=StageRuntime(self);
    runtime.activeCamera=&runtime.cameras[index].view;
    ApplyCamera(&runtime.cameras[index].view);
    static_cast<IDirect3DDevice9 *>(self->d3dDevice)->SetViewport(&runtime.activeCamera->viewport);
    runtime.activeCameraIndex=index;
}
