#include "SceneTransitionDrawing.hpp"
#include "RenderBatch.hpp"
#include "ChainRegistration.hpp"

// Actual callbacks plus independent logical rectangle/color and batch inputs.
// The address-anchor diagnostic is never executed.
extern "C" int __stdcall SceneTransitionDrawingProbe(int operation,SceneTransitionView *transition,
    const SceneTransitionRectangle *rectangle,unsigned int color,RenderBatchView *batch,
    ChainElement *element,int priority)
{
    ChainCallback callback=0;
    switch(operation)
    {
    case 0:DrawSceneTransitionRectangle(rectangle,color);return 0;
    case 1:callback=DrawSceneTransitionViewportCallback;break;
    case 2:callback=DrawSceneTransitionInsetCallback;break;
    case 3:callback=DrawSceneTransitionFullscreenCallback;break;
    case 4:callback=DrawSceneTransitionInsetSecondaryCallback;break;
    case 5:callback=DrawSceneTransitionAlternateCallback;break;
    default:FlushRenderBatch(batch);return 0;
    }
    element->SetCallback(callback);element->context=transition;
    AddToDrawChain(element,priority);
    return ExecuteDrawChain();
}
