#include "RuntimeSessionStartQueries.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <limits.h>
#include <string.h>

MainRuntimeView g_MainRuntime;

int main()
{
    struct Storage
    {
        unsigned int before;
        RuntimeSessionStartView session;
        unsigned int after;
    } storage;
    memset(&storage,0xa5,sizeof(storage));
    const int modes[]={INT_MIN,-1,0,1,2,3,INT_MAX};
    const unsigned int words[]={0,1,2,0x80000000u,0xffffffffu,0x12345678u};
    for(unsigned int i=0;i<sizeof(modes)/sizeof(*modes);++i)
    {
        storage.session.mode=modes[i];
        Storage saved;
        memcpy(&saved,&storage,sizeof(storage));
        assert(GetRuntimeSessionStartMode(&storage.session)==modes[i]);
        assert(!memcmp(&storage,&saved,sizeof(storage)));
    }
    for(unsigned int i=0;i<sizeof(words)/sizeof(*words);++i)
    {
        memset(&g_MainRuntime,0x5a,sizeof(g_MainRuntime));
        memcpy(reinterpret_cast<unsigned char *>(&g_MainRuntime)+
            offsetof(RuntimeSessionStartMainView,newSession),words+i,4);
        MainRuntimeView saved;
        memcpy(&saved,&g_MainRuntime,sizeof(saved));
        assert(GetRuntimeNewSessionValue()==words[i]);
        assert(IsRuntimeNewSessionValueClear()==(words[i]==0));
        assert(!memcmp(&g_MainRuntime,&saved,sizeof(saved)));
    }
    return 0;
}
