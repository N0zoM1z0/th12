#include "SecondaryContact.hpp"
#include "SceneAnimationFactory.hpp"
#include "AnimationVmBindings.hpp"
#include "SoundEffectEnqueue.hpp"

// Actual independent lower inputs preserve the generic factory, renderer/ID,
// binding and sound contracts. This address-anchor image is never executed.
extern "C" unsigned int __stdcall SecondaryContactProbe(int operation,
    SecondaryActorReferencesView *self,RenderBatchView *renderer,unsigned int id,
    SceneAnimationFileView *file,int script,int layer,const CameraVector *position,unsigned int flags)
{
    switch(operation)
    {
    case 0: EnterSecondaryContactState(self);break;
    case 1: return CreateSceneAnimationVmId(file,script,layer,position,flags).value;
    case 2: return reinterpret_cast<unsigned int>(FindAnimationVmById(renderer,AnimationVmId(id)));
    case 3: file->BindScript(&reinterpret_cast<SecondaryContactOwnerView *>(self)->vm,script);break;
    case 4: QueueMenuSound(script);break;
    }
    return 0;
}
