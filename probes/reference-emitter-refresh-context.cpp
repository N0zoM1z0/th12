#include "ReferenceEmitterRefresh.hpp"
#include "AngleMath.hpp"
#include "SceneAnimationFactory.hpp"
extern "C" float __stdcall ReferenceEmitterRefreshProbe(SecondaryActorReferencesView *self,float angle)
{
    RefreshSecondaryReferenceEmitters(self);
    return NormalizeAngle(angle);
}
// Independent real factory inputs prevent constant-only refresh calls from
// specializing the shared factory's interface in this diagnostic context.
extern "C" AnimationVmId __stdcall ReferenceEmitterFactoryProbe(void *file,int script,
    int layer,const CameraVector *position,unsigned int flags)
{
    return CreateSceneAnimationVmId(file,script,layer,position,flags);
}
