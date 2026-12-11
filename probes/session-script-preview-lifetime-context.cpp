#include "SessionScriptPreview.hpp"
#include "ScriptTestDrawing.hpp"
#include "ChainRegistration.hpp"
#include "AnimationDocument.hpp"
#include "MainRuntimeMode.hpp"
#include <new>

extern "C" int __stdcall SessionScriptPreviewLifetimeProbe(int operation,
    SessionScriptPreviewView *owner, SecondaryProgramView *program,
    ChainElement *element, ChainManagerView *manager, int priority,
    AnimationDocumentView *document, RuntimeWorkerView *worker, MainRuntimeView *runtime)
{
    switch (operation)
    {
    case 0: return reinterpret_cast<int>(CreateSessionScriptPreview());
    case 1: return reinterpret_cast<int>(new (owner) SessionScriptPreviewView);
    case 2: owner->~SessionScriptPreviewView(); return 0;
    case 3: return InitializeSessionScriptPreview(owner);
    case 4: return reinterpret_cast<int>(DestroyAndFreeSessionScriptPreview(owner));
    case 5: DeleteSessionScriptPreview(owner); return 0;
    case 6: return reinterpret_cast<int>(DestroyAndFreePreviewProgram(program));
    case 7: return SessionScriptPreviewUpdateCallback(owner);
    case 8: return SessionScriptPreviewDrawCallback(owner);
    case 9: return AddToUpdateChain(element, priority);
    case 10: return AddToDrawChain(element, priority);
    case 11: UnregisterChainElement(manager, element); return 0;
    case 12: DestroyAnimationDocument(document); return 0;
    case 13: worker->Stop(); return 0;
    default: SetNextRuntimeMode(runtime, priority); return 0;
    }
}
