#include "ScriptViewerCreation.hpp"
#include "StageSceneStorage.hpp"

extern "C" void __stdcall ScriptViewerLifetimeProbe(int,
    ScriptViewerLifetimeView *,StageSceneStorageView *,RuntimeWorkerView *);

// The actual factory is the new registration/constructor caller. Retain the
// independent lifetime and Stage address-escape operations; never run this PE.
extern "C" void *__stdcall ScriptViewerCreationProbe(int operation,
    ScriptViewerLifetimeView *viewer,StageSceneStorageView *stage,RuntimeWorkerView *worker)
{
    if (operation==5) return CreateScriptViewer();
    ScriptViewerLifetimeProbe(operation,viewer,stage,worker);
    return viewer;
}
