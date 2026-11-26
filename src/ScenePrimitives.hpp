#pragma once
#include "SceneAnimationVmDrawing.hpp"
#include "AngleMath.hpp"

struct ScenePrimitivePoint
{
    float x,y;
    void SetPolar(float angle,float magnitude);
};
struct ScenePrimitiveVertex
{
    ScenePrimitivePoint position;
    float z,rhw;
    unsigned int color;
};
struct ScenePrimitiveRendererView
{
    unsigned char unknown000[0x8856b0];
    ScenePrimitiveVertex *next;
};
typedef char ScenePrimitiveVertexSize[(sizeof(ScenePrimitiveVertex)==20)?1:-1];
typedef char ScenePrimitiveNextOffset[(offsetof(ScenePrimitiveRendererView,next)==0x8856b0)?1:-1];

int __stdcall DrawScenePolyline(const ScenePrimitivePoint *,const unsigned int *,int);

namespace ScenePrimitives
{
__forceinline IDirect3DDevice9 *Device(){return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);}
__forceinline ScenePrimitiveRendererView *Buffer(RenderBatchView *r){return reinterpret_cast<ScenePrimitiveRendererView *>(r);}
__forceinline void SelectDiffuse(RenderBatchView *renderer)
{
    if(g_RenderBatch->textureStageMode!=0)
    {
        Device()->SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_SELECTARG2);
        Device()->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_SELECTARG2);
        g_RenderBatch->textureStageMode=0;
    }
    AnimationDrawRendererView *state=reinterpret_cast<AnimationDrawRendererView *>(renderer);
    if(state->geometry!=1)
    {
        Device()->SetTextureStageState(0,D3DTSS_ALPHAARG2,D3DTA_DIFFUSE);
        Device()->SetTextureStageState(0,D3DTSS_COLORARG2,D3DTA_DIFFUSE);
        state->geometry=1;
    }
    Device()->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE);
}
}
