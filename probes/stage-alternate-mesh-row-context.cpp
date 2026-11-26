#include "StageSceneAlternateMeshRow.hpp"

// Independent dynamic service calls preserve their genuine inputs under LTCG.
// This diagnostic address-anchor image is never executed.
extern "C" unsigned int __stdcall StageAlternateMeshRowProbe(int operation,
    int columns,void *file,int script,int layer,const CameraVector *position,
    unsigned int flags,RenderBatchView *renderer,AnimationVmId id)
{
    switch(operation)
    {
    case 0:return CreateAlternateStageMeshRow(columns).value;
    case 1:return CreateSceneAnimationVmId(file,script,layer,position,flags).value;
    case 2:return reinterpret_cast<unsigned int>(FindAnimationVmById(renderer,id));
    }
    return 0;
}
