#include "StageSceneDrawing.hpp"
#include "StageTween.hpp"
// Ordinary independent calls retain camera indices, timer amounts and layers.
// This address-anchor diagnostic image is never executed.
extern "C" int __stdcall StageSceneDrawingProbe(int operation,StageSceneStorageView *stage,
    StagePerspectiveCameraView *camera,MainRuntimeView *runtime,RenderBatchView *renderer,
    StageTimerView *timer,int value,float amount)
{
    switch(operation)
    {
    case 0:return DrawStageSceneStorage(stage);
    case 1:return DrawStageSceneOverlay(stage);
    case 2:ApplyStagePerspectiveCamera(camera);break;
    case 3:SelectRuntimeCamera(runtime,value);break;
    case 4:AddStageTimerOffset(timer,amount);break;
    case 5:return DrawSceneAnimationLayer(renderer,value);
    case 6:SetStageTimer(timer,value);break;
    }
    return 0;
}
