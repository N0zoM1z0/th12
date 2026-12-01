#include "SecondaryProgramExtension.hpp"
#include "AnimationDocument.hpp"
#include "ErrorLog.hpp"
#include "MainRuntime.hpp"
#include "ResourceFile.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

SecondaryMasterView *g_SecondaryMaster;
SecondaryHostFilesView *g_SecondaryActorFiles;
ChainManagerView *g_ChainManager;
MainRuntimeView g_MainRuntime;
static RenderBatchView acquisitionRenderer;
RenderBatchView *g_RenderBatch = &acquisitionRenderer;
ErrorLogBufferView g_RuntimeLog;
float g_AnimationTimeScale = 1.0f;
char g_SecondaryProgramFilename[260];
const char g_SecondaryAnimationLoadError[] = "synthetic ANIM load failure";

static AnimationDocumentView documents[2];
static int acquired, failedSlot = -1, resourceCalls;
static SecondaryMasterView *redirectMaster;
static const char *acquiredNames[2];
static unsigned char resourceData[0x24];

// Explicit service fixtures: the real parser, program, file wrapper, chain
// registration and logger run below; original resource/acquisition code does not.
AnimationDocumentView *RenderBatchView::AcquireAnimationDocument(int index, const char *name)
{
    assert(index == acquired + 8 && acquired < 2);
    acquiredNames[acquired++] = name;
    if (redirectMaster)
        g_SecondaryMaster = redirectMaster;
    return index == failedSlot ? 0 : &documents[index - 8];
}
unsigned char *__stdcall LoadResourceFile(const char *name, unsigned int *size, int fromDisk)
{
    assert(strcmp(name, "fixture.ecl") == 0 && size == 0 && fromDisk == 0);
    ++resourceCalls;
    return resourceData;
}
int __fastcall SecondaryMasterUpdateCallback(void *) { assert(false); return 0; }
int __fastcall SecondaryMasterDrawCallback(void *) { assert(false); return 0; }

struct MasterStorage
{
    unsigned int words[0x7c / 4];
    SecondaryMasterView *View() { return reinterpret_cast<SecondaryMasterView *>(words); }
    AnimationDocumentView *Document(int index)
    { return *reinterpret_cast<AnimationDocumentView **>(Bytes() + 0x44 + 4 * index); }
    StageTimerView *Timer() { return reinterpret_cast<StageTimerView *>(Bytes() + 0x50); }
    SecondaryProgramWithExtensions *Program()
    { return *reinterpret_cast<SecondaryProgramWithExtensions **>(Bytes() + 0x64); }
    unsigned char *Bytes() { return reinterpret_cast<unsigned char *>(words); }
};
struct ExtensionFixture : SecondaryProgramWithExtensions
{
    ExtensionFixture() : files(0) {}
    virtual int LoadFile(const char *name)
    {
        assert(files < 2);
        names[files++] = name;
        return -17;
    }
    int files;
    const char *names[2];
};
union ExtensionBlob
{
    unsigned int aligned;
    unsigned char bytes[128];
    void Build(bool animation, bool scripts)
    {
        memset(bytes, 0, sizeof(bytes));
        unsigned int *header = reinterpret_cast<unsigned int *>(bytes);
        header[0] = 0x4d494e41;
        header[1] = animation ? 2 : 0;
        char *name = reinterpret_cast<char *>(bytes + 8);
        if (animation)
        {
            strcpy(name, "a");
            strcpy(name + 2, "bb");
            name += 5;
        }
        unsigned int offset = static_cast<unsigned int>(name - reinterpret_cast<char *>(bytes));
        offset = (offset + 3) & ~3u;
        header = reinterpret_cast<unsigned int *>(bytes + offset);
        header[0] = scripts ? 0x494c4345 : 0;
        header[1] = 2;
        name = reinterpret_cast<char *>(header + 2);
        strcpy(name, "one.ecl");
        strcpy(name + 8, "two.ecl");
    }
};

