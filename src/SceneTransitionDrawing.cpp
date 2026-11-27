#include "SceneTransitionDrawing.hpp"
#include "SceneRendererConstruction.hpp"
#include "MainRuntime.hpp"
#include <d3d9.h>

namespace
{
__forceinline IDirect3DDevice9 *Device()
{return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);}
__forceinline unsigned int Color(SceneTransitionView *self)
{return (static_cast<unsigned int>(self->alpha)<<24)|self->value0;}
struct TransitionViewportRuntime
{
    unsigned char unknown000[0xdc];
    D3DVIEWPORT9 viewport;
};
}

void __stdcall DrawSceneTransitionRectangle(const SceneTransitionRectangle *rectangle,unsigned int color)
{
    FlushRenderBatch(g_RenderBatch);
    SceneTransitionVertex vertices[4];
    CameraVector point={rectangle->left,rectangle->top,0};vertices[0].position=point;
    point.x=rectangle->right;point.y=rectangle->top;point.z=0;vertices[1].position=point;
    point.x=rectangle->left;point.y=rectangle->bottom;point.z=0;vertices[2].position=point;
    point.x=rectangle->right;point.y=rectangle->bottom;point.z=0;vertices[3].position=point;
    vertices[0].rhw=vertices[1].rhw=vertices[2].rhw=vertices[3].rhw=1;
    vertices[0].color=vertices[1].color=vertices[2].color=vertices[3].color=color;
    Device()->SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_SELECTARG1);
    Device()->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_SELECTARG1);
    Device()->SetTextureStageState(0,D3DTSS_ALPHAARG1,D3DTA_DIFFUSE);
    Device()->SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_DIFFUSE);
    Device()->SetRenderState(D3DRS_DESTBLEND,D3DBLEND_INVSRCALPHA);
    Device()->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE);
    Device()->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,vertices,sizeof(SceneTransitionVertex));
    SceneRendererView *renderer=reinterpret_cast<SceneRendererView *>(g_RenderBatch);
    renderer->geometry=0xff;renderer->unknown4b5648=0;renderer->texture=0;
    renderer->unknown4b5641=0xff;renderer->blend=7;renderer->unknown4b5643=0xff;
    Device()->SetTextureStageState(0,D3DTSS_ALPHAOP,D3DTOP_MODULATE);
    Device()->SetTextureStageState(0,D3DTSS_COLOROP,D3DTOP_MODULATE);
    Device()->SetTextureStageState(0,D3DTSS_ALPHAARG1,D3DTA_TEXTURE);
    Device()->SetTextureStageState(0,D3DTSS_COLORARG1,D3DTA_TEXTURE);
}

int __fastcall DrawSceneTransitionViewportCallback(void *context)
{
    SceneTransitionRectangle rectangle={0,0,640,480};
    SceneTransitionView *self=static_cast<SceneTransitionView *>(context);
    FlushRenderBatch(g_RenderBatch);
    D3DVIEWPORT9 &viewport=reinterpret_cast<TransitionViewportRuntime *>(&g_MainRuntime)->viewport;
    viewport.X=0;viewport.Y=0;
    IDirect3DDevice9 *device=Device();
    viewport.Width=640;viewport.Height=480;
    device->SetViewport(&viewport);
    DrawSceneTransitionRectangle(&rectangle,Color(self));return 1;
}
int __fastcall DrawSceneTransitionInsetCallback(void *context)
{
    SceneTransitionRectangle rectangle={32,16,416,464};
    DrawSceneTransitionRectangle(&rectangle,Color(static_cast<SceneTransitionView *>(context)));return 1;
}
int __fastcall DrawSceneTransitionFullscreenCallback(void *context)
{
    SceneTransitionRectangle rectangle={0,0,640,480};
    DrawSceneTransitionRectangle(&rectangle,Color(static_cast<SceneTransitionView *>(context)));return 1;
}
int __fastcall DrawSceneTransitionInsetSecondaryCallback(void *context)
{
    SceneTransitionRectangle rectangle={32,16,416,464};
    DrawSceneTransitionRectangle(&rectangle,Color(static_cast<SceneTransitionView *>(context)));return 1;
}
int __fastcall DrawSceneTransitionAlternateCallback(void *context)
{
    SceneTransitionView *self=static_cast<SceneTransitionView *>(context);
    SceneTransitionRectangle rectangle={32,16,416,464};
    unsigned int color=(static_cast<unsigned int>(self->alpha)<<24)|(self->value1&0xffffff);
    DrawSceneTransitionRectangle(&rectangle,color);return 1;
}
