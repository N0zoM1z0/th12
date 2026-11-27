#include "StageSceneControl.hpp"
#include "ChainRegistration.hpp"

extern "C" void *__stdcall StageResourcesProbe(int,StageSceneStorageView *,
    const char *,unsigned int *,int,int);

// Retain independent logical registration inputs alongside the actual resource
// graph. No private argument registers are imposed by this diagnostic caller.
extern "C" void *__stdcall StageResourcesRegistrationProbe(int operation,
    StageSceneStorageView *stage,const char *filename,unsigned int *size,
    int diskMode,int index,ChainElement *element,int priority)
{
    if(operation==10){AddToUpdateChain(element,priority);return element;}
    if(operation==11){AddToDrawChain(element,priority);return element;}
    return StageResourcesProbe(operation,stage,filename,size,diskMode,index);
}
