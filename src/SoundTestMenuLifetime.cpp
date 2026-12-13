#include "SoundTestMenuLifetime.hpp"
#include "SessionHostState.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "MainRuntime.hpp"
#include "ChainRegistration.hpp"
#include "SoundEffectEnqueue.hpp"
#include <new>
#include <string.h>

extern const char *g_SessionHostAssetTables[8][16];
extern unsigned int g_StageVariant;

namespace
{
struct SoundTestChainElement : ChainElement
{
    SoundTestChainElement()
    {
        flags &= ~1u;
        callback = 0;
        unknown0c = 0;
        auxiliaryCallback = 0;
        priority = 0;
        link.element = this;
        link.next = 0;
        link.previous = 0;
    }
};
__forceinline ChainElement *MakeChain(ChainCallback callback, SoundTestMenuView *menu)
{
    ChainElement *element = new SoundTestChainElement;
    element->flags |= 3u;
    element->SetCallback(callback);
    element->context = menu;
    return element;
}
__forceinline void RemoveChain(ChainElement *element)
{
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
}
}

SoundTestMenuView::SoundTestMenuView()
{
    memset(this, 0, sizeof(*this));
    stateFlags |= 2u;
    g_SoundTestMenu = this;
}

int SoundTestMenuView::RegisterTasks()
{
    g_SessionHostAssetTable = g_SessionHostAssetTables[0];
    g_StageVariant = 0;
    g_NextStageVariant = 0;
    ChainElement *element = MakeChain(SoundTestUpdateCallback, this);
    AddToUpdateChain(element, 7);
    updateChain = element;
    element = MakeChain(SoundTestDrawCallback, this);
    AddToDrawChain(element, 68);
    drawChain = element;
    return 0;
}

SoundTestMenuView::~SoundTestMenuView()
{
    RemoveChain(updateChain);
    RemoveChain(drawChain);
    g_SoundTestMenu = 0;
    RequestSoundEffectStop(-1);
    // The contained RuntimeWorkerView destructor stops its live worker.
}

SoundTestMenuView *__cdecl CreateSoundTestMenu()
{
    SoundTestMenuView *menu = new SoundTestMenuView;
    if (menu->RegisterTasks())
    {
        delete menu;
        return 0;
    }
    return menu;
}
