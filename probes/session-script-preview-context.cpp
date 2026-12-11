#include "SessionScriptPreview.hpp"
#include "RuntimeWorkerStart.hpp"
#include "SecondaryScriptCalls.hpp"
#include "SecondaryManagerLifecycle.hpp"
#include "ResourceFile.hpp"
#include "MainRuntimeMode.hpp"

// Independent genuine service inputs retain the full owners.
extern "C" int __stdcall SessionScriptPreviewProbe(int operation, SessionScriptPreviewView *owner,
    MenuSelectionView *selection, int amount, SecondaryManager *manager, float delta,
    SecondaryProgramView *program, const char *name, unsigned int *size, int disk,
    RuntimeWorkerView *worker, RuntimeWorkerRoutine routine, void *context)
{
    switch (operation)
    {
    case 0: return owner->Update();
    case 1: return LoadSessionScriptPreview();
    case 2: return SessionScriptPreviewLoadWorker();
    case 3: return MoveMenuSelection(selection, amount);
    case 4: return UpdateSecondaryScripts(manager, delta);
    case 5: return reinterpret_cast<int>(CreateSecondaryManager(program, name));
    case 6: return reinterpret_cast<int>(LoadResourceFile(name, size, disk));
    case 7: SetNextRuntimeMode(static_cast<MainRuntimeView *>(context), amount); return 0;
    default: StartRuntimeWorker(worker, routine, context); return 0;
    }
}
