#pragma once
#include "RenderBatch.hpp"
#include "CameraVector.hpp"
#include <d3d9.h>

struct SceneWorldQuadVertex
{
    CameraVector position;
    float u,v;
};
struct SceneWorldQuadTemplateVertex
{
    CameraVector position;
    unsigned int unknown00c;
    float u,v;
};
struct SceneWorldQuadBufferView
{
    unsigned char unknown000[0x4b564c];
    IDirect3DVertexBuffer9 *worldVertices;
    SceneWorldQuadVertex quad[4];
};
typedef char SceneWorldQuadBufferLayout[(sizeof(SceneWorldQuadVertex)==20 &&
    sizeof(SceneWorldQuadTemplateVertex)==24 &&
    offsetof(SceneWorldQuadBufferView,worldVertices)==0x4b564c &&
    offsetof(SceneWorldQuadBufferView,quad)==0x4b5650) ? 1 : -1];

extern SceneWorldQuadTemplateVertex g_WorldQuadTemplate[4];
void __cdecl InitializeSceneRendererWorldBuffer();
void __cdecl ReleaseSceneRendererWorldBuffer();
