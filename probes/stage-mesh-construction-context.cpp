#include "StageSceneMeshConstruction.hpp"
#include <new>
// Dynamic dimensions and actual callback address use retain ordinary owners.
// This diagnostic address-anchor image is never executed.
extern "C" int __stdcall StageMeshConstructionProbe(int operation,StageScriptMesh *mesh,
    SceneAnimationVmView *vm,StageSceneStorageView *stage,int rows,int columns)
{
    switch(operation)
    {
    case 0:new(mesh) StageScriptMesh(rows,columns);break;
    case 1:return StageMeshVmCallback(vm);
    case 2:return CreateStageMeshRow(columns).value;
    case 3:ResetStageMesh(mesh,-192,0,384,128);break;
    case 4:PublishStageMesh(mesh);break;
    case 5:return ExecuteStageSceneScript(stage);
    }
    return 0;
}
