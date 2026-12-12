#include "ReplayResultMenu.hpp"
#include "ReplayPauseStates.hpp"
#include "ReplayMenuCapture.hpp"
#include "RuntimeSessionStart.hpp"
#include "RuntimeSceneOwners.hpp"
#include "SessionHostLifetime.hpp"
#include "ScoreRecordingWorkspace.hpp"
#include "TitleNameEntry.hpp"
#include "AsciiSceneLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "MainRuntime.hpp"
#include "SoundQueue.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
void *g_SessionOwner4510, *g_SessionOwner43e4;
unsigned int g_StageResourceFlags, g_RuntimeSceneLoading;
float g_AnimationTimeScale;
SoundManagerQueueView g_SoundManagerQueue;

namespace
{
RuntimeSessionStartView *session;
ReplayPauseStateFieldsView *fields;
SessionHostStorageView *host;
ScoreRecordingWorkspaceView *workspace;
SceneVmRegistryView *registry;
SceneAnimationVmView *vm;
SceneVmNodeView node;
AnimationSpriteView sprite;
AnimationDocumentTextureView texture;
int factoryCalls, requests, commands, expectedComplete;
int opcodes[2];
float retainedScale = 0.25f;

SessionMainRuntimePrefixView &Runtime()
{
    return *reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime);
}
RenderCaptureQueueView &CaptureQueue()
{
    return *reinterpret_cast<RenderCaptureQueueView *>(registry);
}
SoundEffectRuntimeView *Effects()
{
    return reinterpret_cast<SoundEffectRuntimeView *>(g_SoundManagerQueue.unknown1988);
}
unsigned char &Heard()
{
    return reinterpret_cast<unsigned char *>(workspace)[0x1e9eb];
}
void Reset(int complete)
{
    memset(session, 0, sizeof(*session));
    memset(fields, 0, sizeof(*fields));
    memset(host, 0, sizeof(*host));
    memset(workspace, 0, sizeof(*workspace));
    memset(&g_MainRuntime, 0, sizeof(g_MainRuntime));
    memset(&g_SoundManagerQueue, 0, sizeof(g_SoundManagerQueue));
    memset(vm, 0, sizeof(*vm));
    memset(&CaptureQueue(), 0, sizeof(CaptureQueue()));
    memset(&sprite, 0, sizeof(sprite));
    memset(&texture, 0, sizeof(texture));
    g_StageResourceFlags = 0;
    g_AnimationTimeScale = 0.5f;
    g_RuntimeSceneLoading = 17;
    fields->firstTime.flags = 0x80;
    fields->secondTime.flags = 0x81;
    fields->secondTime.scale = &retainedScale;
    fields->firstTime.current = fields->secondTime.current = 99;
    fields->firstTime.fraction = fields->secondTime.fraction = 99.0f;
    session->flags = 4;
    *reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x588) = workspace;
    host->attachedFile = reinterpret_cast<AnimationDocumentView *>(host);
    vm->id = 456;
    vm->sprite = &sprite;
    vm->file = reinterpret_cast<AnimationDocumentView *>(&texture);
    sprite.textureIndex = 9;
    sprite.left = 13.75f; sprite.top = -2.75f;
    sprite.width = 384.5f; sprite.height = 448.5f;
    texture.texture = reinterpret_cast<IDirect3DTexture9 *>(&texture);
    node.vm = vm; node.next = 0;
    registry->first = &node; registry->second = 0;
    CaptureQueue().requests[1].texture = reinterpret_cast<IDirect3DTexture9 *>(-1);
    CaptureQueue().requests[2].texture = reinterpret_cast<IDirect3DTexture9 *>(-1);
    g_SoundManagerQueue.effects.ids[0] = 22;
    for (int i = 0; i < 60; ++i) Effects()[i].wasPlaying = 7;
    factoryCalls = requests = commands = 0;
    expectedComplete = complete;
}
void Run(int complete)
{
    if (complete) OpenCompletedReplayResultMenu();
    else OpenReplayResultMenu();
}
}

