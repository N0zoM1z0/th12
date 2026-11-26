#include "SceneAnimationWorld.hpp"
#include <math.h>

namespace
{
__forceinline IDirect3DDevice9 *Device(){return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);}
__forceinline float Extent(float value){return static_cast<float>(fabs(static_cast<double>(value)));}
}

int __stdcall DrawWorldAnimationVm(RenderBatchView *renderer,AnimationVmView *input)
{
    SceneAnimationVmView *vm=reinterpret_cast<SceneAnimationVmView *>(input);
    AnimationDrawVmView *drawing=reinterpret_cast<AnimationDrawVmView *>(input);
    SceneWorldRendererView *state=reinterpret_cast<SceneWorldRendererView *>(renderer);
    D3DMATRIX world,rotation,texture;
    if(!(vm->flags.value&1))return -1;
    if(!(vm->flags.value&2))return -1;
    if(!drawing->color.bytes.alpha)return -1;
    if(renderer->quadCount)FlushRenderBatch(renderer);
    if(!(vm->flags.value&0x8000) && (vm->flags.value&0xc))
    {
        vm->savedTransform=vm->transform;
        vm->savedTransform._11=vm->scaleX*vm->savedTransform._11;
        vm->savedTransform._22=vm->scaleY*vm->savedTransform._22;
        vm->flags.value&=~8u;
        if(vm->rotation.x!=0.0f){D3DXMatrixRotationX(&rotation,vm->rotation.x);D3DXMatrixMultiply(&vm->savedTransform,&vm->savedTransform,&rotation);}
        if(vm->rotation.y!=0.0f){D3DXMatrixRotationY(&rotation,vm->rotation.y);D3DXMatrixMultiply(&vm->savedTransform,&vm->savedTransform,&rotation);}
        if(vm->rotation.z!=0.0f){D3DXMatrixRotationZ(&rotation,vm->rotation.z);D3DXMatrixMultiply(&vm->savedTransform,&vm->savedTransform,&rotation);}
        vm->flags.value&=~4u;
    }
    world=vm->savedTransform;
    unsigned int flags=vm->flags.value;
    switch((flags>>19)&3)
    {
    case 0:world._41=vm->offset.x+vm->position.x+vm->extraOffset.x;break;
    case 1:{double x=vm->offset.x+vm->position.x+vm->extraOffset.x;world._41=static_cast<float>(x-Extent(static_cast<float>(vm->width*vm->scaleX*0.5)));}break;
    case 2:world._41=vm->offset.x+vm->position.x+vm->extraOffset.x+Extent(static_cast<float>(vm->width*vm->scaleX*0.5));break;
    }
    switch((flags>>21)&3)
    {
    case 0:world._42=vm->offset.y+vm->position.y+vm->extraOffset.y;break;
    case 1:{double y=vm->offset.y+vm->position.y+vm->extraOffset.y;world._42=static_cast<float>(y-Extent(static_cast<float>(vm->height*vm->scaleY*0.5)));}break;
    case 2:world._42=vm->offset.y+vm->position.y+vm->extraOffset.y+Extent(static_cast<float>(vm->height*vm->scaleY*0.5));break;
    }
    world._43=vm->offset.z+vm->position.z;
    renderer->ApplyAnimationVmWorldState(input);
    world._43=vm->offset.z+vm->position.z+vm->extraOffset.z;
    Device()->SetTransform(D3DTS_WORLD,&world);
    if(state->texture!=vm->sprite->texture)
    {state->texture=vm->sprite->texture;Device()->SetTexture(0,state->texture->texture);}
    // Native checks U twice; V alone does not invalidate this cache.
    if(state->sprite!=vm->sprite || drawing->offsetU!=0.0f || drawing->offsetU!=0.0f || vm->scale050!=1.0f || vm->scale054!=1.0f)
    {
        state->sprite=vm->sprite;texture=vm->textureTransform;
        texture._31=drawing->corners[0].u+drawing->offsetU;
        texture._32=drawing->corners[0].v+drawing->offsetV;
        texture._11=vm->scale050*texture._11;texture._22=vm->scale054*texture._22;
        Device()->SetTransform(D3DTS_TEXTURE0,&texture);
    }
    if(state->geometry!=2)
    {
        Device()->SetStreamSource(0,state->worldVertices,0,20);
        Device()->SetFVF(D3DFVF_XYZ|D3DFVF_TEX1);
        Device()->SetTextureStageState(0,D3DTSS_ALPHAARG2,D3DTA_TFACTOR);
        Device()->SetTextureStageState(0,D3DTSS_COLORARG2,D3DTA_TFACTOR);
        state->geometry=2;
    }
    if(g_RenderBatch->textureStageMode!=1)
    {
        Device()->SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_MODULATE);
        Device()->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_MODULATE);
        g_RenderBatch->textureStageMode=1;
    }
    Device()->DrawPrimitive(D3DPT_TRIANGLESTRIP,0,2);
    return 0;
}
