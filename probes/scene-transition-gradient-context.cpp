#include "SceneTransitionGradient.hpp"
#include "RenderBatch.hpp"

extern "C" void __stdcall SceneTransitionGradientProbe(const SceneTransitionRectangle *rectangle,
    unsigned int topLeft, unsigned int topRight, unsigned int bottomLeft, unsigned int bottomRight,
    RenderBatchView *batch, int operation)
{
    if (operation == 0)
        DrawSceneTransitionGradient(rectangle, topLeft, topRight, bottomLeft, bottomRight);
    else if (operation == 1)
        DrawSceneTransitionRectangle(rectangle, topLeft);
    else
        FlushRenderBatch(batch);
}
