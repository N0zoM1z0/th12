#include "ScriptViewerUpdate.hpp"
#include "StageSceneStorage.hpp"

extern "C" void *__stdcall ScriptViewerCreationProbe(int,
    ScriptViewerLifetimeView *,StageSceneStorageView *,RuntimeWorkerView *);

// Actual callback-address escape and independent helper/provider inputs.
// This diagnostic address-anchor image is never executed.
extern "C" int __stdcall ScriptViewerUpdateProbe(int operation,
    ScriptViewerLifetimeView *viewer,ChainElement *element,RuntimeWorkerView *worker,
    RuntimeWorkerRoutine routine,void *context,MainRuntimeView *runtime,int mode,
    MenuSelectionView *selection,int amount,SessionTaskChainsPrefixView *owner,
    StageSceneStorageView *stage)
{
    switch(operation)
    {
    case 0:
        element->SetCallback(ScriptViewerUpdateCallback);element->context=viewer;
        return element->callback(element->context);
    case 1:StartRuntimeWorker(worker,routine,context);break;
    case 2:SetNextRuntimeMode(runtime,mode);break;
    case 3:return MoveMenuSelection(selection,amount);
    case 4:SuspendScriptViewerOwner(owner);break;
    default:ScriptViewerCreationProbe(operation-5,viewer,stage,worker);break;
    }
    return 0;
}
