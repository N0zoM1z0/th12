#include "SceneAnimationVmDrawing.hpp"

CameraVector __stdcall GetSceneAnimationPosition(const SceneAnimationVmView *vm)
{
    CameraVector sum={vm->position.x+vm->offset.x,vm->position.y+vm->offset.y,vm->position.z+vm->offset.z};
    CameraVector result={sum.x+vm->extraOffset.x,vm->extraOffset.y+sum.y,vm->extraOffset.z+sum.z};
    return result;
}

int __stdcall DrawSceneAnimationVertexStrip(RenderBatchView *renderer,SceneAnimationVmView *vm,
    const RenderVertex *vertices,unsigned int count)
{
    if(!(vm->flags.value&1))return -1;
    if(!(vm->flags.value&2))return -1;
    if(!reinterpret_cast<AnimationDrawVmView *>(vm)->color.bytes.alpha)return -1;
    AnimationDrawRendererView *state=reinterpret_cast<AnimationDrawRendererView *>(renderer);
    if(renderer->quadCount)FlushRenderBatch(renderer);
    if(state->texture!=vm->sprite->texture)
    {
        state->texture=vm->sprite->texture;
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTexture(0,state->texture->texture);
    }
    if(state->geometry!=3)
    {
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE|D3DFVF_TEX1);
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTextureStageState(0,D3DTSS_ALPHAARG2,D3DTA_DIFFUSE);
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTextureStageState(0,D3DTSS_COLORARG2,D3DTA_DIFFUSE);
        state->geometry=3;
    }
    ApplyAnimationVmDrawState(renderer,reinterpret_cast<AnimationVmView *>(vm));
    if(g_RenderBatch->textureStageMode!=1)
    {
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_MODULATE);
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_MODULATE);
        g_RenderBatch->textureStageMode=1;
    }
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,count-2,vertices,sizeof(RenderVertex));
    return 0;
}

int __stdcall DrawSceneAnimationVertexFan(RenderBatchView *renderer,SceneAnimationVmView *vm,
    const RenderVertex *vertices,unsigned int count)
{
    AnimationDrawRendererView *state=reinterpret_cast<AnimationDrawRendererView *>(renderer);
    if(renderer->quadCount)FlushRenderBatch(renderer);
    if(state->geometry!=3)
    {
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE|D3DFVF_TEX1);
        state->geometry=3;
    }
    ApplyAnimationVmDrawState(renderer,reinterpret_cast<AnimationVmView *>(vm));
    if(state->texture!=vm->sprite->texture)
    {
        state->texture=vm->sprite->texture;
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTexture(0,state->texture->texture);
    }
    FlushRenderBatch(g_RenderBatch);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetRenderState(D3DRS_ZWRITEENABLE,FALSE);
    if(state->geometry!=1)
    {
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTextureStageState(0,D3DTSS_ALPHAARG2,D3DTA_DIFFUSE);
        static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetTextureStageState(0,D3DTSS_COLORARG2,D3DTA_DIFFUSE);
        state->geometry=1;
    }
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->DrawPrimitiveUP(D3DPT_TRIANGLEFAN,count-2,vertices,sizeof(RenderVertex));
    return 0;
}

int __stdcall DrawSceneAnimationVm(RenderBatchView *renderer,SceneAnimationVmView *vm)
{
    if(!(vm->flags.value&1) || !(vm->flags.value&2))return -1;
    AnimationVmView *plain=reinterpret_cast<AnimationVmView *>(vm);
    SceneVmGeometryView &geometry=*reinterpret_cast<SceneVmGeometryView *>(vm);
    switch((vm->flags.value>>23)&31)
    {
    case 0:if(vm->color>>24)return DrawUnrotatedAnimationVm(renderer,plain);break;
    case 1:if(vm->color>>24)return DrawAdaptiveAnimationVm(renderer,plain);break;
    case 4:if(vm->color>>24)return DrawBillboardAnimationVm(renderer,plain);break;
    case 5:if(vm->color>>24)return DrawProjectedAnimationVm(renderer,plain);break;
    case 6:if(vm->color>>24)return DrawFoggedBillboardAnimationVm(renderer,plain);break;
    case 7:if(vm->color>>24)return DrawFoggedProjectedAnimationVm(renderer,plain);break;
    case 8:if(vm->color>>24)return DrawWorldAnimationVm(renderer,plain);break;
    case 17:
        if(vm->color>>24)
        {EnableRuntimeFog(&g_MainRuntime);DrawWorldAnimationVm(renderer,plain);DisableRuntimeFog(&g_MainRuntime);return 0;}
        break;
    case 9:case 12:case 13:
        return DrawSceneAnimationVertexStrip(renderer,vm,geometry.vertices,static_cast<unsigned int>(geometry.pointCount)*2);
    case 11:
        return DrawSceneAnimationVertexFan(renderer,vm,geometry.vertices,static_cast<unsigned int>(geometry.pointCount)*2);
    case 2:if(vm->color>>24)return DrawUnroundedAnimationVm(renderer,plain);break;
    case 3:if(vm->color>>24)return DrawAdaptiveUnroundedAnimationVm(renderer,plain);break;
    case 14:case 18:case 19:case 20:
    {
        float angle=vm->rotation.z;
        float width=vm->width*vm->scaleX,height=vm->height*vm->scaleY;
        CameraVector position=GetSceneAnimationPosition(vm);
        if(vm->parent)
        {
            CameraVector parent=GetSceneAnimationPosition(vm->parent);
            position.x=parent.x+position.x;position.y=parent.y+position.y;
            width=vm->parent->scaleX*width;height=vm->parent->scaleY*height;
            angle=vm->parent->rotation.z+angle;
        }
        renderer->ApplyAnimationVmWorldState(plain);
        switch((vm->flags.value>>23)&31)
        {
        case 14:DrawScenePrimitive14(renderer,vm->color,position.x,position.y,width,height,angle);break;
        case 18:DrawScenePrimitive18(renderer,vm->color,vm->alternateColor,position.x,position.y,width,height,angle);break;
        case 19:DrawScenePrimitive19(renderer,vm->color,position.x,position.y,width,height,angle);break;
        case 20:DrawScenePrimitive20(renderer,vm->color,vm->alternateColor,position.x,position.y,width,height,angle);break;
        }
        return 0;
    }
    case 15:case 16:
    {
        float angle=vm->rotation.z,width=vm->width*vm->scaleX;
        CameraVector position=GetSceneAnimationPosition(vm);
        if(vm->parent)
        {
            CameraVector parent=GetSceneAnimationPosition(vm->parent);
            position.x=parent.x+position.x;position.y=parent.y+position.y;
            width=vm->parent->scaleX*width;angle=vm->parent->rotation.z+angle;
        }
        renderer->ApplyAnimationVmWorldState(plain);
        switch((vm->flags.value>>23)&31)
        {
        case 15:DrawScenePrimitive15(renderer,vm->color,position.x,position.y,width,angle,geometry.pointCount,vm->alternateColor);break;
        case 16:DrawScenePrimitive16(renderer,position.x,position.y,width,angle,geometry.pointCount,vm->color);break;
        }
        return 0;
    }
    default:return 0;
    }
    return -1;
}
