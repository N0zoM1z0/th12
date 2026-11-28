#include "SecondaryContactClassification.hpp"
#include "SecondaryContact.hpp"

extern "C" unsigned int __stdcall SecondaryContactProbe(int,
    SecondaryActorReferencesView *,RenderBatchView *,unsigned int,
    SceneAnimationFileView *,int,int,const CameraVector *,unsigned int);

// Keep actual classifier and lower contracts independently callable. This
// address-anchor diagnostic image is never executed.
extern "C" int __stdcall SecondaryContactClassificationProbe(int operation,
    const CameraVector *position,float radius,SecondaryActorReferencesView *owner,
    RenderBatchView *renderer,unsigned int id,SceneAnimationFileView *file,
    int script,int layer,unsigned int flags)
{
    if(!operation) return ClassifySecondaryContact(position,radius);
    return SecondaryContactProbe(operation-1,owner,renderer,id,file,script,layer,position,flags);
}
