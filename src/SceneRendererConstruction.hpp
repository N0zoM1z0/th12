#pragma once
#include "SceneAnimationRelations.hpp"
#include "RenderBatch.hpp"

// Complete physical allocation. Unreviewed members retain opaque storage;
// destruction and the original nominal renderer type remain open.
struct SceneRendererSurfaceView
{
    int key;
    unsigned char unknown004[0x24];
};
struct SceneRendererView
{
    SceneRendererSurfaceView surfaces[4];
    unsigned char unknown0a0[0x1c];
    SceneAnimationVmView pool[4096];
    unsigned char used[4096];
    int poolCursor;
    AnimationDocumentView *files[32];
    D3DMATRIX world;
    SceneAnimationVmView standalone;
    unsigned int unknown4b5634;
    int mode;
    AnimationDocumentTextureView *texture;
    unsigned char blend,unknown4b5641,geometry,unknown4b5643;
    unsigned char unknown4b5644,unknown4b5645,pointFilter,textureStageMode;
    unsigned int unknown4b5648,unknown4b564c;
    unsigned char unknown4b5650[0x50];
    unsigned int quadCount;
    RenderVertex vertices[0x20000];
    RenderVertex *nextVertex,*batchStart;
    unsigned int primitiveCount;
    unsigned char primitiveVertices[0x50000];
    unsigned char *nextPrimitive,*primitiveStart;
    SceneVmNodeView *first,*firstTail,*second,*secondTail;
    SceneAnimationVmView layers[32];
    unsigned int nextId,tint;
    int tintEnabled;
    SceneRendererView();
    ~SceneRendererView(); // Native renderer teardown has not been reconstructed.
};
typedef char SceneRendererLayout[(sizeof(SceneRendererView)==0x88ed54 &&
    offsetof(SceneRendererView,pool)==0xbc &&
    offsetof(SceneRendererView,used)==0x4b40bc &&
    offsetof(SceneRendererView,poolCursor)==0x4b50bc &&
    offsetof(SceneRendererView,files)==0x4b50c0 &&
    offsetof(SceneRendererView,world)==0x4b5140 &&
    offsetof(SceneRendererView,standalone)==0x4b5180 &&
    offsetof(SceneRendererView,mode)==0x4b5638 &&
    offsetof(SceneRendererView,texture)==0x4b563c &&
    offsetof(SceneRendererView,textureStageMode)==0x4b5647 &&
    offsetof(SceneRendererView,quadCount)==0x4b56a0 &&
    offsetof(SceneRendererView,nextVertex)==0x8356a4 &&
    offsetof(SceneRendererView,nextPrimitive)==0x8856b0 &&
    offsetof(SceneRendererView,first)==0x8856b8 &&
    offsetof(SceneRendererView,layers)==0x8856c8 &&
    offsetof(SceneRendererView,nextId)==0x88ed48 &&
    offsetof(SceneRendererView,tintEnabled)==0x88ed50) ? 1 : -1];

// Only this constructor's RHW/UV writes establish these 24-byte records.
// Their consumers and the preceding three values remain unreviewed.
struct AnimationTemplateVertex
{
    unsigned char unknown000[12];
    float rhw,u,v;
};
extern AnimationTemplateVertex g_AnimationTemplateQuad[4];

// Native callback bindings; drawing bodies are separate, unresolved owners.
int __fastcall SceneRendererDrawLayer0Callback(void *context);
int __fastcall SceneRendererDrawLayer1Callback(void *context);
int __fastcall SceneRendererDrawLayer2Callback(void *context);
int __fastcall SceneRendererDrawLayer3Callback(void *context);
int __fastcall SceneRendererDrawLayer4Callback(void *context);
int __fastcall SceneRendererDrawLayer5Callback(void *context);
int __fastcall SceneRendererDrawLayer6Callback(void *context);
int __fastcall SceneRendererDrawLayer7Callback(void *context);
int __fastcall SceneRendererDrawLayer8Callback(void *context);
int __fastcall SceneRendererDrawLayer9Callback(void *context);
int __fastcall SceneRendererDrawLayer10Callback(void *context);
int __fastcall SceneRendererDrawLayer11Callback(void *context);
int __fastcall SceneRendererDrawLayer12Callback(void *context);
int __fastcall SceneRendererDrawLayer13Callback(void *context);
int __fastcall SceneRendererDrawLayer14Callback(void *context);
int __fastcall SceneRendererDrawLayer15Callback(void *context);
int __fastcall SceneRendererDrawLayer16Callback(void *context);
int __fastcall SceneRendererDrawLayer17Callback(void *context);
int __fastcall SceneRendererDrawLayer18Callback(void *context);
int __fastcall SceneRendererDrawLayer19Callback(void *context);
int __fastcall SceneRendererDrawLayer20Callback(void *context);
int __fastcall SceneRendererDrawLayer21Callback(void *context);
int __fastcall SceneRendererDrawLayer22Callback(void *context);
int __fastcall SceneRendererDrawLayer23Callback(void *context);
int __fastcall SceneRendererDrawLayer24Callback(void *context);
int __fastcall SceneRendererDrawLayer25Callback(void *context);
int __fastcall SceneRendererDrawLayer30Callback(void *context);
int __fastcall SceneRendererDrawLayer31Callback(void *context);
