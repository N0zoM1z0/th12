#include "SceneAnimationVmDrawing.hpp"

CameraVector *__stdcall GetSceneAnimationPosition(CameraVector *output, const SceneAnimationVmView *vm)
{
    // The intermediate and returned position are separately rounded vectors.
    CameraVector sum={vm->position.x+vm->offset.x,vm->position.y+vm->offset.y,vm->position.z+vm->offset.z};
    union RoundedPosition
    {
        CameraVector position;
        unsigned int words[3];
    };
    volatile RoundedPosition rounded;
    rounded.position.x=sum.x+vm->extraOffset.x;
    rounded.position.y=vm->extraOffset.y+sum.y;
    // Capture the rounded Y word and wide Z result before publishing X/Y.
    unsigned int yWord=rounded.words[1];
    double zResult = static_cast<double>(vm->extraOffset.z)+sum.z;
    unsigned int *words = reinterpret_cast<unsigned int *>(output);
    unsigned int xWord=rounded.words[0];
    words[0]=xWord;
    words[1]=yWord;
    rounded.position.z=static_cast<float>(zResult);
    words[2]=rounded.words[2];
    return output;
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
    if(!(vm->flags.value&1))return -1;
    if(!(vm->flags.value&2))return -1;
    AnimationVmView *plain=reinterpret_cast<AnimationVmView *>(vm);
    SceneVmGeometryView &geometry=*reinterpret_cast<SceneVmGeometryView *>(vm);
    switch((vm->flags.value>>23)&31)
    {
    case 0:
        if(!reinterpret_cast<AnimationDrawVmView *>(vm)->color.bytes.alpha)return -1;
        return DrawUnrotatedAnimationVm(renderer,plain);
    case 1:
        if(!reinterpret_cast<AnimationDrawVmView *>(vm)->color.bytes.alpha)return -1;
        return DrawAdaptiveAnimationVm(renderer,plain);
    case 4:
        if(!reinterpret_cast<AnimationDrawVmView *>(vm)->color.bytes.alpha)return -1;
        return DrawBillboardAnimationVm(renderer,plain);
    case 5:
        if(!reinterpret_cast<AnimationDrawVmView *>(vm)->color.bytes.alpha)return -1;
        return DrawProjectedAnimationVm(renderer,plain);
    case 6:
        if(!reinterpret_cast<AnimationDrawVmView *>(vm)->color.bytes.alpha)return -1;
        return DrawFoggedBillboardAnimationVm(renderer,plain);
    case 7:
        if(!reinterpret_cast<AnimationDrawVmView *>(vm)->color.bytes.alpha)return -1;
        return DrawFoggedProjectedAnimationVm(renderer,plain);
    case 8:
        if(!reinterpret_cast<AnimationDrawVmView *>(vm)->color.bytes.alpha)return -1;
        return DrawWorldAnimationVm(renderer,plain);
    case 17:
        if(!reinterpret_cast<AnimationDrawVmView *>(vm)->color.bytes.alpha)return -1;
        EnableRuntimeFog(&g_MainRuntime);DrawWorldAnimationVm(renderer,plain);DisableRuntimeFog(&g_MainRuntime);return 0;
    case 9:case 12:case 13:
        return DrawSceneAnimationVertexStrip(renderer,vm,geometry.vertices,static_cast<unsigned int>(geometry.pointCount)*2);
    case 11:
        return DrawSceneAnimationVertexFan(renderer,vm,geometry.vertices,static_cast<unsigned int>(geometry.pointCount)*2);
    case 2:
        if(!reinterpret_cast<AnimationDrawVmView *>(vm)->color.bytes.alpha)return -1;
        return DrawUnroundedAnimationVm(renderer,plain);
    case 3:
        if(!reinterpret_cast<AnimationDrawVmView *>(vm)->color.bytes.alpha)return -1;
        return DrawAdaptiveUnroundedAnimationVm(renderer,plain);
    case 14:case 18:case 19:case 20:
    {
        CameraVector position, parent;
        float angle=vm->rotation.z;
        float width=vm->width*vm->scaleX;
        float height=vm->height*vm->scaleY;
        GetSceneAnimationPosition(&position,vm);
        if(vm->parent)
        {
            GetSceneAnimationPosition(&parent,vm->parent);
            position.x=parent.x+position.x;position.y=parent.y+position.y;
            const SceneAnimationVmView *parentVm = vm->parent;
            width=parentVm->scaleX*width;height=parentVm->scaleY*height;
            angle=parentVm->rotation.z+angle;
        }
        renderer->ApplyAnimationVmWorldState(plain);
        switch((vm->flags.value>>23)&31)
        {
        case 14:DrawScenePrimitive14(renderer,vm->color,position.x,position.y,width,height,angle);return 0;
        case 18:DrawScenePrimitive18(renderer,vm->color,vm->alternateColor,position.x,position.y,width,height,angle);return 0;
        case 19:DrawScenePrimitive19(renderer,vm->color,position.x,position.y,width,height,angle);return 0;
        case 20:DrawScenePrimitive20(renderer,vm->color,vm->alternateColor,position.x,position.y,width,height,angle);return 0;
        }
        return 0;
    }
    case 15:case 16:
    {
        CameraVector position, parent;
        float angle=vm->rotation.z;
        float width=vm->width*vm->scaleX;
        GetSceneAnimationPosition(&position,vm);
        if(vm->parent)
        {
            GetSceneAnimationPosition(&parent,vm->parent);
            position.x=parent.x+position.x;position.y=parent.y+position.y;
            const SceneAnimationVmView *parentVm = vm->parent;
            width=parentVm->scaleX*width;angle=parentVm->rotation.z+angle;
        }
        renderer->ApplyAnimationVmWorldState(plain);
        switch((vm->flags.value>>23)&31)
        {
        case 15:DrawScenePrimitive15(renderer,vm->color,position.x,position.y,width,angle,geometry.pointCount,vm->alternateColor);return 0;
        case 16:DrawScenePrimitive16(renderer,position.x,position.y,width,angle,geometry.pointCount,vm->color);return 0;
        }
        return 0;
    }
    default:return 0;
    }
    return -1;
}
