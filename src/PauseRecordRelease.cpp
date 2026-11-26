#include "PauseRecordRelease.hpp"
#include "Chain.hpp"
#include "MainRuntime.hpp"

namespace
{
struct PauseRecordReleaseView
{
    unsigned char unknown000[0x0c];
    ChainElement *element;
};
}

void __stdcall ReleasePauseRecordTiming(PauseRecordTimingView *self)
{
    ChainElement *element = reinterpret_cast<PauseRecordReleaseView *>(self)->element;
    ChainManagerView *manager = g_ChainManager;
    if (element)
    {
        if (g_MainRuntime.flags & 0x8000)
        {
            EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
            ++g_MainRuntime.criticalDepth[0];
        }
        UnregisterChainElement(manager, element);
        if (g_MainRuntime.flags & 0x8000)
        {
            LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
            --g_MainRuntime.criticalDepth[0];
        }
    }
    g_PauseRecordTiming = 0;
}
