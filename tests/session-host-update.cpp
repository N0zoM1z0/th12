#include "SessionHostUpdate.hpp"
#include "ReplayEndMenu.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "SceneAnimationFactory.hpp"
#include "SceneAnimationVm.hpp"
#include "SceneTransitionCreation.hpp"
#include "SecondaryActorConstruction.hpp"
#include "SecondaryReferenceState.hpp"
#include "SessionHostEvents.hpp"
#include "SessionHostState.hpp"
#include "SessionRetainedAnimationConstruction.hpp"
#include "SessionRetainedCompletion.hpp"
#include "SessionScore.hpp"
#include "StageTween.hpp"
#include <assert.h>
#include <new>
#include <stdio.h>

MainRuntimeView g_MainRuntime;
RenderBatchView *g_RenderBatch;
SecondaryMasterView *g_SecondaryMaster;
void *g_SessionOwner43e4;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;
SecondaryActorReferencesView *g_SecondaryActorReferences;
StageDistortionGateView *g_StageDistortionGate;
SessionSettingsPrefixView g_SessionSettings;
unsigned int g_StageVariant;
float g_AnimationTimeScale = 1.0f;

namespace
{
template<class T> struct FixtureStorage
{
    __declspec(align(8)) unsigned char bytes[sizeof(T)];
    T &view() { return *reinterpret_cast<T *>(bytes); }
};
FixtureStorage<SessionHostStorageView> hostStorage;
FixtureStorage<SecondaryActorConstructionView> actorStorage;
FixtureStorage<SecondaryMasterView> masterStorage;
FixtureStorage<SceneVmRegistryView> registryStorage;
FixtureStorage<SceneAnimationVmView> vmStorage[3];
SecondaryReferenceStateView references;
SecondaryDialogueSessionView dialogue;
StageDistortionGateView distortion;
SessionHostStorageView &host = hostStorage.view();
SecondaryActorConstructionView &actor = actorStorage.view();
SecondaryMasterView &master = masterStorage.view();
SceneAnimationVmView &root = vmStorage[0].view(), &related = vmStorage[1].view(), &marked = vmStorage[2].view();
SceneVmNodeView rootNode, markedNode;
AnimationBindingNodeView relatedNode;
SceneAnimationVmView *executions[24];
int executionCount, effectLookup, effects, sounds, transitionCount, menuCount;
int notified[16], notificationCount, spriteIndices[2], createdScripts[12], creations;
int observedSpriteCount;
SessionRetainedAnimationStorageView *replacement;
SessionRetainedAnimationStorageView *expectedChild;
int childResult;

StageTimerView &Elapsed() { return *reinterpret_cast<StageTimerView *>(hostStorage.bytes + 0x6cc0); }
int &FinishFrames() { return *reinterpret_cast<int *>(hostStorage.bytes + 0x6d4c); }
int &Markers() { return *reinterpret_cast<int *>(hostStorage.bytes + 0x6cf4); }
float &Ratio() { return *reinterpret_cast<float *>(hostStorage.bytes + 0x6ce8); }
unsigned int &Alpha() { return host.finalVm.color; }
void PrepareFrame()
{
    executionCount = effects = sounds = notificationCount = observedSpriteCount = creations = 0;
}
void AssertVmOrder(bool final)
{
    assert(executionCount == (final ? 23 : 22));
    for (int i = 0; i < 8; ++i) assert(executions[i] == &host.primaryVms[i]);
    for (int i = 0; i < 8; ++i) assert(executions[8 + i] == &host.secondaryVms[i]);
    for (int i = 0; i < 2; ++i) assert(executions[16 + i] == &host.pairedVms[i]);
    for (int i = 0; i < 4; ++i) assert(executions[18 + i] == &host.auxiliaryVms[i]);
    if (final) assert(executions[22] == &host.finalVm);
}
void __fastcall RecordVmEvent(AnimationEventVmView *vm, int event)
{
    assert(vm->event != event);
    notified[notificationCount++] = event;
}
}

