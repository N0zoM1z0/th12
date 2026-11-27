#include "StageSceneDrawing.hpp"
#include "StageSceneObjects.hpp"
#include "SceneTransitionCreation.hpp"
#include "ChainRegistration.hpp"
#include "StageTween.hpp"

// Actual Stage draw/update/transition providers and independent real inputs.
// This diagnostic address-anchor image is never executed.
extern "C" int __stdcall StageExecutionDrawingProbe(int operation,StageSceneStorageView *stage,
    int kind,int duration,int value0,int value1,int value2,int priority,
    RenderBatchView *renderer,int layer,ChainElement *element,MainRuntimeView *runtime,float amount)
{
    switch(operation)
    {
    case 0:return DrawStageSceneStorage(stage);
    case 1:return DrawStageSceneOverlay(stage);
    case 2:return reinterpret_cast<int>(CreateStageTransition(kind,duration,value0,value1,value2,priority));
    case 3:return UpdateStageSceneStorage(stage);
    case 4:return DrawSceneAnimationLayer(renderer,layer);
    case 5:return g_ChainManager->ExecuteUpdateChain();
    case 6:return ExecuteDrawChain();
    case 7:return AddToUpdateChain(element,priority);
    case 8:ApplyStagePerspectiveCamera(&StageCamera(stage));break;
    case 9:SelectRuntimeCamera(runtime,layer);break;
    case 10:AddStageTimerOffset(&stage->timer35c0,amount);break;
    case 11:SetStageTimer(&stage->timer35c0,duration);break;
    default:return ExecuteStageSceneScript(stage);
    }
    return 0;
}
