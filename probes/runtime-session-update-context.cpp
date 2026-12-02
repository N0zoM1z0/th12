#include "RuntimeSessionUpdate.hpp"
#include "SessionReferencesReset.hpp"
#include "ScriptViewerUpdate.hpp"
#include "StageTween.hpp"
#include "AnimationVmBindings.hpp"

extern "C" int __stdcall SessionReferencesResetProbe(int,
    SessionReferencesLifetimePrefixView *,int,AnimationVmId,short,RenderBatchView *,
    unsigned int *,AnimationVmView *,const CameraVector *,void *,int,int);

// Actual registered callback escape plus independent existing provider inputs.
// This diagnostic address-anchor image is never executed.
extern "C" int __stdcall RuntimeSessionUpdateProbe(int operation,
    RuntimeSessionUpdateView *session,ChainElement *element,int resetOperation,
    SessionReferencesLifetimePrefixView *references,int kind,AnimationVmId id,
    short event,RenderBatchView *renderer,unsigned int *idSlot,AnimationVmView *vm,
    const CameraVector *position,void *host,int active,int fragments,
    RuntimeWorkerView *worker,MainRuntimeView *runtime,int mode,StageTimerView *timer,int frame)
{
    switch(operation)
    {
    case 0:
        element->SetCallback(RuntimeSessionUpdateCallback);element->context=session;
        return element->callback(element->context);
    case 1:return session->Update();
    case 2:SuspendScriptViewerReferences();break;
    case 3:worker->Stop();break;
    case 4:SetNextRuntimeMode(runtime,mode);break;
    case 5:SetStageTimer(timer,frame);break;
    case 6:return AdvanceStageTimer(timer);
    case 7:ClearSessionOwnedNodes();break;
    default:return SessionReferencesResetProbe(resetOperation,references,kind,id,event,
        renderer,idSlot,vm,position,host,active,fragments);
    }
    return 0;
}