int __stdcall ExecuteAnimationVm(AnimationVmView *vm)
{
    assert(executionCount < 24);
    executions[executionCount++] = reinterpret_cast<SceneAnimationVmView *>(vm);
    return 0;
}
AnimationVmView *__stdcall FindAnimationVmById(RenderBatchView *renderer, AnimationVmId id)
{
    assert(renderer == g_RenderBatch && id.value == 999);
    ++effectLookup;
    return 0;
}
void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id, short event)
{
    assert(event >= 1 && event <= 3);
    if (event == 1) assert(id.value != 0);
    ++effects;
}
AnimationVmId __stdcall CreateSceneAnimationVmId(void *file, int script, int layer,
    const CameraVector *offset, unsigned int flags)
{
    assert(file == host.attachedFile && layer == 23 && !offset && !flags);
    createdScripts[creations++] = script;
    return AnimationVmId(1000 + script);
}
AnimationVmId SceneAnimationFileView::CreateVmId(int script, const CameraVector *position,
    int layer, unsigned int flags)
{
    return CreateSceneAnimationVmId(this, script, layer, position, flags);
}
int AnimationDocumentView::BindSprite(AnimationVmView *vm, int sprite)
{
    assert(vm == reinterpret_cast<AnimationVmView *>(&host.pairedVms[observedSpriteCount]));
    spriteIndices[observedSpriteCount++] = sprite;
    return 0;
}
void __fastcall QueueMenuSound(int, int sound) { assert(sound == 11 || sound == 12); ++sounds; }
void __stdcall InitializeSceneTransition(SceneTransitionView *transition, int kind, int duration,
    int value0, int value1, int value2, int priority)
{
    assert(transition->flags == 2 && !transition->time.flags);
    assert(kind == 5 && duration == 200 && !value0 && !value1 && !value2 && priority == 70);
    ++transitionCount;
    operator delete(transition);
}
void __cdecl ShowReplayEndMenu() { ++menuCount; }
int __stdcall ExecuteSessionRetainedAnimation(SessionRetainedAnimationStorageView *child)
{
    assert(child == expectedChild);
    if (replacement)
        host.animations = reinterpret_cast<SessionRetentionAnimationsPrefixView *>(replacement);
    return childResult;
}

