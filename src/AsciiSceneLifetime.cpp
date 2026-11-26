#include "AsciiSceneLifetime.hpp"
#include "MainRuntime.hpp"
#include <new>
#include <string.h>

namespace
{
__forceinline void EnterAsciiChain()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        EnterCriticalSection(&g_MainRuntime.criticalSections[0]);
        ++g_MainRuntime.criticalDepth[0];
    }
}
__forceinline void LeaveAsciiChain()
{
    if (g_MainRuntime.flags & 0x8000)
    {
        LeaveCriticalSection(&g_MainRuntime.criticalSections[0]);
        --g_MainRuntime.criticalDepth[0];
    }
}
__forceinline void ReleaseAsciiFile(unsigned int index)
{
    AnimationDocumentView *&file =
        reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch)->files[index];
    if (file)
    {
        DestroyAnimationDocument(file);
        operator delete(file);
        file = 0;
    }
}
}

AsciiSceneView::AsciiSceneView()
{
    memset(this, 0, sizeof(*this));
    flags |= 2;
    scaleX = 1.0f;
    scaleY = 1.0f;
    mode = 1;
    alignment = 1;
    g_AsciiScene = this;
    selectedIndex = -1;
    unknown18f90 = 0;
    digits = 9;
}

unsigned int AsciiSceneView::AllocationSize() { return sizeof(*this); }

AsciiSceneView::~AsciiSceneView()
{
    ChainElement *element = updateChain;
    ChainManagerView *manager = g_ChainManager;
    if (element)
    {
        EnterAsciiChain();
        UnregisterChainElement(manager, element);
        LeaveAsciiChain();
    }
    element = drawChain;
    manager = g_ChainManager;
    if (element)
    {
        EnterAsciiChain();
        UnregisterChainElement(manager, element);
        LeaveAsciiChain();
    }
    element = overlayChain;
    manager = g_ChainManager;
    if (element)
    {
        EnterAsciiChain();
        UnregisterChainElement(manager, element);
        LeaveAsciiChain();
    }
    ReleaseAsciiFile(2);
    ReleaseAsciiFile(0);
    g_AsciiScene = 0;
}
