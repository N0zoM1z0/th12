#include "SceneRawPrimitiveDrawing.hpp"

extern "C" int __stdcall SceneRawPrimitiveDrawingProbe(RenderBatchView *renderer,
    AnimationVmView *vm, const RenderVertex *quad, const SceneTransitionVertex *vertices,
    unsigned int count, int operation)
{
    switch (operation)
    {
    case 0: return SubmitSceneAnimationQuad(renderer, vm, quad);
    case 1: return DrawSceneDiffuseStrip(renderer, vm, vertices, count);
    case 2: return DrawSceneDiffuseFan(renderer, vm, vertices, count);
    case 3: ApplyAnimationVmDrawState(renderer, vm); break;
    case 4: return AppendRenderQuad(renderer, quad);
    default: FlushRenderBatch(renderer); break;
    }
    return 0;
}
