#include "SessionReferencesReset.hpp"
#include "AnimationVmBindings.hpp"

extern "C" int __stdcall AnimationVmEventsProbe(int,AnimationVmId,short,RenderBatchView *);
extern "C" int __stdcall AnimationVmBindingsProbe(int,RenderBatchView *,unsigned int *,
    AnimationVmView *,const CameraVector *);
extern "C" void __stdcall SessionHostCountersProbe(void *,int,int,int);

// Independent actual event/lookup/host inputs and the two real reset owners.
// Never execute this diagnostic address-anchor image.
extern "C" int __stdcall SessionReferencesResetProbe(int operation,
    SessionReferencesLifetimePrefixView *references,int kind,AnimationVmId id,
    short event,RenderBatchView *renderer,unsigned int *idSlot,AnimationVmView *vm,
    const CameraVector *position,void *host,int active,int fragments)
{
    switch(operation)
    {
    case 0:ResetScriptViewerReferences();break;
    case 1:ClearSessionReferenceEmitterAnimations(references);break;
    case 2:return AnimationVmEventsProbe(kind,id,event,renderer);
    case 3:return AnimationVmBindingsProbe(kind,renderer,idSlot,vm,position);
    default:SessionHostCountersProbe(host,active,fragments,kind);break;
    }
    return 0;
}
