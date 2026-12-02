#include <stdlib.h>
// Real CRT contract, visible before the automatic VM destructor is parsed.
extern "C" __declspec(nothrow) void __cdecl free(void *);
#include "ScriptViewerLifetime.hpp"
#include "SessionHostLifetime.hpp"
#include "SessionReferencesLifetime.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SessionRetainedPoolLifetime.hpp"
#include "SessionLowerCleanup.hpp"
#include "MainRuntime.hpp"
#include <new>

namespace
{
__forceinline void RemoveViewerChain(ChainElement *element)
{
    ChainManagerView *manager=g_ChainManager;
    if (!element) return;
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
    UnregisterChainElement(manager,element);
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}
template<class T,class Prefix> __forceinline void DeleteViewerOwner(Prefix *const &published)
{
    T *owner=reinterpret_cast<T *>(published);
    if (owner)
    {
        owner->~T();
        ::operator delete(owner);
    }
}
}

void ScriptViewerLifetimeView::ClearScriptNames()
{
    if (scriptNames)
    {
        for (int i=0;i<scriptNameCount;++i)
        {
            char *name=scriptNames[i];
            if (name)
            {
                free(name);
                scriptNames[i]=0;
            }
        }
        if (scriptNames)
        {
            free(scriptNames);
            scriptNames=0;
        }
        scriptNames=0;
    }
}

ScriptViewerLifetimeView::~ScriptViewerLifetimeView()
{
    ClearScriptNames();
    RemoveViewerChain(updateChain);
    RemoveViewerChain(drawChain);
    DeleteViewerOwner<SessionHostStorageView>(g_SessionOwner43e4);
    DeleteViewerOwner<SessionReferencesLifetimePrefixView>(g_SecondaryActorReferences);
    DeleteViewerOwner<SessionActorFilesStorageView>(g_SecondaryActorFiles);
    SecondaryMasterView *master=g_SecondaryMaster;
    if (master)
    {
        DestroySecondaryMaster(master);
        ::operator delete(master);
    }
    DeleteViewerOwner<SessionVmOwner43c4View>(g_SessionOwner43c4);
    DeleteViewerOwner<SessionRetainedPoolStorageView>(g_SessionRetainedPool);
    DeleteViewerOwner<SessionVmOwner4524PrefixView>(g_SessionOwner4524);
    g_ScriptViewer=0;
}
