#include "StageSceneObjects.hpp"
// Actual reset -> publication plus an independent publication call. All mesh
// dimensions and geometry stay dynamic. This diagnostic image is never run.
extern "C" void __stdcall StageSceneMeshProbe(int operation,StageMeshView *mesh,
    float x,float y,float width,float height)
{
    if(operation)PublishStageMesh(mesh);
    else ResetStageMesh(mesh,x,y,width,height);
}
