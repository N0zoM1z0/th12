#include "GameplaySceneLoading.hpp"
#include "AsciiSceneLifetime.hpp"
#include "MainRuntime.hpp"
#include "MusicStream.hpp"
#include "ResourceFile.hpp"
#include "FileSystem.hpp"
#include "ErrorLog.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
GameplaySceneView *g_GameplayScene;
AsciiSceneView *g_AsciiScene;
RenderBatchView *g_RenderBatch;
ChainManagerView *g_ChainManager;
SoundManagerQueueView g_SoundManagerQueue;
ErrorLogBufferView g_RuntimeLog;
float g_AnimationTimeScale = 1.0f;
extern const char g_GameplaySignAnimationFilename[] = "sig.anm";
extern const char g_GameplayAsciiLoadError[] = "fixture ascii failure";
extern const char g_GameplayTextAnimationFilename[] = "text.anm";
extern const char g_GameplayMusicMetadataFilename[] = "../../bgm/thbgm.fmt";
extern const char g_GameplayMusicLoadError[] = "fixture BGM metadata failure";
extern const char g_MusicArchiveFilename[] = "thbgm.dat";

namespace
{
GameplaySceneView *first, *other;
ChainElement update, draw, otherUpdate, otherDraw, lateUpdate, lateDraw;
AnimationDocumentView oldText, signFile, textFile;
SoundTrackRecord oldRecords, records;
int scenario, count, initializedMusic;
char events[32];
GameplaySceneLoadFieldsView &Load() { return *reinterpret_cast<GameplaySceneLoadFieldsView *>(first); }
GameplayLoaderRuntimeView &Runtime() { return *reinterpret_cast<GameplayLoaderRuntimeView *>(&g_MainRuntime); }
void Event(char value) { assert(count < 31); events[count++] = value; events[count] = 0; }
void Reset(int value)
{
    assert(!g_AsciiScene);
    scenario = value; count = initializedMusic = 0; events[0] = 0;
    memset(first, 0, sizeof(*first)); memset(other, 0, sizeof(*other));
    memset(&update, 0, sizeof(update)); memset(&draw, 0, sizeof(draw));
    memset(&otherUpdate, 0, sizeof(otherUpdate)); memset(&otherDraw, 0, sizeof(otherDraw));
    memset(&lateUpdate, 0, sizeof(lateUpdate)); memset(&lateDraw, 0, sizeof(lateDraw));
    first->updateChain = &update; first->drawChain = &draw;
    other->updateChain = &otherUpdate; other->drawChain = &otherDraw;
    g_GameplayScene = first;
    Load().signFile = &oldText; Load().signStage = 91; Load().textStage = 92;
    memset(&g_MainRuntime, 0, sizeof(g_MainRuntime)); Runtime().mode = 77;
    Runtime().textFile = &oldText;
    // The ordinary flags have the opposite memory-mode bit. The worker must
    // read settings+200, including publication during FileExists below.
    g_MainRuntime.flags = value == 5 ? 0 : 0x10;
    memset(&g_SoundManagerQueue, 0, sizeof(g_SoundManagerQueue));
    g_SoundManagerQueue.records = &oldRecords;
    memset(g_SoundManagerQueue.archiveFilename, 0x5a, sizeof(g_SoundManagerQueue.archiveFilename));
    g_RuntimeLog.hasError = 0x5a;
}
}

