#include "StageSceneObjects.hpp"
// Ordinary independent calls keep object/layer receivers and mesh geometry
// dynamic. This diagnostic address-anchor image is never executed.
extern "C" int __stdcall StageSceneObjectsProbe(int operation,StageSceneStorageView *stage,
    StageMeshView *mesh,int layer,float x,float y,float width,float height)
{
    switch(operation)
    {
    case 0:return UpdateStageSceneStorage(stage);
    case 1:return UpdateStageSceneObjects(stage);
    case 2:return DrawStageSceneLayer(stage,layer);
    case 3:ResetStageMesh(mesh,x,y,width,height);break;
    case 4:return StageSceneUpdateCallback(stage);
    }
    return 0;
}
