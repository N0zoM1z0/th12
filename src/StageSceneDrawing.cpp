#include "StageSceneDrawing.hpp"
#include "RuntimeFog.hpp"
#include "StageTween.hpp"
#include <string.h>

namespace
{
__forceinline StageRenderTintView &Tint(RenderBatchView *renderer)
{ return *reinterpret_cast<StageRenderTintView *>(renderer); }
__forceinline void State(D3DRENDERSTATETYPE state,DWORD value)
{
    FlushRenderBatch(g_RenderBatch);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(state,value);
}
__forceinline void Fog(int enabled)
{
    StageRuntimeView &runtime=StageRuntime(&g_MainRuntime);
    if(runtime.fogEnabled!=enabled)
    {
        FlushRenderBatch(g_RenderBatch);
        runtime.fogEnabled=enabled;
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_FOGENABLE,enabled);
    }
}
__forceinline void Perspective()
{
    StageRuntimeView &runtime=StageRuntime(&g_MainRuntime);
    runtime.activeCamera=&runtime.cameras[2].view;
    ApplyStagePerspectiveCamera(&runtime.cameras[2]);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetViewport(&runtime.activeCamera->viewport);
    runtime.activeCameraIndex=2;
}
__forceinline void CopyCamera(StageSceneStorageView *self)
{
    FlushRenderBatch(g_RenderBatch);
    StageCamera(self).view.offsetX=StageRuntime(&g_MainRuntime).cameras[2].view.offsetX;
    StageCamera(self).view.offsetY=StageRuntime(&g_MainRuntime).cameras[2].view.offsetY;
    StageRuntime(&g_MainRuntime).cameras[2]=StageCamera(self);
    Perspective();
}
__forceinline DWORD FloatBits(const float &value)
{ DWORD bits;memcpy(&bits,&value,sizeof(bits));return bits; }
__forceinline void FogParameters(StageSceneStorageView *self)
{
    State(D3DRS_FOGCOLOR,StageCamera(self).fogColor);
    State(D3DRS_FOGSTART,FloatBits(StageCamera(self).fogStart));
    State(D3DRS_FOGEND,FloatBits(StageCamera(self).fogEnd));
}
__forceinline void RestoreTint(StageSceneStorageView *self,RenderBatchView *renderer)
{
    Tint(renderer).enabled=0;Tint(renderer).tint=0x80808080;
    if(StagePresentation(self).accent)
    { Tint(renderer).enabled=1;Tint(renderer).tint=0xff404040; }
}
}
int __stdcall DrawStageSceneStorage(StageSceneStorageView *self)
{
    if(self->scriptFlags&8) return 1;
    if(!(self->scriptFlags&4) || self->timer35c0.current<60)
    {
        CopyCamera(self);
        State(D3DRS_ZWRITEENABLE,TRUE);State(D3DRS_ZFUNC,D3DCMP_LESSEQUAL);
        FogParameters(self);
        const D3DVIEWPORT9 &viewport=StageRuntime(&g_MainRuntime).cameras[2].view.viewport;
        if((self->scriptFlags&4) && self->reset35d8<34)
        {
            D3DRECT rect={viewport.X,viewport.Y,viewport.X+viewport.Width,viewport.Y+viewport.Height};
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->Clear(1,&rect,
                D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER,0,1.0f,0);
        }
        else
        {
            D3DRECT rect={viewport.X,viewport.Y,viewport.X+viewport.Width,viewport.Y+viewport.Height};
            static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->Clear(1,&rect,
                D3DCLEAR_TARGET|D3DCLEAR_ZBUFFER,StageCamera(self).fogColor,1.0f,0);
        }
    }
    if(self->scriptFlags&4)
    {
        if(self->timer35c0.current<30)
        {
            CreateStageTransition(3,30,0,0,0,11);
            self->scriptFlags|=1;SetStageTimer(&self->timer35c0,1);
        }
        else
        { reinterpret_cast<unsigned char *>(&StagePresentation(self).tint)[3]=0;self->scriptFlags&=~1u; }
    }
    RenderBatchView *renderer=g_RenderBatch;
    if(StagePresentation(self).tint&0xff000000)
    {
        Tint(renderer).enabled=1;Tint(renderer).tint=StagePresentation(self).tint;
        reinterpret_cast<unsigned char *>(&StagePresentation(self).tint)[3]=0;
    }
    self->drawOffset.x=self->drawOffset.y=self->drawOffset.z=0.0f;
    if(self->scriptFlags&1)
    {
        if(self->scriptVms[0].sprite)
        {
            SelectRuntimeCamera(&g_MainRuntime,2);DisableRuntimeFog(&g_MainRuntime);
            FlushRenderBatch(g_RenderBatch);State(D3DRS_ZWRITEENABLE,FALSE);
            SceneAnimationVmView *vm=self->scriptVms;
            for(int i=0;i<8;++i,++vm) if(vm->sprite) DrawSceneAnimationVm(g_RenderBatch,vm);
            State(D3DRS_ZWRITEENABLE,TRUE);Perspective();
        }
        Fog(TRUE);
        DrawStageSceneLayer(self,0);DrawStageSceneLayer(self,1);
        DrawStageSceneLayer(self,2);DrawStageSceneLayer(self,3);
        DrawStageSceneLayer(self,4);DrawStageSceneLayer(self,5);
        DrawStageSceneLayer(self,6);DrawStageSceneLayer(self,7);
        FlushRenderBatch(g_RenderBatch);renderer=g_RenderBatch;
        if(StagePresentation(self).drawCount) ++StagePresentation(self).drawCount;
    }
    RestoreTint(self,renderer);FlushRenderBatch(renderer);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_ZWRITEENABLE,FALSE);
    State(D3DRS_ZFUNC,D3DCMP_ALWAYS);return 1;
}
int __stdcall DrawStageSceneOverlay(StageSceneStorageView *self)
{
    if(self->scriptFlags&8) return 1;
    if(!(self->scriptFlags&4) || self->timer35c0.current<60)
    {
        CopyCamera(self);Fog(FALSE);State(D3DRS_ZWRITEENABLE,FALSE);
        State(D3DRS_ZFUNC,D3DCMP_ALWAYS);DrawSceneAnimationLayer(g_RenderBatch,26);
        State(D3DRS_ZFUNC,D3DCMP_LESSEQUAL);DrawSceneAnimationLayer(g_RenderBatch,27);
        State(D3DRS_ZFUNC,D3DCMP_LESSEQUAL);FogParameters(self);
    }
    if((self->scriptFlags&4) && self->timer35c0.current>=30)
        reinterpret_cast<unsigned char *>(&StagePresentation(self).tint)[3]=0;
    if(self->scriptFlags&1)
    {
        State(D3DRS_ZWRITEENABLE,FALSE);Fog(TRUE);
        DrawStageSceneLayer(self,8);DrawStageSceneLayer(self,9);
        DrawStageSceneLayer(self,10);DrawStageSceneLayer(self,11);FlushRenderBatch(g_RenderBatch);
    }
    RenderBatchView *renderer=g_RenderBatch;RestoreTint(self,renderer);
    if(self->timer35c0.current>0)
    {
        AddStageTimerOffset(&self->timer35c0,-1.0f);
        if(self->timer35c0.current<=0)
        {
            reinterpret_cast<unsigned char *>(&StagePresentation(self).tint)[3]=0xff;
            if(self->scriptFlags&2) self->scriptFlags|=8;
            self->scriptFlags&=~6u;StagePresentation(self).tint=0x00ffffff;
        }
    }
    FlushRenderBatch(renderer);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_ZWRITEENABLE,FALSE);
    State(D3DRS_ZFUNC,D3DCMP_ALWAYS);Fog(FALSE);return 1;
}
