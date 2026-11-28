#include "SecondaryEffectFactory.hpp"
#include "StageSceneMeshConstruction.hpp"
#include "Random.hpp"
#include <new>

extern "C" unsigned int __stdcall SecondaryEffectFactoryProbe(int operation,int type,
    const CameraVector *position,SecondaryEffectDescriptor *descriptor,
    void *file,int script,int layer,unsigned int flags,RenderBatchView *renderer,AnimationVmId id,
    StageScriptMesh *mesh,int rows,int columns,RandomStateView *random)
{
    switch(operation)
    {
    case 1:
        descriptor->initialize=reinterpret_cast<SecondaryEffectInitializationCallback>(InitializeSecondaryTrailEffect);
        descriptor->update=UpdateSecondaryTrailEffect;descriptor->draw=DrawSecondaryTrailEffect;
        descriptor->release=ReleaseSecondaryTrailEffect;descriptor->event=HandleSecondaryTrailEvent;
        return 0;
    case 2:return CreateSceneAnimationVmId(file,script,layer,position,flags).value;
    case 3:return FindAnimationVmById(renderer,id)!=NULL;
    case 4:new(mesh) StageScriptMesh(rows,columns);return 0;
    case 5:return RandomNext32(random);
    default:return CreateSecondaryRetainedEffect(type,position).value;
    }
}
