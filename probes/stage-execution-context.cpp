#include "StageSceneScript.hpp"

// Actual Stage update/script/mesh graph with independent logical inputs.
// This address-anchor diagnostic image is never executed.
extern "C" int __stdcall StageExecutionProbe(int operation,StageSceneStorageView *stage,
    StageMeshView *mesh,float x,float y,float width,float height)
{
    switch(operation)
    {
    case 0:return UpdateStageSceneStorage(stage);
    case 1:return UpdateStageSceneObjects(stage);
    case 2:return ExecuteStageSceneScript(stage);
    case 3:ResetStageMesh(mesh,x,y,width,height);break;
    case 4:PublishStageMesh(mesh);break;
    }
    return 0;
}
