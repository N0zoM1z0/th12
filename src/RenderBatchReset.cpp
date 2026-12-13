#include "SceneRendererConstruction.hpp"
#include "RenderBatchReset.hpp"

void __cdecl ResetRenderBatchBuffers()
{
    SceneRendererView *self = reinterpret_cast<SceneRendererView *>(g_RenderBatch);
    RenderVertex *vertices = self->vertices;
    self->nextVertex = vertices;
    self->batchStart = vertices;
    unsigned char *primitiveVertices = self->primitiveVertices;
    self->quadCount = 0;
    self->primitiveCount = 0;
    self->nextPrimitive = primitiveVertices;
    self->primitiveStart = primitiveVertices;
}
