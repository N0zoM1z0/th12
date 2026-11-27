#include "SecondaryProgramExtension.hpp"
#include "AnimationDocument.hpp"

extern "C" int __stdcall ScriptResourcesProbe(int,SecondaryProgramWithExtensions *,
    void *,const char *,unsigned int *,int,int,SecondaryManager *,SecondaryStack *,int);

// BeginLoad's renderer is a real native input. Keep it independent of the global
// renderer used by Acquire; do not impose either owner's private register ABI.
extern "C" int __stdcall ScriptResourceAcquisitionProbe(int operation,
    SecondaryProgramWithExtensions *program,void *data,const char *name,
    unsigned int *size,int diskMode,int index,SecondaryManager *manager,
    SecondaryStack *stack,int value,RenderBatchView *renderer)
{
    if(operation==16)return BeginLoadAnimationDocument(renderer,name,index)!=0;
    return ScriptResourcesProbe(operation,program,data,name,size,diskMode,index,manager,stack,value);
}
