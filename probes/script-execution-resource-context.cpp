#include "SecondaryProgramExtension.hpp"
#include "SecondaryScriptInterpreter.hpp"
#include "AnimationDocument.hpp"

// Actual resource/program -> scheduler -> interpreter -> frame/thread graph.
// Internal execution helpers have no additional diagnostic entry arms.
// This address-anchor image is never executed.
extern "C" int __stdcall ScriptExecutionResourceProbe(SecondaryManager *manager,
    float delta,int operation,const char *filename,const char *entry,
    SecondaryProgramWithExtensions **program,RenderBatchView *renderer,int index)
{
    switch(operation)
    {
    case 0:
        *program=new SecondaryProgramWithExtensions;
        (*program)->LoadFile(filename);
        manager->Initialize(*program,entry);
        return UpdateSecondaryScripts(manager,delta);
    case 1:return UpdateSecondaryScripts(manager,delta);
    case 2:return BeginLoadAnimationDocument(renderer,filename,index)!=0;
    case 3:delete *program;*program=0;break;
    }
    return 0;
}
