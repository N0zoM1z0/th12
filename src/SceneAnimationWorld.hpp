#pragma once
#include "SceneAnimationVmDrawing.hpp"
#include "AnimationGeometryMode.hpp"

struct SceneWorldRendererView
{
    unsigned char unknown000[0x4b5638];
    unsigned int textureFactor;
    AnimationDocumentTextureView *texture;
    unsigned char blend,unknown4b5641,geometry;
    unsigned char unknown4b5643[3];
    unsigned char pointFilter,textureStageMode;
    AnimationSpriteView *sprite;
    IDirect3DVertexBuffer9 *worldVertices;
};
typedef char SceneWorldRendererLayout[(offsetof(SceneWorldRendererView,texture)==0x4b563c &&
    offsetof(SceneWorldRendererView,geometry)==0x4b5642 &&
    offsetof(SceneWorldRendererView,sprite)==0x4b5648 &&
    offsetof(SceneWorldRendererView,worldVertices)==0x4b564c)?1:-1];
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationX(D3DMATRIX *,float);
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationY(D3DMATRIX *,float);
extern "C" D3DMATRIX *WINAPI D3DXMatrixRotationZ(D3DMATRIX *,float);
extern "C" D3DMATRIX *WINAPI D3DXMatrixMultiply(D3DMATRIX *,const D3DMATRIX *,const D3DMATRIX *);
int __stdcall BuildBillboardAnimationVmQuad(AnimationVmView *);
int __stdcall PrepareProjectedAnimationVmTransform(RenderBatchView *,AnimationVmView *);
