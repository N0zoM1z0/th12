#include "SecondaryProgramExtension.hpp"
#include "SecondaryScriptValues.hpp"
#include "ResourceFile.hpp"
#include "AnimationDocument.hpp"

// Actual resource/program/reference providers and independent logical inputs.
// This address-anchor diagnostic image is never executed.
extern "C" int __stdcall ScriptResourcesProbe(int operation,
    SecondaryProgramWithExtensions *program,void *data,const char *name,
    unsigned int *size,int diskMode,int index,SecondaryManager *manager,
    SecondaryStack *stack,int value)
{
    switch(operation)
    {
    case 0:return program->SecondaryProgramWithExtensions::LoadFile(name);
    case 1:return program->SecondaryProgramView::Install(data);
    case 2:return program->SecondaryProgramWithExtensions::ProcessExtension(data);
    case 3:return manager->Initialize(program,name);
    case 4:return manager->Select(program,name);
    case 5:return LoadResourceFile(name,size,diskMode)!=0;
    case 6:return AcquireAnimationDocument(index,name)!=0;
    case 7:return UpdateAnimationDocumentSlots();
    case 8:return BeginSecondaryStackFrame(stack,value);
    case 9:return EndSecondaryStackFrame(stack);
    case 10:return PushSecondaryValue(stack,static_cast<char>(value),data);
    case 11:return PopSecondaryValue(stack,static_cast<char>(value),data);
    case 12:return ReadSecondaryIntArgument(manager->current,index);
    case 13:static_cast<SecondaryValue *>(data)->real=ReadSecondaryFloatArgument(manager->current,index);break;
    case 14:*static_cast<SecondaryProgramWithExtensions **>(data)=new SecondaryProgramWithExtensions;break;
    case 15:delete program;break;
    }
    return 0;
}
