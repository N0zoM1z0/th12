#include "SecondaryActorStateUpdate.hpp"
#include "SecondaryActorPosition.hpp"
#include "SecondaryActorTween.hpp"
#include "SecondaryActorServices.hpp"
#include "SecondaryActorThresholds.hpp"
#include "SecondaryActorEnding.hpp"
#include "SecondaryMotion.hpp"
#include "SecondaryScriptCalls.hpp"
#include "SecondaryReferenceState.hpp"
#include "SecondaryProgramExtension.hpp"
#include "SecondaryContact.hpp"
#include "SecondaryContactClassification.hpp"
#include "SecondaryDamage.hpp"
#include "SecondaryGraze.hpp"
#include "SessionLowerCleanup.hpp"
#include "SessionHostLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "StageSceneObjects.hpp"
#include "SoundEffectEnqueue.hpp"
#include "MainRuntime.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

MainRuntimeView g_MainRuntime;
StageDistortionGateView *g_StageDistortionGate;
SecondaryActorReferencesView *g_SecondaryActorReferences;
void *g_SessionOwner43c4, *g_SessionOwner43e4;
RenderBatchView *g_RenderBatch;
SecondaryMasterView *g_SecondaryMaster;
float g_AnimationTimeScale = 1.0f;

namespace
{
struct Gate
{
    unsigned char opaque[0x78];
    int frame;
    unsigned int flags;
};

template<class T> T *Storage()
{
    T *ptr = static_cast<T *>(calloc(1, sizeof(T)));
    assert(ptr);
    return ptr;
}

Gate before, after;
SecondaryContactOwnerView *contact, *replacement;
SessionVmOwner43c4View *selection, *selectionReplacement;
SceneAnimationVmView *primary;
SceneAnimationFileView distortionFile;
SecondaryActorConstructionView *actor;
int slotCreates, slotPositions, slotRetires;
bool checkDistortionSlot;
int schedulerCalls, resetCalls, damageCalls, referenceCalls, subtractCalls, soundCalls, tweenCalls;
int damageValue, sound, appliedDamage;
bool replaceOwners, moveAtMeshReset, restartScript, stepTweens;
float restartedScale = 0.5f;
SecondaryInstruction initialEntry;

void PublishGate(Gate *gate)
{
    g_StageDistortionGate = reinterpret_cast<StageDistortionGateView *>(gate);
}

void Reset()
{
    memset(actor, 0, sizeof(*actor));
    memset(primary, 0, sizeof(*primary));
    memset(contact, 0, sizeof(*contact));
    memset(replacement, 0, sizeof(*replacement));
    memset(selection, 0, sizeof(*selection));
    memset(selectionReplacement, 0, sizeof(*selectionReplacement));
    g_SessionOwner43c4 = selection;
    memset(&before, 0, sizeof(before));
    memset(&after, 0, sizeof(after));
    PublishGate(&before);
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(contact);
    schedulerCalls = resetCalls = damageCalls = referenceCalls = subtractCalls = soundCalls = tweenCalls = 0;
    damageValue = sound = appliedDamage = 0;
    slotCreates = slotPositions = slotRetires = 0;
    checkDistortionSlot = false;
    replaceOwners = moveAtMeshReset = restartScript = stepTweens = false;
    actor->state.owner = actor;
    actor->state.flags = 0x2000000;
    actor->state.counter.value = 100;
    actor->state.frame.scale = &g_AnimationTimeScale;
    actor->state.timer1690.scale = &g_AnimationTimeScale;
    actor->current = &actor->main;
}

int Update()
{
    return UpdateSecondaryActorState(reinterpret_cast<SecondaryActorStateView *>(&actor->state));
}

void FlashThresholds()
{
    const struct Sample { unsigned int gate; int counter, queued; } samples[] = {
        {1, 199, 36}, {1, 200, 35}, {9, 100, 35}, {8, 899, 36}, {0, 900, 35}
    };
    for (unsigned int i = 0; i < sizeof(samples) / sizeof(*samples); ++i)
    {
        Reset();
        before.frame = 90;
        before.flags = samples[i].gate;
        contact->state = 3;
        actor->state.flags |= 0x400000;
        actor->state.animationIds[0] = 23;
        actor->state.unknown168c = -1;
        actor->state.counter.unknown008 = samples[i].counter;
        damageValue = 10;
        assert(Update() == 0);
        assert(appliedDamage == 10 && soundCalls == 1 && sound == samples[i].queued);
        assert(actor->state.flashFrames == 4 && primary->alternateColor == 0xff0000ffu);
        assert(schedulerCalls == 1 && (actor->state.flags & 0x20000));
        assert(Update() == 0 && schedulerCalls == 1 && soundCalls == 1);
    }
}

void DistortionSlotLifetime()
{
    for (int sample = 0; sample < 3; ++sample)
    {
        Reset();
        checkDistortionSlot = true;
        actor->state.flags |= 0x400000;
        actor->state.world.position.x = 5.0f;
        selection->selectionGate = 1;
        before.frame = sample == 2 ? 113 : 103;
        before.flags = 1;
        actor->state.animationIds[15] = sample ? 73 : 0;
        assert(Update() == 0);
        assert(slotCreates == (sample == 0) && slotPositions == (sample != 2));
        assert(slotRetires == (sample == 2));
        assert(actor->state.animationIds[15] == (sample == 2 ? 0u : 73u));
        const float extent = sample == 2 ? 48.0f : 192.0f;
        assert(actor->state.extentX == extent && actor->state.extentY == extent);
    }
}

void MeshRetainsAmplitudeButResamplesFrame()
{
    Reset();
    actor->state.flags |= 1;
    actor->state.world.position.x = 10.0f;
    actor->state.world.position.y = 20.0f;
    actor->state.meshProgress = 40.0f;
    actor->state.meshLimit = 41.0f;
    actor->state.meshColor = 0xff808080u;
    before.frame = 110;
    after.frame = 111;
    moveAtMeshReset = true;
    RenderVertex vertex = {0}; vertex.x = 300.0f; vertex.y = 40.0f;
    CameraVector position = {264.0f, 36.0f, 0.0f};
    StageMeshView mesh = {1, 1, 0, 0, &vertex, &position};
    actor->state.mesh = reinterpret_cast<VmBindingBlockView *>(&mesh);
    assert(Update() == 0 && resetCalls == 1 && schedulerCalls == 1 && !damageCalls);
    assert(actor->state.snapshot.position.x == 10.0f && actor->state.world.position.x == 20.0f);
    assert(vertex.x == 303.0f && vertex.y == 40.0f && vertex.z == 0.0f);
    assert((vertex.color >> 24) == 59 && actor->state.meshProgress == 42.0f);
    assert(actor->state.frame.current == 1 && actor->state.frame.fraction == 1.0f);
}

void TweenReadsLiveMotionCoordinates()
{
    Reset();
    actor->state.flags |= 1;
    actor->state.localTween.duration = actor->state.offsetTween.duration = 1;
    stepTweens = true;
    assert(Update() == 0 && tweenCalls == 2);
    const CameraVector &local = actor->state.local.velocity;
    const CameraVector &offset = actor->state.offset.velocity;
    assert(local.x == 8.0f && local.y == 1.0f && local.z == 2.0f);
    assert(offset.x == 4.0f && offset.y == 10.0f && offset.z == 5.0f);
}

void DamageSamplesAndThresholdRestart()
{
    const int frames[] = {102, 103, 112, 113};
    for (unsigned int i = 0; i < sizeof(frames) / sizeof(frames[0]); ++i)
    {
        for (int selected = 0; selected < 2; ++selected)
        {
            for (int blocked = 0; blocked < 2; ++blocked)
            {
                Reset();
                actor->state.flags |= 0x400000;
                before.frame = 93; before.flags = 1;
                // The second window uses the new frame, but the active bit
                // already captured before the reference-status callback.
                after.frame = frames[i]; after.flags = 0;
                selectionReplacement->selectionGate = selected;
                replacement->flags = blocked ? 4 : 0;
                replaceOwners = true;
                damageValue = 150;
                assert(Update() == 0);
                assert(referenceCalls == 1 && damageCalls == 1);
                assert(g_SessionOwner43c4 == selectionReplacement && !selection->selectionGate);
                const bool suppressed = !blocked && selected && frames[i] >= 103 && frames[i] <= 112;
                assert(subtractCalls == (suppressed ? 0 : 1));
                assert(appliedDamage == (suppressed ? 0 : (blocked ? 30 : 6)));
            }
        }
    }

    Reset();
    restartScript = true;
    damageValue = 50;
    actor->state.frame.current = 17;
    actor->state.frame.fraction = 17.0f;
    assert(Update() == 0);
    assert(schedulerCalls == 2 && appliedDamage == 10);
    assert(actor->current == &actor->main && actor->main.instruction == &initialEntry);
    assert(actor->state.frame.previous == 0 && actor->state.frame.current == 0 &&
           actor->state.frame.fraction == 0.5f);
}

void Unexpected() { assert(false); abort(); }
}

