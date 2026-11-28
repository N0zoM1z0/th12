#include "SecondaryShotFactory.hpp"
#include "Random.hpp"
#include "AnimationVmBindings.hpp"
#include "SceneAnimationFactory.hpp"

// Actual independent data inputs; never execute this address-anchor image.
extern "C" int __stdcall SecondaryShotFactoryProbe(int operation,
    SecondaryActorReferencesView *owner,const CameraVector *position,
    SecondaryShotDescriptor *descriptor,int argument,RandomStateView *random,
    RenderBatchView *renderer,AnimationVmId id,void *file,int script,
    int layer,unsigned int flags)
{
    // Real independent lower-service receivers prevent this isolated image
    // from replacing their general contracts with fixed-global specializations.
    if(operation==1) return RandomNext32(random);
    if(operation==2) return FindAnimationVmById(renderer,id)!=NULL;
    if(operation==3) return CreateSceneAnimationVmId(file,script,layer,position,flags).value;
    return CreateSecondaryShot(owner,position,descriptor,argument);
}
