#pragma once
#include "ScriptViewerStartup.hpp"
#include "ScriptViewerSelectionStorage.hpp"
#include "Chain.hpp"
#include "RuntimeWorker.hpp"
#include "SceneAnimationVm.hpp"

// Complete790h physical owner. Original nominal class remains open; startup
// continues to use its established independent prefix projection.
struct ScriptViewerLifetimeView
{
    unsigned int stateFlags,unknown004;
    ChainElement *updateChain,*drawChain;
    RuntimeWorkerView worker;
    unsigned int unknown02c;
    int state;
    char **scriptNames;
    int scriptNameCount;
    ScriptViewerSelectionStorage folders,files,entries;
    unsigned int unknown2c4;
    SceneAnimationVmView vm;
    unsigned char unknown77c[0x10];
    unsigned int flags;

    ScriptViewerLifetimeView();
    ~ScriptViewerLifetimeView();
    void ClearScriptNames();
    int RegisterTasks();
    int Draw();
    int Update();
};
typedef char ScriptViewerLifetimeLayout[(
    offsetof(ScriptViewerLifetimeView,worker)==0x10 &&
    offsetof(ScriptViewerLifetimeView,state)==offsetof(ScriptViewerStartupView,state) &&
    offsetof(ScriptViewerLifetimeView,scriptNames)==0x34 &&
    offsetof(ScriptViewerLifetimeView,scriptNameCount)==0x38 &&
    offsetof(ScriptViewerLifetimeView,folders)==0x3c &&
    offsetof(ScriptViewerLifetimeView,files)==offsetof(ScriptViewerStartupView,files) &&
    offsetof(ScriptViewerLifetimeView,entries)==offsetof(ScriptViewerStartupView,entries) &&
    offsetof(ScriptViewerLifetimeView,vm)==0x2c8 &&
    offsetof(ScriptViewerLifetimeView,vm)+offsetof(SceneAnimationVmView,generatedVertices)==0x740 &&
    offsetof(ScriptViewerLifetimeView,flags)==0x78c &&
    sizeof(ScriptViewerLifetimeView)==0x790)?1:-1];
