#include "RenderBatchCursor.hpp"

extern "C" RenderVertex *__stdcall RenderBatchCursorProbe(int operation,
    RenderBatchView *renderer, SceneAnimationVmView *vm, RenderVertex *vertices, int count)
{
    switch (operation)
    {
    case 0: return ReserveRenderQuad(renderer);
    case 1: UndoRenderQuadReservation(renderer); break;
    default: FillSceneAnimationVertexColors(vm, vertices, count); break;
    }
    return renderer->nextVertex;
}