AnimationVmId __stdcall CreateReplayMenuAnimation(void *file, int script)
{
    assert(file == workspace && script == 0x4b);
    assert(session->flags == 0x14);
    assert(fields->firstTime.previous == -1 && fields->secondTime.previous == -1);
    ++factoryCalls;
    return AnimationVmId(vm->id);
}
AnimationVmId __stdcall CreateSceneAnimationVmId(void *, int, int, const CameraVector *, unsigned int)
{
    assert(!"unused transition overlay");
    return AnimationVmId(0);
}
int __stdcall QueueMusicWaveRequest(int selection, const char *filename)
{
    assert(selection == 0 && !strcmp(filename, g_TitleResultMusicFilename));
    assert(factoryCalls == 1 && fields->backgroundId.value == vm->id);
    assert(fields->animationFile == host->attachedFile);
    const RenderCaptureRequestView &capture = CaptureQueue().requests[1];
    assert(capture.texture == texture.texture && capture.textureIndex == 9);
    assert(capture.sourceX == 32 && capture.sourceY == 16 &&
        capture.sourceWidth == 384 && capture.sourceHeight == 448);
    assert(capture.destinationX == 13 && capture.destinationY == -2 &&
        capture.destinationWidth == 384 && capture.destinationHeight == 448);
    assert(CaptureQueue().requests[2].texture == reinterpret_cast<IDirect3DTexture9 *>(-1));
    assert(g_SoundManagerQueue.effects.ids[0] == (expectedComplete ? 22 : -1));
    for (int i = 0; i < 60; ++i)
        assert(Effects()[i].wasPlaying == (expectedComplete ? 7u : 0u));
    ++requests;
    return 0;
}
void __stdcall EnqueueSoundCommand(SoundManagerQueueView *queue, int opcode, int value, const char *text)
{
    assert(queue == &g_SoundManagerQueue && !value && !strcmp(text, "dummy"));
    assert(requests == 1 && commands < 2 && !Heard());
    opcodes[commands++] = opcode;
}

int main()
{
    session = static_cast<RuntimeSessionStartView *>(calloc(1, sizeof(*session)));
    fields = static_cast<ReplayPauseStateFieldsView *>(calloc(1, sizeof(*fields)));
    host = static_cast<SessionHostStorageView *>(calloc(1, sizeof(*host)));
    workspace = static_cast<ScoreRecordingWorkspaceView *>(calloc(1, sizeof(*workspace)));
    registry = static_cast<SceneVmRegistryView *>(calloc(1, sizeof(*registry)));
    vm = static_cast<SceneAnimationVmView *>(calloc(1, sizeof(*vm)));
    assert(session && fields && host && workspace && registry && vm);
    g_SecondaryDialogueSession = reinterpret_cast<SecondaryDialogueSessionView *>(session);
    g_SessionOwner4510 = fields; g_SessionOwner43e4 = host;
    g_ReplayRecordingWorkspace = workspace;
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(registry);

    for (int completed = 0; completed < 2; ++completed)
    {
        for (int practice = 0; practice < 2; ++practice)
        {
            for (int music = 0; music < 2; ++music)
            {
                Reset(completed);
                if (practice) g_StageResourceFlags = 0x10;
                Runtime().settings = music ? 0x10 : 0;
                Run(completed);
                assert(fields->mode == (completed || practice ? 21u : 13u));
                assert(fields->recordingCompleted == completed);
                assert(fields->firstTime.flags == 0x81 &&
                    fields->firstTime.scale == &g_AnimationTimeScale);
                assert(fields->secondTime.flags == 0x81 && fields->secondTime.scale == &retainedScale);
                assert(!fields->firstTime.current && !fields->secondTime.current &&
                    !fields->firstTime.fraction && !fields->secondTime.fraction);
                assert(factoryCalls == 1 && requests == 1 && commands == music + 1);
                if (music) assert(opcodes[0] == 4);
                assert(opcodes[commands - 1] == 2 && Heard() == 1);
                assert(fields->savedTimeScale == 0.5f && g_AnimationTimeScale == 1.0f);
                assert(fields->savedLoading == 17 && g_RuntimeSceneLoading == 1);
            }
        }
        for (int runtimeFlag = 0; runtimeFlag < 2; ++runtimeFlag)
        {
            Reset(completed);
            session->mode = 1;
            g_MainRuntime.flags = runtimeFlag ? 0x2000 : 0;
            Run(completed);
            assert(Runtime().mode == (runtimeFlag ? 2 : 4));
            assert(!factoryCalls && !requests && !commands && !Heard());
            assert(session->flags == 4 && fields->firstTime.current == 99);
            assert(g_AnimationTimeScale == 0.5f && g_RuntimeSceneLoading == 17);
        }
    }

    free(vm); free(registry); free(workspace); free(host); free(fields); free(session);
    return 0;
}
