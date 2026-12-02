#include "RuntimeSessionUpdate.hpp"
#include "RuntimeSessionScore.hpp"
#include "SessionHostEvents.hpp"
#include "SessionReferencesReset.hpp"
#include "AnimationVmBindings.hpp"
#include "MainRuntime.hpp"

extern "C" void __stdcall RuntimeSessionScoreProbe(int,SessionSettingsPrefixView *,int,
    SessionHostStorageView *,int,int,const CameraVector *,unsigned int);
extern "C" int __stdcall RuntimeSessionUpdateProbe(int,RuntimeSessionUpdateView *,ChainElement *,int,
    SessionReferencesLifetimePrefixView *,int,AnimationVmId,short,RenderBatchView *,unsigned int *,
    AnimationVmView *,const CameraVector *,void *,int,int,RuntimeWorkerView *,MainRuntimeView *,int,
    StageTimerView *,int);

// Actual update caller and both existing independent provider roots. All inputs
// feed real logical operations; this diagnostic address-anchor image never runs.
extern "C" int __stdcall RuntimeSessionScoreCallerProbe(int operation,
    RuntimeSessionUpdateView *session,ChainElement *element,int resetOperation,
    SessionReferencesLifetimePrefixView *references,int kind,AnimationVmId id,short event,
    RenderBatchView *renderer,unsigned int *idSlot,AnimationVmView *vm,const CameraVector *position,
    void *host,int active,int fragments,RuntimeWorkerView *worker,MainRuntimeView *runtime,int mode,
    StageTimerView *timer,int frame,SessionSettingsPrefixView *settings,unsigned int flags)
{
    if(operation==0)
    {
        RuntimeSessionScoreProbe(resetOperation,settings,active,
            static_cast<SessionHostStorageView *>(host),kind,fragments,position,flags);
        return 0;
    }
    return RuntimeSessionUpdateProbe(operation-1,session,element,resetOperation,references,kind,id,event,
        renderer,idSlot,vm,position,host,active,fragments,worker,runtime,mode,timer,frame);
}
