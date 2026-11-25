#include "SecondaryMasterLifecycle.hpp"
#include "AnimationDocument.hpp"
#include "MainRuntime.hpp"
#include <new>

namespace
{
__forceinline void UnregisterMasterChain(ChainElement *element)
{
    ChainManagerView *manager = g_ChainManager;
    if (!element)
        return;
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

void __stdcall DestroySecondaryMaster(SecondaryMasterView *self)
{
    PrepareSecondaryMasterDestruction(self);
    UnregisterMasterChain(self->updateChain);
    UnregisterMasterChain(self->drawChain);

    // Native reloads program for every cell, and dereferences it before the
    // later program-null test. Do not cache it or insert a null-program guard.
    for (int offset = 0x0c; offset < 0x8c; offset += 4)
    {
        SecondaryProgramView *program = self->program;
        void *entry = *reinterpret_cast<void **>(reinterpret_cast<char *>(program) + offset);
        if (entry)
            free(entry);
    }
    SecondaryProgramView *program = self->program;
    if (program)
        delete program;
    self->program = 0;

    // TH12 always releases these four slots; TH11's stage-flag guard is absent.
    unsigned int index = 8;
    int offset = 0x4b50e0;
    int remaining = 4;
    do
    {
        if (static_cast<int>(index) >= 0 && index < 32)
        {
            unsigned char *base = reinterpret_cast<unsigned char *>(g_RenderBatch);
            AnimationDocumentView **slot = reinterpret_cast<AnimationDocumentView **>(base + offset);
            AnimationDocumentView *file = *slot;
            if (file)
            {
                DestroyAnimationDocument(file);
                ::operator delete(*slot);
                *slot = 0;
            }
        }
        offset += 4;
        ++index;
        --remaining;
    } while (remaining);
    g_SecondaryMaster = 0;
}
