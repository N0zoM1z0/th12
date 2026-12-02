#include <stdlib.h>
// Real CRT contract, visible before the automatic VM destructor is parsed.
extern "C" __declspec(nothrow) void __cdecl free(void *);
#include "ScriptViewerCreation.hpp"
#include "SessionHostLifetime.hpp"
#include "SessionReferencesLifetime.hpp"
#include "SessionActorFilesLifetime.hpp"
#include "SessionRetainedPoolLifetime.hpp"
#include "SessionLowerCleanup.hpp"
#include "MainRuntime.hpp"
#include "ChainRegistration.hpp"
#include <new>
#include <string.h>

namespace
{
struct ViewerChainElement : ChainElement
{
    ViewerChainElement()
    {
        flags &= ~1u;
        callback=0; unknown0c=0; auxiliaryCallback=0;
        priority=0; link.element=this; link.next=0; link.previous=0;
    }
};
__forceinline ChainElement *MakeViewerChain(ChainCallback callback,void *context)
{
    ChainElement *element=new ViewerChainElement;
    element->flags |= 3u;
    element->SetCallback(callback);
    element->context=context;
    return element;
}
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

ScriptViewerLifetimeView::ScriptViewerLifetimeView()
{
    memset(this,0,sizeof(*this));
    stateFlags |= 2u;
    g_ScriptViewer=reinterpret_cast<ScriptViewerStartupView *>(this);
}

int ScriptViewerLifetimeView::RegisterTasks()
{
    g_SessionHostAssetTable=g_SessionHostAssetTables[0];
    g_StageVariant=0;
    g_NextStageVariant=0;
    ChainElement *element=MakeViewerChain(ScriptViewerUpdateCallback,this);
    AddToUpdateChain(element,5);
    updateChain=element;
    element=MakeViewerChain(ScriptViewerDrawCallback,this);
    AddToDrawChain(element,46);
    drawChain=element;
    return 0;
}

ScriptViewerLifetimeView *__cdecl CreateScriptViewer()
{
    ScriptViewerLifetimeView *viewer=new ScriptViewerLifetimeView;
    if (viewer->RegisterTasks())
    {
        delete viewer;
        return 0;
    }
    return viewer;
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
