#include "ScriptViewerUpdate.hpp"
#include "StageSceneStorage.hpp"
#include "SecondaryActorFactory.hpp"
#include "SecondaryActorStateUpdate.hpp"

extern "C" int __stdcall ScriptViewerUpdateProbe(int,ScriptViewerLifetimeView *,
    ChainElement *,RuntimeWorkerView *,RuntimeWorkerRoutine,void *,MainRuntimeView *,
    int,MenuSelectionView *,int,SessionTaskChainsPrefixView *,StageSceneStorageView *);
extern "C" unsigned int __stdcall SecondaryActorFactoryProbe(int,const char *,
    const SecondaryActorCreationParameters *,SecondaryActorStateView *);

// Retain independent actual factory/state inputs and the viewer callback graph.
// Never execute this diagnostic address-anchor image.
extern "C" unsigned int __stdcall ScriptViewerUpdateFactoryProbe(int operation,
    ScriptViewerLifetimeView *viewer,ChainElement *element,RuntimeWorkerView *worker,
    RuntimeWorkerRoutine routine,void *context,MainRuntimeView *runtime,int mode,
    MenuSelectionView *selection,int amount,SessionTaskChainsPrefixView *owner,
    StageSceneStorageView *stage,const char *name,
    const SecondaryActorCreationParameters *parameters,SecondaryActorStateView *state)
{
    if(operation==11) return SecondaryActorFactoryProbe(mode,name,parameters,state);
    return ScriptViewerUpdateProbe(operation,viewer,element,worker,routine,context,
        runtime,mode,selection,amount,owner,stage);
}
