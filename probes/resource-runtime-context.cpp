#include "RuntimeCritical.hpp"
#include "ResourceFile.hpp"
#include "Archive.hpp"
#include "AnimationDocument.hpp"
void __cdecl TraceAnimationTexture(const char *,...);

// Real resource loading, generic lock inputs and escaping trace addresses.
// This diagnostic address-anchor executable is never run.
extern "C" void *__stdcall ResourceRuntimeProbe(int operation,MainRuntimeView *runtime,
    int index,const char *filename,unsigned int *size,int disk)
{
    switch(operation)
    {
    case 0:LeaveRuntimeCriticalSection(runtime,index);break;
    case 1:return reinterpret_cast<void *>(ArchiveTrace);
    case 2:return reinterpret_cast<void *>(TraceAnimationLoad);
    case 3:return reinterpret_cast<void *>(TraceAnimationTexture);
    default:return LoadResourceFile(filename,size,disk);
    }
    return 0;
}
