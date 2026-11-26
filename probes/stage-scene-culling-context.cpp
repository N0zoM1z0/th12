#include "StageSceneObjects.hpp"
// Independent logical inputs and the actual layer caller. This diagnostic
// address-anchor image is never executed.
extern "C" int __stdcall StageSceneCullingProbe(int operation,StageSceneStorageView *stage,
    const StageSceneObjectView *object,const CameraVector *offset,float distanceSquared,
    StagePerspectiveCameraView *camera,int layer)
{
    if(operation==0)return CullStageSceneObject(object,offset,distanceSquared,camera);
    if(operation==1)return DrawStageSceneLayer(stage,layer);
    ApplyStagePerspectiveCamera(camera);return 0;
}
