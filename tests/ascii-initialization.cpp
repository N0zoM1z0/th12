#include "AsciiSceneLifetime.hpp"
#include "AsciiSceneCallbacks.hpp"
#include "AnimationSpriteBinding.hpp"
#include "MainRuntime.hpp"
#include "ErrorLog.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
ChainManagerView *g_ChainManager;
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
ErrorLogBufferView g_RuntimeLog;
float g_AnimationTimeScale = 1.0f;
extern const char g_AsciiAnimationFilename[] = "ascii.anm";
extern const char g_AsciiAnimationLoadError[] = "fixture ascii load failure";

namespace
{
ChainManagerView manager;
int acquireCalls, logCalls;
bool acquisitionFails;
AnimationDocumentSlotsView &Slots()
{
    return *reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch);
}
void Reset()
{
    assert(!Slots().files[2] && !g_AsciiScene);
    memset(&manager, 0, sizeof(manager));
    manager.updateHead.link.element = &manager.updateHead;
    manager.drawHead.link.element = &manager.drawHead;
    g_ChainManager = &manager;
    acquireCalls = logCalls = 0;
    g_RuntimeLog.hasError = 0x5a;
    acquisitionFails = false;
}
AnimationDocumentView *PrepareFile(int busy)
{
    AnimationDocumentView *file = new AnimationDocumentView;
    memset(file, 0, sizeof(*file));
    file->data = static_cast<AnimationChunkHeaderView *>(calloc(1, sizeof(AnimationChunkHeaderView)));
    file->sprites = static_cast<AnimationSpriteView *>(calloc(99, sizeof(AnimationSpriteView)));
    assert(file->data && file->sprites);
    file->spriteCount = 99; file->index = 2; file->busy = busy;
    for (int i = 0; i < 99; ++i)
    {
        file->sprites[i].width = 32.0f + i;
        file->sprites[i].height = 16.0f;
        file->sprites[i].textureWidth = file->sprites[i].textureHeight = 256.0f;
        file->sprites[i].scaleX = file->sprites[i].scaleY = 1.0f;
    }
    Slots().files[2] = file;
    return file;
}
void CheckChains(AsciiSceneView *scene)
{
    assert(manager.updateHead.link.next == &scene->updateChain->link);
    assert(scene->updateChain->priority == 4 && scene->updateChain->callback == AsciiTextQueueUpdateCallback);
    assert(manager.drawHead.link.next == &scene->overlayChain->link);
    assert(scene->overlayChain->priority == 45 && scene->overlayChain->callback == AsciiTextOverlayDrawCallback);
    assert(scene->overlayChain->link.next == &scene->drawChain->link);
    assert(scene->drawChain->priority == 69 && scene->drawChain->callback == AsciiTextDrawCallback);
    ChainElement *elements[] = {scene->updateChain, scene->drawChain, scene->overlayChain};
    for (int i = 0; i < 3; ++i)
    {
        assert(elements[i]->context == scene && (elements[i]->flags & 3) == 1);
        assert(!elements[i]->unknown0c && !elements[i]->auxiliaryCallback);
    }
}
void CheckCleanup()
{
    assert(!manager.updateHead.link.next && !manager.drawHead.link.next);
    assert(!Slots().files[2] && !g_AsciiScene);
}
}

// Explicit acquisition and logging boundaries. The actual constructor,
// initialization, reset, binding, chain and destruction owners execute below.
AnimationDocumentView *RenderBatchView::AcquireAnimationDocument(int index, const char *name)
{
    ++acquireCalls;
    assert(this == g_RenderBatch && index == 2 && name == g_AsciiAnimationFilename);
    return acquisitionFails ? 0 : Slots().files[2];
}
const char *__cdecl AppendLog(LogBufferView *log, const char *format, ...)
{
    ++logCalls;
    assert(log == &g_RuntimeLog.buffer && format == g_AsciiAnimationLoadError);
    return format;
}
// Registration stores actual callback bodies; these drawing/update services
// are outside the bounded initialization example and must never be called.
void __stdcall AdvanceAsciiTextQueue(AsciiSceneView *) { assert(false); }
int __stdcall DrawAsciiTextPass(AsciiSceneView *, int) { assert(false); return 0; }
int __stdcall DrawAsciiTextOverlay(AsciiSceneView *) { assert(false); return 0; }

