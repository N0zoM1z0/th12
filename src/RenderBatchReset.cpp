#include "RenderBatch.hpp"
#include "RenderBatchReset.hpp"

namespace
{
// The resetter observes the second buffer's base and end cells, but does not
// establish its element type. Keep its storage as bytes in this partial view.
struct RenderBatchBuffersView
{
    unsigned char unknown000[0x4b56a0];
    unsigned int quadCount;
    RenderVertex vertices[0x20000];
    RenderVertex *nextVertex, *batchStart;
    unsigned int secondCount;
    unsigned char secondVertices[0x50000];
    unsigned char *secondNext, *secondStart;
};
typedef char RenderSecondCountOffset[(offsetof(RenderBatchBuffersView, secondCount) == 0x8356ac) ? 1 : -1];
typedef char RenderSecondBaseOffset[(offsetof(RenderBatchBuffersView, secondVertices) == 0x8356b0) ? 1 : -1];
typedef char RenderSecondNextOffset[(offsetof(RenderBatchBuffersView, secondNext) == 0x8856b0) ? 1 : -1];
}

void __cdecl ResetRenderBatchBuffers()
{
    RenderBatchBuffersView *self = reinterpret_cast<RenderBatchBuffersView *>(g_RenderBatch);
    self->nextVertex = self->vertices;
    self->batchStart = self->vertices;
    self->quadCount = 0;
    self->secondCount = 0;
    self->secondNext = self->secondVertices;
    self->secondStart = self->secondVertices;
}
