#include "SceneTransitionGradient.hpp"
#include "SceneRendererConstruction.hpp"
#include "MainRuntime.hpp"
#include <d3d9.h>

namespace
{
__forceinline IDirect3DDevice9 *Device()
{
    return static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice);
}
}

void __stdcall DrawSceneTransitionGradient(const SceneTransitionRectangle *rectangle,
    unsigned int topLeft, unsigned int topRight, unsigned int bottomLeft, unsigned int bottomRight)
{
    FlushRenderBatch(g_RenderBatch);
    SceneTransitionVertex vertices[4];
    CameraVector point = {rectangle->left, rectangle->top, 0};
    vertices[0].position = point;
    point.x = rectangle->right; point.y = rectangle->top; point.z = 0;
    vertices[1].position = point;
    point.x = rectangle->left; point.y = rectangle->bottom; point.z = 0;
    vertices[2].position = point;
    point.x = rectangle->right; point.y = rectangle->bottom; point.z = 0;
    vertices[3].position = point;
    vertices[0].rhw = vertices[1].rhw = vertices[2].rhw = vertices[3].rhw = 1;
    vertices[0].color = topLeft;
    vertices[1].color = topRight;
    vertices[2].color = bottomLeft;
    vertices[3].color = bottomRight;

    Device()->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
    Device()->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    Device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE);
    Device()->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE);
    Device()->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    Device()->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE);
    Device()->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, vertices, sizeof(SceneTransitionVertex));
    SceneRendererView *renderer = reinterpret_cast<SceneRendererView *>(g_RenderBatch);
    renderer->geometry = 0xff;
    renderer->unknown4b5648 = 0;
    renderer->texture = 0;
    renderer->unknown4b5641 = 0xff;
    renderer->blend = 7;
    renderer->unknown4b5643 = 0xff;
    Device()->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    Device()->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    Device()->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    Device()->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
}
