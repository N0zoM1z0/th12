#include "SessionDistortionFrame.hpp"
#include "SessionDistortionTiming.hpp"
#include "SessionDistortionTimingCode.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SecondaryReferenceState.hpp"
#include "SessionLowerCleanup.hpp"
#include "StageSceneStorage.hpp"
#include "AsciiTextQueue.hpp"
#include "ReplayStartup.hpp"
#include <assert.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

StageDistortionGateView *g_StageDistortionGate;
StageResourceView *g_StagePrimary;
SecondaryMasterView *g_SecondaryMaster;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
ReplaySessionView *g_ReplaySession;
ReplayRecordingWorkspacePrefixView *g_ReplayRecordingWorkspace;
RenderBatchView *g_RenderBatch;
AsciiSceneView *g_AsciiScene;
void *g_SessionOwner43c4;
int g_SessionHostPrimarySelection, g_SessionHostSecondarySelection;
unsigned int g_StageVariant;
float g_AnimationTimeScale = 1.0f;

namespace
{
double sample;
int reads;
int eventCount;
int eventIds[16], eventValues[16];
void __fastcall ObserveEvent(AnimationEventVmView *vm, int value)
{
    assert(eventCount < 16);
    eventIds[eventCount] = vm->id;
    eventValues[eventCount++] = value;
}
int &Word(SessionDistortionFields &gate, int offset)
{ return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&gate) + offset); }
double &Seconds(SessionDistortionFields &gate, int offset)
{ return *reinterpret_cast<double *>(reinterpret_cast<unsigned char *>(&gate) + offset); }
void SetFrame(SessionDistortionFields &gate, int frame)
{
    gate.time.current = frame;
    gate.time.fraction = static_cast<float>(frame);
    gate.time.scale = &g_AnimationTimeScale;
}
void CheckRequest(const AsciiQueuedText &request, const char *text, float x)
{
    assert(strcmp(request.text, text) == 0);
    assert(request.position.x == x && request.position.y == 51.0f && request.position.z == 0.0f);
    assert(request.font == 2 && request.value128 == 1 && request.color == 0x7f123456u);
}
}

// A deterministic test-only clock boundary. The production match graph uses
// the actual GetFrameClockSeconds owner, not this fixture.
double __cdecl GetFrameClockSeconds()
{
    ++reads;
    return sample;
}

// The unrelated execute-event service shares its TU with the notify-only
// owner used here. Its interpreter is outside these test inputs.
int __stdcall ExecuteAnimationVm(AnimationVmView *)
{ assert(false); return 0; }

