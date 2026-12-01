#pragma once

#include <stddef.h>

struct AnimationVmView;
struct AnimationDocumentView;

struct RenderVertex
{
    float x, y, z, rhw;
    unsigned int color;
    float u, v;
};

// Partial renderer view; the preceding storage and complete owner are open.
struct RenderBatchView
{
    unsigned char unknown000[0xac];
    unsigned int drawCalls;
    float cameraOffsetX;
    float cameraOffsetY;
    unsigned char unknown0b8[0x4b5647 - 0xb8];
    unsigned char textureStageMode;
    unsigned char unknown4b5648[0x4b56a0 - 0x4b5648];
    unsigned int quadCount;
    RenderVertex vertices[0x20000];
    RenderVertex *nextVertex;
    RenderVertex *batchStart;
    void ApplyAnimationVmWorldState(AnimationVmView *vm);
    AnimationDocumentView *AcquireAnimationDocument(int index, const char *filename);
};

typedef char RenderVertexSize[(sizeof(RenderVertex) == 28) ? 1 : -1];
typedef char RenderBatchCountOffset[(offsetof(RenderBatchView, quadCount) == 0x4b56a0) ? 1 : -1];
typedef char RenderBatchVerticesOffset[(offsetof(RenderBatchView, vertices) == 0x4b56a4) ? 1 : -1];
typedef char RenderBatchNextOffset[(offsetof(RenderBatchView, nextVertex) == 0x8356a4) ? 1 : -1];
typedef char RenderBatchStartOffset[(offsetof(RenderBatchView, batchStart) == 0x8356a8) ? 1 : -1];

extern RenderBatchView *g_RenderBatch;
void __stdcall FlushRenderBatch(RenderBatchView *self);

typedef char RenderStageModeOffset[(offsetof(RenderBatchView, textureStageMode) == 0x4b5647) ? 1 : -1];