int main()
{
    g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, 0x88ed54));
    assert(g_RenderBatch);
    Reset(); acquisitionFails = true;
    AsciiSceneView *scene = new AsciiSceneView;
    scene->updateChain = reinterpret_cast<ChainElement *>(0x123);
    scene->drawChain = reinterpret_cast<ChainElement *>(0x234);
    scene->overlayChain = reinterpret_cast<ChainElement *>(0x345);
    scene->transitionFile = reinterpret_cast<void *>(0x456);
    scene->primaryVm.color = 0x12345678;
    assert(scene->Initialize() == -1 && acquireCalls == 1 && logCalls == 1);
    assert(!scene->transitionFile && scene->primaryVm.color == 0x12345678);
    assert(scene->updateChain == reinterpret_cast<ChainElement *>(0x123));
    assert(scene->drawChain == reinterpret_cast<ChainElement *>(0x234));
    assert(scene->overlayChain == reinterpret_cast<ChainElement *>(0x345));
    assert(!manager.updateHead.link.next && !manager.drawHead.link.next && g_RuntimeLog.hasError == 0x5a);
    scene->updateChain = scene->drawChain = scene->overlayChain = 0;
    delete scene; CheckCleanup();

    Reset();
    AnimationDocumentView *file = PrepareFile(0);
    scene = new AsciiSceneView;
    AsciiSceneView *other = new AsciiSceneView;
    // The actual ASCII constructor clears the VM's earlier -1 default.
    assert(!other->primaryVm.spriteId);
    other->primaryVm.spriteId = -17;
    scene->primaryVm.layer = 7; scene->primaryVm.offset.x = 3.0f;
    scene->secondaryVm.layer = 8; scene->secondaryVm.offset.y = 4.0f;
    assert(scene->Initialize() == 0 && g_AsciiScene == other);
    assert(scene->transitionFile == file && scene->primaryVm.file == file && scene->secondaryVm.file == file);
    assert(scene->primaryVm.spriteId == 0 && scene->secondaryVm.spriteId == 0x62);
    assert(scene->primaryVm.width == 32.0f && scene->secondaryVm.width == 130.0f);
    assert(scene->primaryVm.layer == 7 && scene->primaryVm.offset.x == 3.0f);
    assert(scene->secondaryVm.layer == 8 && scene->secondaryVm.offset.y == 4.0f);
    assert(scene->primaryVm.flags.words.low == 7 && scene->secondaryVm.flags.words.low == 7);
    assert(!other->transitionFile && !other->updateChain && !other->drawChain && !other->overlayChain);
    assert(other->primaryVm.spriteId == -17 && !logCalls && g_RuntimeLog.hasError == 0x5a);
    CheckChains(scene);
    delete scene; CheckCleanup(); delete other;

    Reset(); acquisitionFails = true;
    assert(!CreateAsciiScene() && !g_AsciiScene && acquireCalls == 1 && logCalls == 1);
    assert(g_RuntimeLog.hasError == 0x5a); CheckCleanup();

    Reset(); file = PrepareFile(1);
    scene = CreateAsciiScene();
    assert(scene && scene == g_AsciiScene && (scene->flags & 2));
    assert(scene->transitionFile == file && scene->primaryVm.file == file && scene->secondaryVm.file == file);
    // Both actual sprite bindings fail on busy input; initialization ignores it.
    assert(!scene->primaryVm.spriteId && !scene->secondaryVm.spriteId);
    assert(!logCalls && acquireCalls == 1); CheckChains(scene);
    delete scene; CheckCleanup();
    free(g_RenderBatch);
    return 0;
}