// Link the actual state body. These fixtures observe its motion, script,
// renderer and host boundaries; they do not stand in for the state dispatch.
void __stdcall UpdateSecondaryActorPosition(SecondaryActorConstructionState *) {}
void __stdcall AdvanceSecondaryMotion(SecondaryMotionView *) {}
void __stdcall ComposeSecondaryMotion(SecondaryMotionView *) {}
AnimationFloatPair __stdcall StepSecondaryActorPairTween(AnimationFloatPairTween *) { Unexpected(); return AnimationFloatPair(0, 0); }
CameraVector __stdcall StepStageVectorTween(StageVectorTween *tween)
{
    assert(stepTweens);
    if (++tweenCalls == 1)
    {
        assert(tween == reinterpret_cast<StageVectorTween *>(&actor->state.localTween));
        CameraVector position = {2.0f, 4.0f, 5.0f};
        actor->state.local.position = position;
    }
    else
    {
        assert(tweenCalls == 2 && tween == reinterpret_cast<StageVectorTween *>(&actor->state.offsetTween));
        CameraVector position = {6.0f, -5.0f, 2.0f};
        actor->state.offset.position = position;
    }
    CameraVector result = {10.0f, 5.0f, 7.0f};
    return result;
}
int __stdcall UpdateSecondaryScripts(SecondaryManager *owner, float delta)
{
    assert(owner == actor);
    if (++schedulerCalls == 1)
    {
        assert(delta == 1.0f);
        if (restartScript) actor->state.frame.scale = &restartedScale;
    }
    else
    {
        assert(schedulerCalls == 2 && restartScript && delta == restartedScale &&
               owner->current->instruction == &initialEntry);
    }
    return 0;
}
void __stdcall ReleaseSecondaryAuxiliaryThreads(SecondaryManager *owner) { assert(restartScript && owner == actor); }
void __stdcall ResetSecondaryMainThread(SecondaryManager *owner) { assert(restartScript && owner == actor); owner->current = &owner->main; }
SecondaryInstruction *__stdcall FindSecondarySubroutine(SecondaryProgramView *, const char *name)
{ assert(restartScript && strcmp(name, "threshold") == 0); return &initialEntry; }
const char *__stdcall SelectSecondaryActorThresholdScript(SecondaryActorConstructionView *self)
{ assert(self == actor); return restartScript && schedulerCalls == 1 ? "threshold" : 0; }
void __stdcall SetStageTimer(StageTimerView *timer, int frame)
{
    assert(restartScript && timer == &actor->state.frame && frame == 0);
    timer->current = frame; timer->previous = frame - 1; timer->fraction = static_cast<float>(frame);
}
int SecondaryCounterView::Subtract(int amount)
{ assert(this == &actor->state.counter); ++subtractCalls; appliedDamage = amount; value -= amount; return value; }
int __stdcall ComputeSecondaryDamage(const CameraVector *, const CameraVector *) { ++damageCalls; return damageValue; }
int __stdcall SecondaryActorReferenceStatus()
{
    ++referenceCalls;
    assert(replaceOwners);
    PublishGate(&after);
    g_SessionOwner43c4 = selectionReplacement;
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(replacement);
    return 1;
}
int __cdecl SecondaryActorDistortionStatus() { return 0; }
int __stdcall EndSecondaryActor(SecondaryActorConstructionView *) { Unexpected(); return 0; }
void __fastcall TrackSecondaryActor(SecondaryActorConstructionView *) { Unexpected(); }
int __stdcall ClassifySecondaryContact(const CameraVector *, float) { Unexpected(); return 0; }
void __stdcall RegisterSecondaryGraze(const CameraVector *) { Unexpected(); }
AnimationVmView *__stdcall FindAnimationVmById(RenderBatchView *, AnimationVmId id)
{ return id.value == 23 ? reinterpret_cast<AnimationVmView *>(primary) : 0; }
int __stdcall ValidateSecondaryAnimationId(unsigned int *id)
{
    if (!checkDistortionSlot) { assert(*id == 0); return 0; }
    assert(id == &actor->state.animationIds[15] && (*id == 0 || *id == 73));
    return *id != 0;
}
AnimationVmView *__stdcall ClearMissingAnimationId(unsigned int *) { Unexpected(); return 0; }
void __stdcall ReleaseSecondaryAnimation(AnimationVmId) { Unexpected(); }
void __stdcall RebindSecondaryAnimation(const unsigned int *, int) { Unexpected(); }
void __stdcall PositionSecondaryAnimationById(const unsigned int *id, const CameraVector *position)
{
    assert(checkDistortionSlot && id == &actor->state.animationIds[15] && *id == 73);
    assert(position == &actor->state.world.position && position->x == (slotCreates ? 8.0f : 5.0f));
    ++slotPositions;
}
void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id, short event)
{
    assert(checkDistortionSlot && id.value == 73 && event == 1);
    ++slotRetires;
}
AnimationVmId SceneAnimationFileView::CreateVmId(int script, const CameraVector *position, int layer, unsigned int flags)
{
    assert(checkDistortionSlot && this == &distortionFile && script == 50 && layer == 10 && !position && !flags);
    assert(actor->state.animationIds[15] == 0 && !slotPositions);
    ++slotCreates;
    actor->state.world.position.x = 8.0f;
    return 73;
}
AnimationVmId __stdcall PublishSceneVmPrimaryBack(SceneAnimationVmView *) { Unexpected(); return 0; }
SceneAnimationVmView *AllocateSceneAnimationVm() { Unexpected(); return 0; }
void SceneAnimationFileView::BindScriptAtPosition(SceneAnimationVmView *, int, const CameraVector *) { Unexpected(); }
void __stdcall QueuePositionedSound(int id, float x) { ++soundCalls; sound = id; assert(x == 0.0f); }
void __stdcall AddStageTimerOffset(StageTimerView *, float) { Unexpected(); }
void __stdcall ResetStageMesh(StageMeshView *, float x, float y, float width, float height)
{
    ++resetCalls;
    assert(moveAtMeshReset && x == -50.0f && y == -40.0f && width == 120.0f && height == 120.0f);
    actor->state.world.position.x = 20.0f;
    PublishGate(&after);
}
extern "C" CameraVector *WINAPI D3DXVec3Normalize(CameraVector *out, const CameraVector *in)
{
    assert(in->x == 20.0f && !in->y && !in->z);
    out->x = 1.0f; out->y = out->z = 0.0f;
    return out;
}

int main()
{
    actor = Storage<SecondaryActorConstructionView>();
    primary = Storage<SceneAnimationVmView>();
    contact = Storage<SecondaryContactOwnerView>();
    replacement = Storage<SecondaryContactOwnerView>();
    selection = Storage<SessionVmOwner43c4View>();
    selectionReplacement = Storage<SessionVmOwner43c4View>();
    g_SessionOwner43e4 = Storage<SessionHostStorageView>();
    g_SecondaryMaster = Storage<SecondaryMasterView>();
    SceneAnimationFileView *file = &distortionFile;
    memcpy(g_SecondaryMaster->unknown048, &file, sizeof(file));
    FlashThresholds();
    DistortionSlotLifetime();
    MeshRetainsAmplitudeButResamplesFrame();
    TweenReadsLiveMotionCoordinates();
    DamageSamplesAndThresholdRestart();
    free(g_SecondaryMaster);
    free(g_SessionOwner43e4);
    free(selectionReplacement);
    free(selection);
    free(replacement);
    free(contact);
    free(primary);
    free(actor);
    return 0;
}
