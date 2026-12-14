#include "RenderBatchCursor.hpp"

RenderVertex *__stdcall ReserveRenderQuad(RenderBatchView *renderer)
{
    RenderVertex *vertices = renderer->nextVertex;
    ++renderer->quadCount;
    renderer->nextVertex = vertices + 6;
    return vertices;
}

void __stdcall UndoRenderQuadReservation(RenderBatchView *renderer)
{
    --renderer->quadCount;
    renderer->nextVertex -= 6;
}

int __stdcall FillSceneAnimationVertexColors(SceneAnimationVmView *vm, RenderVertex *vertices, int count)
{
    if (count > 0)
    {
        do
        {
            vertices->color = vm->color;
            ++vertices;
        } while (--count);
    }
    return 0;
}
