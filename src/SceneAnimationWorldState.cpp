#include "SceneAnimationWorld.hpp"

namespace
{
__forceinline IDirect3DDevice9 *Device(){return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);}
__forceinline unsigned int Scale(unsigned char value,unsigned char tint)
{unsigned int result=(static_cast<unsigned int>(value)*tint)>>7;return result>=256?255:result;}
}

void RenderBatchView::ApplyAnimationVmWorldState(AnimationVmView *input)
{
    AnimationDrawVmView *vm=reinterpret_cast<AnimationDrawVmView *>(input);
    AnimationDrawRendererView *state=reinterpret_cast<AnimationDrawRendererView *>(this);
    SceneWorldRendererView *world=reinterpret_cast<SceneWorldRendererView *>(this);
    if(state->blend!=((vm->flags>>5)&7))
    {
        FlushRenderBatch(this);
        unsigned char blend=static_cast<unsigned char>((vm->flags>>5)&7);state->blend=blend;
        switch(blend)
        {
        case 0:Device()->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_SRCALPHA);Device()->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_INVSRCALPHA);Device()->SetRenderState(D3DRS_BLENDOP,D3DBLENDOP_ADD);break;
        case 1:Device()->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_SRCALPHA);Device()->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_ONE);Device()->SetRenderState(D3DRS_BLENDOP,D3DBLENDOP_ADD);break;
        case 2:Device()->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_SRCALPHA);Device()->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_ONE);Device()->SetRenderState(D3DRS_BLENDOP,D3DBLENDOP_REVSUBTRACT);break;
        case 3:Device()->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_ONE);Device()->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_ZERO);Device()->SetRenderState(D3DRS_BLENDOP,D3DBLENDOP_ADD);break;
        case 4:Device()->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_INVDESTCOLOR);Device()->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_INVSRCALPHA);Device()->SetRenderState(D3DRS_BLENDOP,D3DBLENDOP_ADD);break;
        case 5:Device()->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_DESTCOLOR);Device()->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_ZERO);Device()->SetRenderState(D3DRS_BLENDOP,D3DBLENDOP_ADD);break;
        case 6:Device()->SetRenderState(D3DRS_SRCBLEND,D3DBLEND_INVSRCCOLOR);Device()->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_INVSRCALPHA);Device()->SetRenderState(D3DRS_BLENDOP,D3DBLENDOP_ADD);break;
        }
    }
    AnimationQuadColor color;
    color.value=(vm->flags&0x10000)?vm->alternateColor.value:vm->color.value;
    if(state->tintEnabled)
    {
        color.bytes.red=static_cast<unsigned char>(Scale(color.bytes.red,state->tint.bytes.red));
        color.bytes.green=static_cast<unsigned char>(Scale(color.bytes.green,state->tint.bytes.green));
        color.bytes.blue=static_cast<unsigned char>(Scale(color.bytes.blue,state->tint.bytes.blue));
        color.bytes.alpha=static_cast<unsigned char>(Scale(color.bytes.alpha,state->tint.bytes.alpha));
    }
    if(world->textureFactor!=color.value)
    {
        FlushRenderBatch(this);world->textureFactor=color.value;
        Device()->SetRenderState(D3DRS_TEXTUREFACTOR,color.value);
    }
    if(state->pointFilter!=((vm->flags2>>1)&1))
    {
        FlushRenderBatch(this);
        unsigned char point=static_cast<unsigned char>((vm->flags2>>1)&1);state->pointFilter=point;
        if(!point){Device()->SetSamplerState(0,D3DSAMP_MAGFILTER,D3DTEXF_LINEAR);Device()->SetSamplerState(0,D3DSAMP_MINFILTER,D3DTEXF_LINEAR);}
        else{Device()->SetSamplerState(0,D3DSAMP_MAGFILTER,D3DTEXF_POINT);Device()->SetSamplerState(0,D3DSAMP_MINFILTER,D3DTEXF_POINT);}
    }
    ++state->applications;
}
