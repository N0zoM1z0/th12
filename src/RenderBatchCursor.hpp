#pragma once
#include "RenderBatch.hpp"
#include "SceneAnimationVm.hpp"

// Independent native batch-cursor and vertex color operations. Capacity
// management belongs to the caller, as in the original inline paths.
RenderVertex *__stdcall ReserveRenderQuad(RenderBatchView *renderer);
void __stdcall UndoRenderQuadReservation(RenderBatchView *renderer);
int __stdcall FillSceneAnimationVertexColors(SceneAnimationVmView *vm, RenderVertex *vertices, int count);

typedef char RenderBatchCursorLayout[(offsetof(RenderVertex, color) == 0x10 &&
    offsetof(SceneAnimationVmView, color) == 0x3bc) ? 1 : -1];
