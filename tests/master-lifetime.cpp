#include "SecondaryMasterLifecycle.hpp"
#include "AnimationDocument.hpp"
#include "ErrorLog.hpp"
#include "MainRuntime.hpp"
#include "ResourceFile.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

SecondaryMasterView *g_SecondaryMaster;
SecondaryHostFilesView *g_SecondaryActorFiles;
RenderBatchView *g_RenderBatch;
ChainManagerView *g_ChainManager;
MainRuntimeView g_MainRuntime;
ErrorLogBufferView g_RuntimeLog;
float g_AnimationTimeScale = 1.0f;
char g_SecondaryProgramFilename[260];
const char g_SecondaryAnimationLoadError[] = "fixture animation failure";

// These are explicit service/actor fixtures, not original implementations.
SecondaryActorDeleteView::~SecondaryActorDeleteView() {}
AnimationDocumentView *RenderBatchView::AcquireAnimationDocument(int, const char *)
{ assert(false); return 0; }
int __fastcall SecondaryMasterUpdateCallback(void *) { assert(false); return 0; }
int __fastcall SecondaryMasterDrawCallback(void *) { assert(false); return 0; }
unsigned char *__stdcall LoadResourceFile(const char *filename, unsigned int *size, int disk)
{
    assert(strcmp(filename, "owned.ecl") == 0 && size == 0 && disk == 0);
    assert(g_SecondaryMaster != 0 && g_SecondaryMaster->program != 0);
    assert(g_SecondaryMaster->stateFlags == 2);
    unsigned char *data = static_cast<unsigned char *>(calloc(1, 0x24));
    assert(data != 0);
    *reinterpret_cast<unsigned int *>(data) = 0x54504353;
    *reinterpret_cast<unsigned short *>(data + 4) = 1;
    return data;
}

struct FixtureVm
{
    unsigned char unknown000[0x3f8];
    AnimationFileView *file;
    unsigned char unknown3fc[0x47c - 0x3fc];
    unsigned int flags;
};
struct FixtureVmNode { FixtureVm *vm; FixtureVmNode *next; };
static int actorsDeleted, texturesReleased;
static FixtureVm *expectedMarked;

struct ActorFixture : SecondaryActorDeleteView
{
    explicit ActorFixture(SecondaryMasterActorNodeView *n) : node(n) {}
    virtual ~ActorFixture()
    {
        assert(expectedMarked->flags & 0x10000000);
        ++actorsDeleted;
        // The precleanup must already have saved next before this callback.
        node->next = 0;
        node->actor = 0;
    }
    virtual void UnknownSlotZero() { assert(false); }
    virtual int ReadGlobalInt(int) { assert(false); return 0; }
    virtual int *GlobalIntPointer(int) { assert(false); return 0; }
    virtual float ReadGlobalFloat(int) { assert(false); return 0; }
    virtual float *GlobalFloatPointer(int) { assert(false); return 0; }
    SecondaryMasterActorNodeView *node;
};

// A real COM-prefix fixture exercises the maintained texture Release call.
struct TextureFixture : IUnknown
{
    virtual HRESULT __stdcall QueryInterface(REFIID, void **) { return E_NOINTERFACE; }
    virtual ULONG __stdcall AddRef() { return 1; }
    virtual ULONG __stdcall Release() { ++texturesReleased; return 0; }
};

static AnimationDocumentView **DocumentSlots()
{
    return reinterpret_cast<AnimationDocumentSlotsView *>(g_RenderBatch)->files;
}
static AnimationDocumentView *MakeDocument(TextureFixture *texture)
{
    AnimationDocumentView *file = new AnimationDocumentView;
    memset(file, 0, sizeof(*file));
    file->data = static_cast<AnimationChunkHeaderView *>(malloc(0x40));
    file->textures = static_cast<AnimationDocumentTextureView *>(
        calloc(1, sizeof(AnimationDocumentTextureView)));
    assert(file->data != 0 && file->textures != 0);
    file->textureCount = 1;
    file->textures[0].texture = reinterpret_cast<IDirect3DTexture9 *>(texture);
    file->textures[0].source = static_cast<unsigned char *>(malloc(4));
    file->sprites = static_cast<AnimationSpriteView *>(malloc(4));
    file->scripts = static_cast<unsigned char **>(malloc(4));
    file->extraStorage = malloc(4);
    return file;
}

