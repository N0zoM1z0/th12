#include "ScriptViewerLifetime.hpp"
#include "StageSceneStorage.hpp"
#include <new>

// Independent logical ownership operations; never execute this anchor image.
extern "C" void __stdcall ScriptViewerLifetimeProbe(int operation,
    ScriptViewerLifetimeView *viewer,StageSceneStorageView *stage,RuntimeWorkerView *worker)
{
    if (operation==0) viewer->~ScriptViewerLifetimeView();
    else if (operation==1) viewer->ClearScriptNames();
    else if (operation==2) new (stage) StageSceneStorageView;
    else if (operation==3) worker->Stop();
    else delete viewer;
}
