#include "ReplaySessionLifetime.hpp"
#include "MainRuntime.hpp"
#include <new>

namespace
{
__forceinline void EnterReplayChain()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
}
__forceinline void LeaveReplayChain()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}
}

ReplaySessionView::~ReplaySessionView()
{
    operator delete(metadata);
    for (int i = 0; i < 8; ++i) ClearInputChannel(i);
    operator delete(payload);
    payload = 0;
    for (int i = 0; i < 8; ++i)
    {
        operator delete(channelBuffers[i]);
        channelBuffers[i] = 0;
    }
    ChainElement *element = updateChain;
    if (element)
    {
        ChainManagerView *manager = g_ChainManager;
        EnterReplayChain();
        UnregisterChainElement(manager, element);
        LeaveReplayChain();
    }
    element = auxiliaryChain;
    if (element)
    {
        ChainManagerView *manager = g_ChainManager;
        EnterReplayChain();
        UnregisterChainElement(manager, element);
        LeaveReplayChain();
    }
    element = drawChain;
    if (element)
    {
        ChainManagerView *manager = g_ChainManager;
        EnterReplayChain();
        UnregisterChainElement(manager, element);
        LeaveReplayChain();
    }
    if (this == g_ReplaySession) g_ReplaySession = 0;
}