// Explicit resource/audio/recording boundaries. The worker and actual ASCII
// construction/destruction execute; these examples do not run a native thread.
AnimationDocumentView *RenderBatchView::AcquireAnimationDocument(int index, const char *name)
{
    assert(this == g_RenderBatch);
    if (index == 1)
    {
        Event('S'); assert(name == g_GameplaySignAnimationFilename);
        g_GameplayScene = other; first->drawChain = &lateDraw;
        return scenario == 0 ? 0 : &signFile;
    }
    Event('T'); assert(index == 0 && name == g_GameplayTextAnimationFilename);
    assert(Load().signStage == 1 && Load().textStage == 1 && (lateDraw.flags & 2));
    return scenario == 2 ? 0 : &textFile;
}
int AsciiSceneView::Initialize()
{
    Event('A'); assert(this == g_AsciiScene && Load().signStage == 1 && (lateDraw.flags & 2));
    return scenario == 1 ? -1 : 0;
}
const char *__cdecl AppendLog(LogBufferView *log, const char *format, ...)
{
    assert(log == &g_RuntimeLog.buffer);
    if (format == g_GameplayAsciiLoadError)
    {
        Event('E'); assert(scenario == 1 && !g_AsciiScene);
    }
    else
    {
        Event('B'); assert(format == g_GameplayMusicLoadError && scenario == 4);
    }
    return format;
}
unsigned char *__stdcall LoadResourceFile(const char *name, unsigned int *size, int disk)
{
    Event('M'); assert(name == g_GameplayMusicMetadataFilename && !size && !disk);
    assert(Runtime().textFile == &textFile);
    return scenario == 4 ? 0 : reinterpret_cast<unsigned char *>(&records);
}
int __stdcall ResetSoundManagerEffects(SoundManagerQueueView *self)
{
    Event('R'); assert(self == &g_SoundManagerQueue);
    assert(self->records == (scenario == 4 ? 0 : &records));
    return -1;
}
int __stdcall FileExists(const char *name)
{
    Event('F'); assert(name == g_MusicArchiveFilename);
    if (scenario == 5) Runtime().settings |= 0x10;
    return scenario != 3;
}
int __stdcall InitializeFileMusicStream(SoundManagerQueueView *self)
{
    Event('I'); assert(self == &g_SoundManagerQueue && scenario == 4 && !(Runtime().settings & 0x10));
    ++initializedMusic; self->archiveFilename[0] = 'F'; return -1;
}
int __cdecl LoadGameplayDocuments()
{
    Event('D'); first->updateChain = &lateUpdate; g_GameplayScene = other;
    return -1;
}
void __cdecl CreateScoreRecordingWorkspace()
{
    Event('W'); assert(first->updateChain == &lateUpdate && (lateUpdate.flags & 2));
    lateUpdate.flags &= ~2u;
}

int main()
{
    // Borrowed physical gameplay storage, not a claim to its constructor.
    first = static_cast<GameplaySceneView *>(calloc(1, sizeof(GameplaySceneView)));
    other = static_cast<GameplaySceneView *>(calloc(1, sizeof(GameplaySceneView)));
    g_RenderBatch = static_cast<RenderBatchView *>(calloc(1, 0x88ed54));
    assert(first && other && g_RenderBatch);
    for (int value = 0; value < 6; ++value)
    {
        Reset(value);
        assert(GameplaySceneLoadThread() == 0 && g_GameplayScene == other);
        assert(!otherUpdate.flags && !otherDraw.flags && !draw.flags);
        assert(g_RuntimeLog.hasError == 0x5a);
        if (value < 3)
        {
            assert(Runtime().mode == 3 && (update.flags & 2));
            assert(g_SoundManagerQueue.records == &oldRecords && !initializedMusic);
            assert(!strcmp(events, value == 0 ? "S" : value == 1 ? "SAE" : "SAT"));
            assert(Load().signFile == (value == 0 ? 0 : &signFile));
            assert(Load().signStage == (value == 0 ? 91 : 1));
            assert(Load().textStage == (value == 2 ? 1 : 92));
            assert(Runtime().textFile == (value == 2 ? 0 : &oldText));
            assert((g_AsciiScene != 0) == (value == 2));
        }
        else
        {
            assert(Runtime().mode == 77 && !update.flags && !lateUpdate.flags);
            assert(Load().signFile == &signFile && Load().signStage == 1 && Load().textStage == 1);
            assert(Runtime().textFile == &textFile && (lateDraw.flags & 2) && g_AsciiScene);
            assert(!strcmp(events, value == 4 ? "SATMBRFIDW" : "SATMRFDW"));
            assert(initializedMusic == (value == 4));
            if (value == 5)
            {
                assert(!memcmp(g_SoundManagerQueue.archiveFilename, g_MusicArchiveFilename, 10));
                assert(g_SoundManagerQueue.archiveFilename[10] == 0x5a);
            }
            else assert(g_SoundManagerQueue.archiveFilename[0] == (value == 4 ? 'F' : 0x5a));
        }
        if (g_AsciiScene) delete g_AsciiScene;
        assert(!g_AsciiScene);
    }
    free(first); free(other); free(g_RenderBatch);
    return 0;
}
