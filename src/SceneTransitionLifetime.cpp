#include "SceneTransition.hpp"
#include "MainRuntime.hpp"

namespace
{
__forceinline void Enter()
{
    if(g_MainRuntime.flags&0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
}
__forceinline void Leave()
{
    if(g_MainRuntime.flags&0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}
}

SceneTransitionView::~SceneTransitionView()
{
    ChainElement *element=updateChain;
    ChainManagerView *manager=g_ChainManager;
    if(element)
    {
        Enter();UnregisterChainElement(manager,element);Leave();
    }
    element=drawChain;manager=g_ChainManager;
    if(element)
    {
        Enter();UnregisterChainElement(manager,element);Leave();
    }
}

int __fastcall ReleaseSceneTransitionCallback(void *context)
{
    delete static_cast<SceneTransitionView *>(context);
    return 0;
}