int main()
{
    g_SecondaryDialogueSession = &dialogue;
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(&references);
    g_StageDistortionGate = &distortion;
    g_RenderBatch = reinterpret_cast<RenderBatchView *>(&registryStorage.view());
    Elapsed().scale = &g_AnimationTimeScale;
    host.time.scale = &g_AnimationTimeScale;
    host.flags = 0x210;
    FinishFrames() = 179;
    SessionHostEventFieldsView &effect = *reinterpret_cast<SessionHostEventFieldsView *>(&host);
    effect.effectId = 999;
    effect.effectActive = 1;
    references.position.x = -65.0f;
    references.position.y = 417.0f;
    for (int i = 0; i < 4; ++i) host.auxiliaryVms[i].callback = RecordVmEvent;
    assert(SessionHostUpdateCallback(&host) == 1);
    AssertVmOrder(false);
    assert(effectLookup == 1 && !effect.effectId && !effect.effectActive);
    assert(transitionCount == 1 && notificationCount == 4 && notified[0] == 3 && notified[3] == 3);
    assert(host.time.current == 1 && Elapsed().current == 1 && (host.flags & 1));

    PrepareFrame();
    references.position.y = 399.0f;
    FinishFrames() = 379;
    g_MainRuntime.flags = 0x2000;
    assert(SessionHostUpdateCallback(&host) == 1);
    AssertVmOrder(false);
    assert(notificationCount == 4 && notified[0] == 2 && !(host.flags & 1));
    assert(reinterpret_cast<SessionMainRuntimePrefixView *>(&g_MainRuntime)->mode == 2);
    PrepareFrame();
    *reinterpret_cast<int *>(dialogue.unknown010 + 0x64) = 1;
    assert(SessionHostUpdateCallback(&host) == 1 && menuCount == 1);

    PrepareFrame();
    g_SecondaryMaster = &master;
    master.slot01c = reinterpret_cast<SecondaryActorDeleteView *>(&actor);
    actor.state.counter.value = 10;
    actor.state.counter.unknown004 = 20;
    actor.state.counter.unknown008 = 699;
    actor.state.world.position.x = -65.0f;
    references.position.y = 64.0f;
    host.flags = 0;
    g_StageVariant = 7;
    Markers() = 2;
    host.pairedVms[0].file = host.pairedVms[1].file = reinterpret_cast<AnimationDocumentView *>(&host);
    host.pairedVms[0].callback = host.pairedVms[1].callback = host.finalVm.callback = RecordVmEvent;
    SessionHostLoadedFieldsView &digits = *reinterpret_cast<SessionHostLoadedFieldsView *>(&host);
    digits.stateIndex0 = 4;
    digits.stateIndex1 = 6;
    g_AnimationTimeScale = 0.5f;
    assert(SessionHostUpdateCallback(&host) == 1);
    AssertVmOrder(true);
    assert(sounds == 1 && observedSpriteCount == 2 && spriteIndices[0] == 243 && spriteIndices[1] == 247);
    assert(notificationCount == 3 && notified[0] == 9 && notified[1] == 9 && notified[2] == 7);
    assert(effects == 3 && creations == 3 && createdScripts[0] == 119 && createdScripts[1] == 53 && createdScripts[2] == 54);
    assert((host.flags & 0xf) == 10 && Ratio() == 0.025f && digits.stateIndex1 == 4);
    assert(host.finalVm.offset.x == 159.0f && host.finalVm.offset.y == 480.0f && (Alpha() >> 24) == 64);
    assert(Elapsed().current == 3 && Elapsed().fraction == 3.5f);

    PrepareFrame();
    references.position.y = 80.0f;
    Markers() = 1;
    actor.state.counter.unknown008 = 399;
    assert(SessionHostUpdateCallback(&host) == 1);
    AssertVmOrder(true);
    assert(effects == 3 && !creations && !host.resetWords[1] && !(host.flags & 8));
    assert(notificationCount == 1 && notified[0] == 8);

    PrepareFrame();
    g_SecondaryMaster = 0;
    FixtureStorage<SessionRetainedAnimationStorageView> oldChildStorage = {};
    SessionRetainedAnimationStorageView &oldChild = oldChildStorage.view();
    oldChild.firstTime.scale = &g_AnimationTimeScale;
    expectedChild = &oldChild;
    host.animations = reinterpret_cast<SessionRetentionAnimationsPrefixView *>(expectedChild);
    assert(SessionHostUpdateCallback(&host) == 1);
    assert(oldChild.firstTime.fraction == 0.5f && oldChild.firstTime.current == 0);
    assert(effects == 1 && !host.transitionId && !Ratio());

    PrepareFrame();
    replacement = static_cast<SessionRetainedAnimationStorageView *>(operator new(sizeof(*replacement)));
    memset(replacement, 0, sizeof(*replacement));
    replacement->animationIds[0] = 15;
    replacement->animationIds[7] = 16;
    root.id = 15;
    marked.id = 16;
    rootNode.vm = &root;
    markedNode.vm = &marked;
    registryStorage.view().first = &rootNode;
    registryStorage.view().second = &markedNode;
    relatedNode.vm = reinterpret_cast<AnimationBindingVmView *>(&related);
    reinterpret_cast<AnimationBindingVmView *>(&root)->related = &relatedNode;
    childResult = 1;
    assert(SessionHostUpdateCallback(&host) == 1);
    assert(!host.animations && oldChild.firstTime.fraction == 0.5f);
    assert((root.flags.value & related.flags.value & marked.flags.value) == 0x10000000);
    PrepareFrame();
    g_SessionOwner43e4 = &host;
    g_StageVariant = 7;
    SessionScoreView &score = *reinterpret_cast<SessionScoreView *>(&g_SessionSettings);
    score.score = 999990000;
    host.time.flags = 0;
    host.time.fraction = 21.0f;
    StartSessionRetainedCompletion();
    assert(creations == 1 && createdScripts[0] == 85);
    assert(*reinterpret_cast<unsigned int *>(hostStorage.bytes + 0x6cac) == 1085);
    assert(*reinterpret_cast<int *>(hostStorage.bytes + 0x6d48) == 7000000);
    assert(score.score == 999999999 && (host.flags & 0x200));
    assert(host.time.scale == &g_AnimationTimeScale && host.time.flags == 1);
    assert(host.time.previous == -1 && host.time.current == 0 && host.time.fraction == 0.0f);

    PrepareFrame();
    g_StageVariant = 2;
    score.score = -10;
    StartSessionRetainedCompletion();
    assert(creations == 1 && score.score == 199990 && host.time.previous == -1);
    puts("host finish, VM order, display, clocks, retained-child retirement and bonus");
}
