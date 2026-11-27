#include "RuntimeCritical.hpp"
#include <assert.h>
#include <string.h>

int main()
{
    MainRuntimeView runtime;memset(&runtime,0,sizeof(runtime));
    for(int i=0;i<12;++i)InitializeCriticalSection(&runtime.criticalSections[i]);
    const int indices[]={0,2,10};
    for(int n=0;n<3;++n)
    {
        int index=indices[n];CRITICAL_SECTION &section=runtime.criticalSections[index];
        EnterCriticalSection(&section);EnterCriticalSection(&section);runtime.criticalDepth[index]=2;
        runtime.flags=0x55;LeaveRuntimeCriticalSection(&runtime,index);
        assert(runtime.criticalDepth[index]==2 && section.RecursionCount==2 && runtime.flags==0x55);
        runtime.flags|=0x8000;LeaveRuntimeCriticalSection(&runtime,index);
        assert(runtime.criticalDepth[index]==1 && section.RecursionCount==1);
        LeaveRuntimeCriticalSection(&runtime,index);
        assert(!runtime.criticalDepth[index] && !section.RecursionCount && runtime.flags==0x8055);
    }
    for(int i=0;i<12;++i){assert(!runtime.criticalDepth[i]);DeleteCriticalSection(&runtime.criticalSections[i]);}
    return 0;
}