static void LifetimeExample(bool critical)
{
    ChainManagerView chains;
    memset(&chains, 0, sizeof(chains));
    g_ChainManager = &chains;
    g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, 0x8856c4));
    g_SecondaryActorFiles = static_cast<SecondaryHostFilesView *>(
        calloc(1, sizeof(SecondaryHostFilesView)));
    assert(g_RenderBatch != 0 && g_SecondaryActorFiles != 0);
    int marker = 0;
    g_SecondaryActorFiles->file = reinterpret_cast<AnimationFileView *>(&marker);
    g_MainRuntime.flags = critical ? 0x8000 : 0;
    if (critical)
        InitializeCriticalSection(&g_MainRuntime.criticalSections[0]);
    SecondaryMasterView *master = CreateSecondaryMaster("owned.ecl");
    assert(master != 0 && g_SecondaryMaster == master);
    assert(master->stateFlags == 2 && master->unknown078 == 0);
    assert(master->time.flags == 1 && master->time.previous == -1);
    assert(master->program->fileCount == 1);
    assert(master->updateChain->priority == 18 && master->drawChain->priority == 21);

    TextureFixture texture;
    AnimationDocumentView *document = MakeDocument(&texture);
    DocumentSlots()[8] = document;
    FixtureVm matching, empty, other;
    memset(&matching, 0, sizeof(matching));
    memset(&empty, 0, sizeof(empty));
    memset(&other, 0, sizeof(other));
    matching.file = reinterpret_cast<AnimationFileView *>(document);
    matching.flags = 0x20;
    empty.file = 0;
    other.file = reinterpret_cast<AnimationFileView *>(&marker);
    FixtureVmNode vm0 = { &matching, 0 }, vm1 = { &empty, 0 }, vm2 = { &other, 0 };
    vm0.next = &vm1;
    *reinterpret_cast<FixtureVmNode **>(reinterpret_cast<unsigned char *>(g_RenderBatch) +
        0x8856b8) = &vm0;
    *reinterpret_cast<FixtureVmNode **>(reinterpret_cast<unsigned char *>(g_RenderBatch) +
        0x8856c0) = &vm2;
    SecondaryMasterActorNodeView first, second;
    first.next = &second;
    second.next = 0;
    first.actor = new ActorFixture(&first);
    second.actor = new ActorFixture(&second);
    master->first = &first;
    master->last = &second;
    master->count = 2;
    master->slot01c = first.actor;
    master->unknown074 = 17;
    master->updateChain->flags |= 2;
    master->drawChain->flags |= 2;
    expectedMarked = &matching;
    actorsDeleted = 0;
    texturesReleased = 0;
    PrepareSecondaryMasterDestruction(master);
    assert(actorsDeleted == 2 && first.next == 0 && second.actor == 0);
    assert(matching.flags == 0x10000020);
    // Empty document slots deliberately match VMs whose file pointer is null.
    assert(empty.flags == 0x10000000 && other.flags == 0);
    assert(master->first == &first && master->last == &second && master->count == 2);
    assert(master->slot01c == 0 && master->unknown074 == 0);
    assert((master->updateChain->flags & 3) == 1 && (master->drawChain->flags & 3) == 1);
    assert(texturesReleased == 0 && DocumentSlots()[8] == document);

    DestroySecondaryMaster(master);
    assert(g_SecondaryMaster == 0 && master->program == 0);
    assert(texturesReleased == 1 && DocumentSlots()[8] == 0);
    assert(DocumentSlots()[9] == 0 && DocumentSlots()[10] == 0 && DocumentSlots()[11] == 0);
    assert(chains.updateHead.link.next == 0 && chains.drawHead.link.next == 0);
    assert(g_MainRuntime.criticalDepth[0] == 0);
    ::operator delete(master);
    // Singleton deletion separately owns final master deallocation.
    master = CreateSecondaryMaster("owned.ecl");
    assert(g_SecondaryMaster == master);
    DeleteSecondaryMaster();
    assert(g_SecondaryMaster == 0);
    DeleteSecondaryMaster();
    if (critical)
        DeleteCriticalSection(&g_MainRuntime.criticalSections[0]);
    g_MainRuntime.flags = 0;
    free(g_RenderBatch);
    free(g_SecondaryActorFiles);
}

int main()
{
    LifetimeExample(false);
    LifetimeExample(true);
    return 0;
}