int main()
{
    SessionDistortionFields gate;
    memset(&gate, 0, sizeof(gate));
    g_StageDistortionGate = reinterpret_cast<StageDistortionGateView *>(&gate);
    SecondaryDialogueSessionView dialogue;
    memset(&dialogue, 0, sizeof(dialogue));
    g_SecondaryDialogueSession = &dialogue;
    // Raw physical replay projection, without invoking unrelated lifetime code.
    ReplaySessionView *replay = static_cast<ReplaySessionView *>(calloc(1, sizeof(ReplaySessionView)));
    assert(replay);
    g_ReplaySession = replay;
    ReplayStartupStageView recording, playback;
    g_StageVariant = 2;
    replay->channelBuffers[2] = &recording;
    reinterpret_cast<ReplayPreparationCursorView *>(&replay->cursors[2])->stage = reinterpret_cast<ReplayPreparationStageView *>(&playback);
    SessionDistortionTimingCodeView expected;
    SessionDistortionTimingCodeView *code = reinterpret_cast<SessionDistortionTimingCodeView *>(&gate);

    UpdateSessionDistortionTiming(); assert(!reads);
    gate.flags = 1; sample = 100.0;
    UpdateSessionDistortionTiming(); assert(reads == 1 && gate.flags == 0x41 && Seconds(gate, 0x98) == 100.0);
    sample = 100.5; UpdateSessionDistortionTiming(); assert(reads == 1);
    gate.flags &= ~1u; sample = 101.254; gate.state090 = 17;
    UpdateSessionDistortionTiming();
    SetDistortionTimingCode(1, 25, &expected);
    assert(reads == 2 && gate.flags == 0 && Word(gate, 0x94) == 17 && Seconds(gate, 0xa0) == 0.0);
    assert(Word(gate, 0x8c) == 1 && code->encoded == expected.encoded && recording.sequence[0] == static_cast<unsigned int>(expected.encoded));
    assert(!IsDistortionTimingCodeInvalid(code));
    // Playback reads a separate stage cursor's sequence; it does not overwrite
    // the recording buffer. Exercise both valid and invalid recorded words.
    *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(&dialogue) + 0x74) = 1;
    SetDistortionTimingCode(42, 13, &expected); playback.sequence[1] = expected.encoded;
    gate.flags = 0x40; sample = 101.5;
    UpdateSessionDistortionTiming();
    assert(Word(gate, 0x8c) == 2 && code->encoded == expected.encoded && recording.sequence[1] == 0);
    playback.sequence[2] = 0;
    gate.flags = 0x40; sample = 101.6;
    UpdateSessionDistortionTiming();
    SetDistortionTimingCode(999, 99, &expected);
    assert(Word(gate, 0x8c) == 3 && code->encoded == expected.encoded && playback.sequence[2] == 0);
    assert(!IsDistortionTimingCodeInvalid(code));

    StageSceneStorageView *stage = static_cast<StageSceneStorageView *>(calloc(1, sizeof(StageSceneStorageView)));
    SecondaryMasterView *master = static_cast<SecondaryMasterView *>(calloc(1, sizeof(SecondaryMasterView)));
    SecondaryActorConstructionView *actor = static_cast<SecondaryActorConstructionView *>(calloc(1, sizeof(SecondaryActorConstructionView)));
    SecondaryReferenceStateView *refs = static_cast<SecondaryReferenceStateView *>(calloc(1, sizeof(SecondaryReferenceStateView)));
    SessionVmOwner43c4View *selection = static_cast<SessionVmOwner43c4View *>(calloc(1, sizeof(SessionVmOwner43c4View)));
    SceneVmRegistryView *renderer = static_cast<SceneVmRegistryView *>(calloc(1, sizeof(SceneVmRegistryView)));
    AsciiSceneView *ascii = static_cast<AsciiSceneView *>(calloc(1, sizeof(AsciiSceneView)));
    unsigned char *workspace = static_cast<unsigned char *>(calloc(1, 0x10000));
    assert(stage && master && actor && refs && selection && renderer && ascii && workspace);
    g_StagePrimary = reinterpret_cast<StageResourceView *>(stage);
    g_SecondaryMaster = master;
    master->slot01c = reinterpret_cast<SecondaryActorDeleteView *>(actor);
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(refs);
    g_SessionOwner43c4 = selection;
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(renderer);
    g_AsciiScene = ascii;
    g_ReplayRecordingWorkspace = reinterpret_cast<ReplayRecordingWorkspacePrefixView *>(workspace);
    SceneAnimationVmView vms[4];
    for (int i = 0; i < 4; ++i)
    {
        vms[i].id = i + 1;
        vms[i].updateNode.Reset(&vms[i]);
        if (i) vms[i - 1].updateNode.InsertAfter(&vms[i].updateNode);
        vms[i].callback = ObserveEvent;
    }
    renderer->first = &vms[0].updateNode;
    renderer->firstTail = &vms[3].updateNode;
    gate.flags = 0;
    assert(SessionDistortionUpdateCallback(&gate) == 1 && SessionDistortionDrawCallback(&gate) == 1);
    assert(eventCount == 0);
    gate.flags = 1 | 2 | 0x20;
    gate.animationIds[0] = 1; gate.animationIds[1] = 2; gate.animationIds[2] = 3; gate.positionId = 4;
    gate.state090 = 0; gate.origin.x = gate.origin.y = gate.origin.z = 0.0f;
    actor->state.world.position.x = 20.0f; actor->state.world.position.y = 40.0f; actor->state.world.position.z = 60.0f;
    refs->position.y = 95.0f;
    stage->scriptFlags = 0x13;
    SetFrame(gate, 119);
    assert(SessionDistortionUpdateCallback(&gate) == 1);
    assert(gate.time.current == 120 && gate.state090 == 1 && stage->scriptFlags == 0x12);
    assert(gate.flags == 7 && eventCount == 3);
    for (int i = 0; i < 3; ++i) assert(eventIds[i] == i + 1 && eventValues[i] == 3 && vms[i].event == 3);
    assert(gate.origin.x == 1.0f && gate.origin.y == 2.0f && gate.origin.z == 3.0f);
    assert(vms[3].offset.x == 225.0f && vms[3].offset.y == 18.0f && vms[3].offset.z == 3.0f);
    refs->position.y = 128.0f; UpdateSessionDistortion(&gate); assert(eventCount == 3 && (gate.flags & 4));
    refs->position.y = 129.0f; UpdateSessionDistortion(&gate); assert(eventCount == 6 && !(gate.flags & 4));
    for (int i = 0; i < 3; ++i) assert(eventIds[i + 3] == i + 1 && eventValues[i + 3] == 2 && vms[i].event == 2);
    gate.rawScore = 12349; gate.limitedScore = 4000; gate.duration = 400;
    SetFrame(gate, 300); UpdateSessionDistortion(&gate); assert(gate.rawScore == 12310);
    gate.flags |= 8; UpdateSessionDistortion(&gate); assert(gate.rawScore == 12310);
    g_SessionHostPrimarySelection = 1; g_SessionHostSecondarySelection = 0; gate.index = 2;
    SessionDistortionRecord *record = reinterpret_cast<SessionDistortionRecord *>(workspace + 2 * 0x45f4 + 2 * 0x90 + 0x66c);
    record->clears = 3; record->attempts = 17;
    ascii->selectedIndex = 0xff123456u;
    vms[2].color = 0x7fffffff;
    AsciiTextQueueFields *queue = reinterpret_cast<AsciiTextQueueFields *>(ascii);
    assert(SessionDistortionDrawCallback(&gate) == 1 && queue->count == 2);
    CheckRequest(queue->requests[0], "   12310", 261.0f);
    CheckRequest(queue->requests[1], "03/17", 356.0f);
    assert(static_cast<unsigned int>(ascii->selectedIndex) == 0xff123456u);
    unsigned int *options = reinterpret_cast<unsigned int *>(ascii->unknown18f94);
    assert(!options[1] && !options[2]);
    gate.flags &= ~2u;
    assert(DrawSessionDistortion(&gate) == 1 && queue->count == 4);
    CheckRequest(queue->requests[2], "$", 275.0f); CheckRequest(queue->requests[3], "03/17", 356.0f);
    gate.animationIds[2] = 99;
    assert(DrawSessionDistortion(&gate) == 1 && !gate.animationIds[2] && queue->count == 4);
    free(workspace); free(ascii); free(renderer); free(selection); free(refs); free(actor); free(master); free(stage); free(replay);
    return 0;
}
