#include "SessionScriptPreview.hpp"
#include "InputBackend.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SecondaryScriptCalls.hpp"
#include "AnimationDocument.hpp"
#include "SceneAnimationVm.hpp"
#include "AsciiTextQueue.hpp"
#include "Archive.hpp"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
InputStateView g_InputState;
ArchiveStateView g_GameArchive;
ChainManagerView *g_ChainManager;
SessionScriptPreviewView *g_SessionScriptPreview;
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
// The actual data values are supplied without linking unrelated viewer and
// renderer owners; the test runs only inside an isolated generated directory.
extern const char g_ScriptViewerFilePattern[] = "../../data/*.ecl";
extern const char g_AnimationPathFormat[] = "%s";
extern const char g_ScriptViewerLoading[] = "Loading %s";
extern const char g_ScriptViewerFile[] = "File %s";
extern const char g_ScriptViewerMissingFile[] = "File not found.";
extern const char g_ScriptViewerEntryName[] = "Ecl %s";
extern const char g_ScriptViewerQuit[] = "Quit";
extern const char g_ScriptViewerCursor[] = ">";
extern const char g_ScriptViewerPosition[] = "Pos %.3d %.3d";

namespace
{
int interpreterCalls;
bool finishScript;
SecondaryVm *expectedVm;
void MakeFile(const char *path)
{
    HANDLE f = CreateFileA(path, GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
    assert(f != INVALID_HANDLE_VALUE);
    DWORD written = 0;
    assert(WriteFile(f, "test", 4, &written, 0) && written == 4);
    assert(CloseHandle(f));
}
void ResetInput(unsigned int pressed, unsigned int repeat)
{
    memset(&g_InputState, 0, sizeof(g_InputState));
    g_InputState.pressed = pressed;
    g_InputState.repeat = repeat;
}
void AssertLocks()
{
    for (int i = 0; i < 12; ++i) assert(g_MainRuntime.criticalDepth[i] == 0);
}
void CheckDraw(SessionScriptPreviewView *owner, const char *expectedFile, bool hasProgram)
{
    AsciiTextQueueFields *queue = reinterpret_cast<AsciiTextQueueFields *>(g_AsciiScene);
    queue->count = 0;
    assert(owner->drawChain->callback(owner) == 1);
    assert(queue->count == 5);
    assert(!strcmp(queue->requests[0].text, "Spt Test\n"));
    assert(!strcmp(queue->requests[1].text, expectedFile));
    assert(!strcmp(queue->requests[2].text, hasProgram ? "Ecl main" : "Ecl not load"));
    assert(!strcmp(queue->requests[3].text, "Quit"));
    assert(!strcmp(queue->requests[4].text, ">"));
    for (int i = 0; i < 5; ++i) assert(queue->requests[i].font == 1);
    assert(queue->requests[4].position.x == 32.0f);
    assert(queue->requests[4].position.y == owner->folders.position.current * 10.0f + 16.0f);
    assert(g_AsciiScene->selectedIndex == -1);
}
AnimationDocumentView *MakeDocument()
{
    AnimationDocumentView *doc = new AnimationDocumentView;
    memset(doc, 0, sizeof(*doc));
    doc->data = static_cast<AnimationChunkHeaderView *>(calloc(1, sizeof(AnimationChunkHeaderView)));
    doc->sprites = static_cast<AnimationSpriteView *>(malloc(sizeof(AnimationSpriteView)));
    doc->scripts = static_cast<unsigned char **>(malloc(sizeof(unsigned char *)));
    assert(doc->data && doc->sprites && doc->scripts);
    return doc;
}
DWORD WINAPI CompletedWorker(void *) { return 0; }
}

// Test-only observation boundaries: the preview's archive loading and
// interpreter bodies are not replaced in maintained source. Archive loading
// is outside this fixture; the scheduler invokes this controlled leaf.
unsigned char *__stdcall ReadArchivedFile(ArchiveStateView *, const char *, unsigned char *)
{ assert(false); return 0; }
void __cdecl InputAcquireHook(const char *, ...) {}
int __stdcall RunSecondaryScript(SecondaryVm *vm, float delta)
{
    assert(vm == expectedVm && delta == 1.0f);
    ++interpreterCalls;
    if (finishScript) vm->instruction = 0;
    return 0;
}

int main()
{
    assert(SetCurrentDirectoryA("build/tests/session-script-preview"));
    CreateDirectoryA("data", 0); CreateDirectoryA("run", 0);
    CreateDirectoryA("run/inner", 0);
    DeleteFileA("data/alpha.ecl"); DeleteFileA("data/beta.ecl"); DeleteFileA("data/ignored.txt");
    assert(SetCurrentDirectoryA("run/inner"));
    memset(&g_MainRuntime, 0, sizeof(g_MainRuntime));
    g_MainRuntime.flags = 0x8000;
    for (int i = 0; i < 12; ++i) InitializeCriticalSection(&g_MainRuntime.criticalSections[i]);
    ChainManagerView chains;
    memset(&chains, 0, sizeof(chains));
    chains.updateHead.link.element = &chains.updateHead;
    chains.drawHead.link.element = &chains.drawHead;
    g_ChainManager = &chains;
    SceneVmRegistryView *registry = static_cast<SceneVmRegistryView *>(calloc(1, sizeof(SceneVmRegistryView)));
    assert(registry);
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(registry);
    g_AsciiScene = static_cast<AsciiSceneView *>(calloc(1, sizeof(AsciiSceneView)));
    assert(g_AsciiScene);
    g_AsciiScene->selectedIndex = -1;
    g_AsciiScene->scaleX = g_AsciiScene->scaleY = 1.0f;

    SessionScriptPreviewView *owner = CreateSessionScriptPreview();
    assert(owner && g_SessionScriptPreview == owner && owner->stateFlags == 2);
    assert(!owner->state && !owner->scriptNames && !owner->program && !owner->manager);
    assert(owner->updateChain->priority == 5 && owner->drawChain->priority == 46);
    assert(owner->updateChain->flags == 3 && owner->drawChain->flags == 3);
    assert(owner->updateChain->callback == SessionScriptPreviewUpdateCallback);
    assert(owner->drawChain->callback == SessionScriptPreviewDrawCallback);
    assert(chains.updateHead.link.next == &owner->updateChain->link);
    assert(chains.drawHead.link.next == &owner->drawChain->link);
    AssertLocks();

    // Native state zero with no matches, followed by a real two-pass reload.
    ResetInput(0, 0);
    assert(owner->updateChain->callback(owner) == 1 && owner->state == 1);
    assert(!owner->scriptNames && !owner->scriptNameCount && !owner->files.position.count);
    CheckDraw(owner, "File not found.", false);
    MakeFile("../../data/alpha.ecl"); MakeFile("../../data/beta.ecl"); MakeFile("../../data/ignored.txt");
    owner->state = 0;
    assert(owner->Update() == 1 && owner->state == 1);
    assert(owner->scriptNameCount == 2 && owner->files.position.count == 2);
    assert(owner->folders.position.count == 3 && owner->entries.position.count == 1);
    assert(owner->folders.wrapEnabled == 1 && owner->files.wrapEnabled == 1 && owner->entries.wrapEnabled == 1);
    assert(owner->position.x == 0.0f && owner->position.y == 32.0f && owner->position.z == 0.0f && owner->limit == 1000);
    assert((!strcmp(owner->scriptNames[0], "alpha.ecl") && !strcmp(owner->scriptNames[1], "beta.ecl")) ||
           (!strcmp(owner->scriptNames[1], "alpha.ecl") && !strcmp(owner->scriptNames[0], "beta.ecl")));
    ResetInput(0, 0x80); assert(owner->Update() == 1 && owner->files.position.current == 1);
    assert(owner->files.position.previous == 0);
    ResetInput(0x40, 0); assert(owner->Update() == 1 && owner->files.position.current == 0);
    assert(owner->files.position.previous == 1);
    char line[260]; sprintf(line, "File %s", owner->scriptNames[0]); CheckDraw(owner, line, false);
    ResetInput(0x10, 0); assert(owner->Update() == 1 && owner->folders.position.current == 2);
    ResetInput(0x80001, 0); assert(owner->Update() == 1);
    assert(reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode == 3);
    g_MainRuntime.flags |= 0x2000;
    assert(owner->Update() == 1 && reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode == 2);
    g_MainRuntime.flags &= ~0x2000u;

    // Actual selection/drawing with a synthetic, already populated program.
    // Do not run the native load/virtual-install path: its constructor clears
    // the just-installed vptr, and that original behavior is still open.
    owner->program = new SecondaryProgramView;
    owner->program->subroutineCount = 1;
    owner->program->subroutines = static_cast<SecondarySubroutine *>(malloc(sizeof(SecondarySubroutine)));
    owner->program->subroutines[0].name = "main";
    owner->program->subroutines[0].body = 0;
    owner->folders.position.current = 1;
    ResetInput(0, 0x80); assert(owner->Update() == 1 && owner->entries.position.current == 0);
    CheckDraw(owner, line, true);

    // A genuine manager and scheduler, with an explicitly initialized thread
    // list. Only the interpreter leaf is observed, not the manager's owner.
    SecondaryInstruction instruction;
    memset(&instruction, 0, sizeof(instruction));
    owner->manager = new SecondaryManager;
    SecondaryManager *manager = owner->manager;
    manager->current = &manager->main;
    manager->program = owner->program;
    manager->main.instruction = &instruction;
    manager->threads.vm = &manager->main;
    manager->threads.next = manager->threads.previous = 0;
    expectedVm = &manager->main;
    owner->state = 4; finishScript = false;
    assert(owner->Update() == 1 && owner->state == 4 && owner->manager == manager && interpreterCalls == 1);
    finishScript = true;
    assert(owner->Update() == 1 && owner->state == 1 && !owner->manager && interpreterCalls == 2);
    owner->state = 2; ResetInput(0, 0);
    assert(owner->Update() == 1 && owner->state == 2);
    AsciiTextQueueFields *queue = reinterpret_cast<AsciiTextQueueFields *>(g_AsciiScene);
    queue->count = 0;
    assert(owner->drawChain->callback(owner) == 1 && queue->count == 2);
    sprintf(line, "Loading %s", owner->scriptNames[0]);
    assert(!strcmp(queue->requests[1].text, line) && queue->requests[1].color == 0xffff4040u);

    // Native teardown releases real document buffers and marks both VM lists.
    AnimationDocumentSlotsView *slots = reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch);
    slots->files[6] = MakeDocument(); slots->files[5] = MakeDocument();
    SceneAnimationVmView *vm6 = static_cast<SceneAnimationVmView *>(calloc(1, sizeof(SceneAnimationVmView)));
    SceneAnimationVmView *vm5 = static_cast<SceneAnimationVmView *>(calloc(1, sizeof(SceneAnimationVmView)));
    assert(vm6 && vm5);
    vm6->file = slots->files[6]; vm5->file = slots->files[5];
    SceneVmNodeView first, second; first.Reset(vm6); second.Reset(vm5);
    registry->first = &first; registry->second = &second;
    owner->data = malloc(16); assert(owner->data);
    owner->worker.thread = CreateThread(0, 0, CompletedWorker, 0, 0, 0);
    assert(owner->worker.thread != 0);
    owner->worker.active = 1;
    owner->~SessionScriptPreviewView();
    assert(!g_SessionScriptPreview && !chains.updateHead.link.next && !chains.drawHead.link.next);
    assert(!owner->scriptNames && !owner->program && !owner->manager && !owner->data);
    assert(!slots->files[6] && !slots->files[5]);
    assert((vm6->flags.value & 0x10000000u) && (vm5->flags.value & 0x10000000u));
    assert(!owner->worker.thread && !owner->worker.active && owner->worker.stopRequested == 1);
    operator delete(owner); DeleteSessionScriptPreview(0);
    AssertLocks();
    free(vm6); free(vm5); free(registry); free(g_AsciiScene);
    for (int i = 0; i < 12; ++i) DeleteCriticalSection(&g_MainRuntime.criticalSections[i]);
    assert(DeleteFileA("../../data/alpha.ecl") && DeleteFileA("../../data/beta.ecl") && DeleteFileA("../../data/ignored.txt"));
    assert(SetCurrentDirectoryA("../.."));
    assert(RemoveDirectoryA("run/inner") && RemoveDirectoryA("run") && RemoveDirectoryA("data"));
    return 0;
}
