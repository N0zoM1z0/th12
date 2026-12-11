#pragma once
#include "SessionFileNameList.hpp"
#include "MenuSelection.hpp"
#include "RuntimeWorker.hpp"
#include "Chain.hpp"
#include "SecondaryScriptCore.hpp"
#include "CameraVector.hpp"

// Construction order of the three preview menu members.
struct ScriptTestSelectionStorage : MenuSelectionView
{
    ScriptTestSelectionStorage()
    {
        depth = 0;
        position.current = 0;
        excludedCount = 0;
        wrapEnabled = 1;
        position.count = 999;
    }
};

// Physical 2E4h preview owner rooted at the 004B4528 singleton. It is
// distinct from the larger gameplay ScriptViewer owner.
struct SessionScriptPreviewView
{
    unsigned int stateFlags, unknown004;
    ChainElement *updateChain, *drawChain;
    RuntimeWorkerView worker;
    unsigned int unknown02c;
    int state;
    char **scriptNames;
    int scriptNameCount;
    ScriptTestSelectionStorage folders, files, entries;
    CameraVector position;
    int limit;
    unsigned int flags;
    SecondaryProgramView *program;
    SecondaryManager *manager;
    void *data;

    SessionScriptPreviewView();
    ~SessionScriptPreviewView();
    int Update();
};
typedef char SessionScriptPreviewLayout[(
    offsetof(SessionScriptPreviewView, worker) == 0x10 &&
    offsetof(SessionScriptPreviewView, state) == 0x30 &&
    offsetof(SessionScriptPreviewView, scriptNames) == 0x34 &&
    offsetof(SessionScriptPreviewView, scriptNameCount) == 0x38 &&
    offsetof(SessionScriptPreviewView, folders) == 0x3c &&
    offsetof(SessionScriptPreviewView, files) == 0x114 &&
    offsetof(SessionScriptPreviewView, entries) == 0x1ec &&
    offsetof(SessionScriptPreviewView, position) == 0x2c4 &&
    offsetof(SessionScriptPreviewView, flags) == 0x2d4 &&
    offsetof(SessionScriptPreviewView, program) == 0x2d8 &&
    offsetof(SessionScriptPreviewView, manager) == 0x2dc &&
    offsetof(SessionScriptPreviewView, data) == 0x2e0 &&
    sizeof(SessionScriptPreviewView) == 0x2e4) ? 1 : -1];
extern SessionScriptPreviewView *g_SessionScriptPreview;
int __cdecl LoadSessionScriptPreview();
unsigned __cdecl SessionScriptPreviewLoadWorker();

int __stdcall InitializeSessionScriptPreview(SessionScriptPreviewView *owner);
SessionScriptPreviewView *__cdecl CreateSessionScriptPreview();
SessionScriptPreviewView *__stdcall DestroyAndFreeSessionScriptPreview(SessionScriptPreviewView *owner);
void __stdcall DeleteSessionScriptPreview(SessionScriptPreviewView *owner);
SecondaryProgramView *__stdcall DestroyAndFreePreviewProgram(SecondaryProgramView *program);
int __fastcall SessionScriptPreviewUpdateCallback(void *context);
int __fastcall SessionScriptPreviewDrawCallback(void *context);
