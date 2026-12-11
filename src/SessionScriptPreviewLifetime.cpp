#include <stdlib.h>
extern "C" __declspec(nothrow) void __cdecl free(void *);
#include "SessionScriptPreview.hpp"
#include "ScriptTestDrawing.hpp"
#include "ChainRegistration.hpp"
#include "MainRuntime.hpp"
#include "AnimationDocument.hpp"
#include <new>
#include <string.h>
#include <stdlib.h>

namespace
{
struct PreviewChainElement : ChainElement
{
    PreviewChainElement()
    {
        flags &= ~1u;
        callback = 0; unknown0c = 0; auxiliaryCallback = 0;
        priority = 0;
        link.element = this; link.next = 0; link.previous = 0;
    }
};
__forceinline ChainElement *MakePreviewChain(ChainCallback callback, void *owner)
{
    ChainElement *element = new PreviewChainElement;
    element->flags |= 3u;
    element->SetCallback(callback);
    element->context = owner;
    return element;
}
__forceinline void RemovePreviewChain(ChainElement *element)
{
    ChainManagerView *manager = g_ChainManager;
    if (!element) return;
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
__forceinline void ReleasePreviewDocument(int index)
{
    AnimationDocumentView *&slot = reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch)->files[index];
    AnimationDocumentView *file = slot;
    if (file)
    {
        DestroyAnimationDocument(file);
        operator delete(slot);
        slot = 0;
    }
}
}

SessionScriptPreviewView::SessionScriptPreviewView()
{
    memset(this, 0, sizeof(*this));
    stateFlags |= 2u;
    g_SessionScriptPreview = this;
}

SessionScriptPreviewView::~SessionScriptPreviewView()
{
    ClearSessionFileNameList(reinterpret_cast<SessionFileNameListView *>(this));
    RemovePreviewChain(updateChain);
    RemovePreviewChain(drawChain);
    if (data)
    {
        free(data);
        data = 0;
    }
    if (program)
    {
        delete program;
        program = 0;
    }
    if (manager)
    {
        delete manager;
        manager = 0;
    }
    ReleasePreviewDocument(6);
    ReleasePreviewDocument(5);
    g_SessionScriptPreview = 0;
    // The automatic worker member stops last.
}

int __fastcall SessionScriptPreviewUpdateCallback(void *context)
{
    return static_cast<SessionScriptPreviewView *>(context)->Update();
}
int __fastcall SessionScriptPreviewDrawCallback(void *context)
{
    return DrawScriptTest(static_cast<ScriptTestDrawingView *>(context));
}

int __stdcall InitializeSessionScriptPreview(SessionScriptPreviewView *owner)
{
    ChainElement *element = MakePreviewChain(SessionScriptPreviewUpdateCallback, owner);
    AddToUpdateChain(element, 5);
    owner->updateChain = element;
    element = MakePreviewChain(SessionScriptPreviewDrawCallback, owner);
    AddToDrawChain(element, 46);
    owner->drawChain = element;
    return 0;
}

SessionScriptPreviewView *__cdecl CreateSessionScriptPreview()
{
    SessionScriptPreviewView *owner = new SessionScriptPreviewView;
    if (InitializeSessionScriptPreview(owner))
    {
        delete owner;
        return 0;
    }
    return owner;
}

SessionScriptPreviewView *__stdcall DestroyAndFreeSessionScriptPreview(SessionScriptPreviewView *owner)
{
    owner->~SessionScriptPreviewView();
    operator delete(owner);
    return owner;
}

void __stdcall DeleteSessionScriptPreview(SessionScriptPreviewView *owner)
{
    delete owner;
}

SecondaryProgramView *__stdcall DestroyAndFreePreviewProgram(SecondaryProgramView *program)
{
    program->~SecondaryProgramView();
    operator delete(program);
    return program;
}