static void ParserExamples()
{
    MasterStorage first, second;
    memset(&first, 0, sizeof(first));
    memset(&second, 0, sizeof(second));
    ExtensionBlob blob;
    ExtensionFixture program;
    blob.Build(true, true);
    g_SecondaryMaster = first.View();
    redirectMaster = second.View();
    acquired = 0;
    assert(program.ProcessExtension(blob.bytes) == 0);
    assert(acquired == 2 && strcmp(acquiredNames[0], "a") == 0);
    assert(strcmp(acquiredNames[1], "bb") == 0);
    assert(first.Document(0) == 0 && second.Document(0) == &documents[0]);
    assert(second.Document(1) == &documents[1]);
    assert(program.files == 2 && strcmp(program.names[0], "one.ecl") == 0);
    assert(strcmp(program.names[1], "two.ecl") == 0);

    acquired = 0;
    failedSlot = 9;
    program.files = 0;
    g_RuntimeLog.buffer.end = g_RuntimeLog.buffer.text;
    g_RuntimeLog.buffer.text[0] = 0;
    assert(program.ProcessExtension(blob.bytes) == -1);
    assert(acquired == 2 && second.Document(1) == 0 && program.files == 0);
    assert(strcmp(g_RuntimeLog.buffer.text, g_SecondaryAnimationLoadError) == 0);
    assert(g_RuntimeLog.hasError == 0);
    failedSlot = -1;
    redirectMaster = 0;

    blob.Build(false, true);
    acquired = 0;
    assert(program.ProcessExtension(blob.bytes) == 0);
    assert(acquired == 0 && program.files == 2);
    program.files = 0;
    blob.Build(true, false);
    assert(program.ProcessExtension(blob.bytes) == 0);
    assert(acquired == 2 && program.files == 0);
    acquired = 0;
    *reinterpret_cast<unsigned int *>(blob.bytes) = 0x494c4345;
    assert(program.ProcessExtension(blob.bytes) == 0);
    assert(acquired == 0 && program.files == 0);
}

static void HostExamples(bool valid, unsigned int timerFlags)
{
    MasterStorage storage;
    memset(&storage, 0, sizeof(storage));
    storage.Timer()->flags = timerFlags;
    ChainManagerView chains;
    memset(&chains, 0, sizeof(chains));
    g_ChainManager = &chains;
    g_SecondaryMaster = storage.View();
    g_SecondaryActorFiles = static_cast<SecondaryHostFilesView *>(
        calloc(1, sizeof(SecondaryHostFilesView)));
    assert(g_SecondaryActorFiles != 0);
    int marker = 0;
    g_SecondaryActorFiles->file = reinterpret_cast<AnimationFileView *>(&marker);
    memset(resourceData, 0, sizeof(resourceData));
    *reinterpret_cast<unsigned int *>(resourceData) = valid ? 0x54504353 : 0;
    *reinterpret_cast<unsigned short *>(resourceData + 4) = 1;
    resourceCalls = 0;
    assert(InitializeSecondaryHost(storage.View(), "fixture.ecl") == 0);
    assert(resourceCalls == 1 && storage.Program()->fileCount == (valid ? 1 : 0));
    assert(storage.View()->actorFile == g_SecondaryActorFiles->file);
    ChainElement *update = storage.View()->updateChain;
    ChainElement *draw = storage.View()->drawChain;
    assert(update->priority == 18 && draw->priority == 21);
    assert(update->callback == SecondaryMasterUpdateCallback);
    assert(draw->callback == SecondaryMasterDrawCallback);
    assert(update->context == storage.View() && draw->context == storage.View());
    assert(update->link.element == update && draw->link.element == draw);
    assert(chains.updateHead.link.next == &update->link);
    assert(chains.drawHead.link.next == &draw->link);
    assert((update->flags & 3) == 1 && (draw->flags & 3) == 1);
    assert(storage.Timer()->current == 0 && storage.Timer()->previous == -1);
    assert(storage.Timer()->fraction == 0.0f);
    assert(storage.Timer()->flags == (timerFlags | 1));
    if (!(timerFlags & 1))
        assert(storage.Timer()->scale == &g_AnimationTimeScale);
    PauseSecondaryMasterChains();
    assert((update->flags & 3) == 3 && (draw->flags & 3) == 3);
    storage.View()->drawChain = 0;
    PauseSecondaryMasterChains();
    storage.View()->updateChain = 0;
    PauseSecondaryMasterChains();
    delete storage.Program();
    delete update;
    delete draw;
    free(g_SecondaryActorFiles);
}

int main()
{
    ParserExamples();
    HostExamples(true, 0x10);
    HostExamples(false, 0x11);
    return 0;
}
