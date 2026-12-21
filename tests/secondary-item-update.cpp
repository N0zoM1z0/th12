#include "SecondaryItemUpdate.hpp"
#include "SecondaryItemAnimation.hpp"
#include "SecondaryItemEndingTransition.hpp"
#include "SecondaryItemPowerPickup.hpp"
#include "SecondaryItemValuePickup.hpp"
#include "SecondaryEndingItemPickup.hpp"
#include "SecondaryEndingController.hpp"
#include "SecondaryActorGeometry.hpp"
#include "SecondaryGrazeValue.hpp"
#include "SecondaryInstructionUi.hpp"
#include "SecondaryProgramExtension.hpp"
#include "SessionGrazeValue.hpp"
#include "SessionHostLifetime.hpp"
#include "SessionLowerCleanup.hpp"
#include "SessionReferencesInitialization.hpp"
#include "SessionScore.hpp"
#include "SessionValueQueue.hpp"
#include "AnimationVmFixedEvents.hpp"
#include "AnimationVmOffsetEvent.hpp"
#include "InputBackend.hpp"
#include "ReplayInputRepeat.hpp"
#include "SceneAnimationFactory.hpp"
#include "SoundEffectEnqueue.hpp"
#include "StageTween.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

extern "C" { unsigned int ItemUpdateSettings[0xc0 / 4]; }
#pragma comment(linker,"/alternatename:?g_SessionSettings@@3USessionSettingsPrefixView@@A=_ItemUpdateSettings")

float g_AnimationTimeScale = 1.0f;
SecondaryActorReferencesView *g_SecondaryActorReferences;
SecondaryHostFilesView *g_SecondaryActorFiles;
RenderBatchView *g_RenderBatch;
InputStateView g_InputState;
void *g_SessionOwner43e4, *g_SessionOwner4534;
SecondaryDialogueSessionView *g_SecondaryDialogueSession;

namespace
{
SecondaryItemPoolView *pool;
SessionReferencesLifetimePrefixView *reference;
SessionReferencesInitializationFields *bounds;
SecondaryEndingControllerView ending;
SecondaryEndingControllerView *endingAngleReplacement;
const CameraVector *endingAnglePosition;
SessionReferenceConfigurationValues config;
SceneAnimationVmView *effect;
SceneAnimationFileView file;
SecondaryItemView *effectCallbackItem;
SecondaryItemView *releaseCallbackItem;
RenderBatchView *effectLookupRenderer;
unsigned int effectCallbackId;
int trace[32], used;
int popupValue;
unsigned int popupColor, releasedEffectId;

void Record(int value)
{
    assert(used < sizeof(trace) / sizeof(*trace));
    trace[used++] = value;
}
void Expect(const int *values, size_t count)
{
    assert(used == count && (!count || !memcmp(trace, values, count * sizeof(int))));
    used = 0;
}
void Reset()
{
    memset(pool, 0, sizeof(*pool));
    memset(reference, 0, sizeof(*reference));
    memset(&g_InputState, 0, sizeof(g_InputState));
    memset(&ending, 0, sizeof(ending));
    g_SessionOwner4534 = &ending;
    endingAngleReplacement = 0;
    endingAnglePosition = 0;
    memset(ItemUpdateSettings, 0, sizeof(ItemUpdateSettings));
    reference->state = 2;
    reference->data = &config;
    config.value08 = 9.0f;
    g_AnimationTimeScale = 1.0f;
    g_RenderBatch = effectLookupRenderer = 0;
    effectCallbackItem = releaseCallbackItem = 0;
    effectCallbackId = 0;
    releasedEffectId = ~0u;
    used = 0;
}
SecondaryItemView &Item(int index, int state, int type, float x, float y)
{
    SecondaryItemView &item = pool->records[index];
    item.state = state;
    item.type = type;
    item.position.x = x;
    item.position.y = y;
    item.firstTime.SetFrame(-1);
    item.secondTime.SetFrame(-1);
    return item;
}

void WalkAndDelay()
{
    Reset();
    pool->ringIssues = 17;
    pool->unknown666fd4 = 61;
    SecondaryItemView &delay = Item(0, 5, 9, 7, 8);
    SecondaryItemView &last = Item(2663, 1, 1, 5, 4);
    delay.variant = 1;
    last.velocity.x = 4;
    last.velocity.y = -2;
    last.velocityZ = -10;
    last.primaryVm.flags.value = 1;
    last.secondaryVm.flags.value = 1;
    last.animationId = 72;
    g_AnimationTimeScale = 0.5f;
    assert(UpdateSecondaryItemPool(pool) == 1);
    assert(delay.state == 5 && delay.variant == 0 && delay.firstTime.current == 0);
    assert(last.position.x == 7 && last.position.y == 3 && last.position.z == -5);
    assert(last.firstTime.fraction == 0.5f && pool->unknown666fd4 == 1 && pool->ringIssues == 0);
    assert(effect->offset.x == 231 && effect->offset.y == 19 && effect->offset.z == -5);
    const int walked[] = {61, 61, 62};
    Expect(walked, 3);
    UpdateSecondaryItemPool(pool);
    assert(delay.state == 2 && delay.variant == -1 && delay.position.x == 7);
    assert(delay.firstTime.fraction == 0 && pool->unknown666fd4 == 1);
    assert(delay.primaryVm.scriptId == 174 && delay.primaryVm.file == &file);
    const int rebound[] = {60, 61, 61, 62};
    Expect(rebound, 4);
}

void EffectLookupAfterEmbeddedUpdates()
{
    // The second embedded VM may change both the effect ID and renderer.
    // The lookup stub only observes these opaque pointers; it cannot dereference them.
    static int originalRendererToken, replacementRendererToken;
    for (int replace = 0; replace < 2; ++replace)
    {
        Reset();
        SecondaryItemView &item = Item(0, 1, 1, -5.0f, 21.0f);
        item.primaryVm.flags.value = item.secondaryVm.flags.value = 1;
        item.animationId = replace ? 0 : 72;
        effectCallbackItem = &item;
        effectCallbackId = replace ? 72 : 0;
        g_RenderBatch = reinterpret_cast<RenderBatchView *>(&originalRendererToken);
        effectLookupRenderer = reinterpret_cast<RenderBatchView *>(&replacementRendererToken);
        effect->offset.x = effect->offset.y = effect->offset.z = -1.0f;

        assert(UpdateSecondaryItemPool(pool) == 1);
        assert(item.animationId == effectCallbackId && g_RenderBatch == effectLookupRenderer);
        const int events[] = {61, 61, 62};
        Expect(events, replace ? 3 : 2);
        assert(effect->offset.x == (replace ? 219.0f : -1.0f));
        assert(effect->offset.y == (replace ? 37.0f : -1.0f));
        assert(effect->offset.z == (replace ? 0.0f : -1.0f));
        assert(pool->unknown666fd4 == 1 && item.firstTime.current == 1);
    }
    Reset();
}

void ReferenceTransitions()
{
    Reset();
    reference->state = 4;
    reference->position.x = 150.0f;
    reference->position.y = 101.0f;
    SecondaryItemView &first = Item(0, 2, 1, 100, 100);
    first.velocity.y = 1;
    UpdateSecondaryItemPool(pool);
    assert(first.position.x == 109 && first.position.y == 101);
    assert(first.state == 1 && !first.velocity.x && !first.velocity.y);
    // Reference state 4 prevents ordinary attraction, but the outer pickup
    // rectangle still has its own input-dependent gate.
    Reset();
    reference->state = 4;
    reference->position.y = 120;
    bounds->lower2.x = 5;
    bounds->lower2.y = 8;
    bounds->upper2.x = 10;
    bounds->upper2.y = 12;
    bounds->retainedLower2 = bounds->lower2;
    bounds->retainedUpper2.x = 7;
    bounds->retainedUpper2.y = 12;
    SecondaryItemView &outer = Item(1, 1, 1, 8, 10);
    SecondaryItemView &boundary = Item(2, 1, 1, 7, 12);
    UpdateSecondaryItemPool(pool);
    assert(outer.state == 1);
    assert(boundary.state == 4 && boundary.unknown9bc == 0x40400000);
    reinterpret_cast<ReplayInputRepeatView &>(g_InputState).current = 8;
    UpdateSecondaryItemPool(pool);
    assert(outer.state == 4 && outer.unknown9bc == 0x40400000);
}

void ReferenceHomingMotion()
{
    const int states[] = {3, 4, 8};
    for (int i = 0; i < 3; ++i)
        for (int sign = -1; sign <= 1; sign += 2)
        {
            Reset();
            g_AnimationTimeScale = 0.5f;
            reference->position.x = 100.0f;
            reference->position.y = 120.0f + sign * 60.0f;
            SecondaryItemView &item = Item(11, states[i], 1, 100.0f, 120.0f);
            const float initialSpeed = 3.0f;
            memcpy(&item.unknown9bc, &initialSpeed, sizeof(initialSpeed));
            item.unknown984 = initialSpeed;
            SetStageTimer(&item.firstTime, 60);
            assert(UpdateSecondaryItemPool(pool) == 1);
            assert(item.state == states[i]);
            assert(item.position.x == 100.0f && item.position.y == 120.0f + sign * 1.5f);
            float speed;
            memcpy(&speed, &item.unknown9bc, sizeof(speed));
            assert(speed == (states[i] == 8 ? 3.0f : 3.2f));
            assert(item.unknown984 == (states[i] == 8 ? 3.2f : 3.0f));
            Expect(NULL, 0);
        }
}

void ReferenceHomingRoundsVelocity()
{
    for (int state = 3; state <= 4; ++state)
        for (int sign = -1; sign <= 1; sign += 2)
        {
            Reset();
            g_AnimationTimeScale = 0.75f;
            reference->position.x = 100.0f;
            reference->position.y = 180.0f;
            SecondaryItemView &item = Item(11, state, 1, 100.0f, 120.0f);
            const float speedLimit = 12.0f;
            memcpy(&item.unknown9bc, &speedLimit, sizeof(speedLimit));
            item.unknown984 = 2.0f;
            // The exact Z product ends in .5. Round it to even before
            // cancellation with position, not after the addition.
            item.velocityZ = sign * 16777218.0f;
            item.position.z = sign * -12582914.0f;
            assert(UpdateSecondaryItemPool(pool) == 1);
            assert(item.state == state && item.position.z == 0.0f);
            assert(item.position.x == 100.0f && item.position.y == 129.0f);
            float speed;
            memcpy(&speed, &item.unknown9bc, sizeof(speed));
            assert(speed == speedLimit && item.unknown984 == 2.0f);
            assert(item.firstTime.fraction == 0.75f && pool->unknown666fd4 == 1);
            Expect(NULL, 0);
        }
}

void EndingHomingUsesLiveController()
{
    SecondaryActorConstructionView *actor = static_cast<SecondaryActorConstructionView *>(calloc(1, sizeof(*actor)));
    assert(actor);
    for (int sign = -1; sign <= 1; sign += 2)
    {
        Reset();
        ending.unknown02c = 1;
        ending.time.current = 60;
        SecondaryEndingControllerView replacement = ending;
        replacement.time.current = 600;
        replacement.actor = actor;
        // The original controller has no actor. Only the replacement selected
        // by the angle call supplies the range target and acceleration time.
        actor->state.world.position.x = (sign < 0) ? 100.0f : 0.0f;
        actor->state.world.position.y = 0.0f;
        g_AnimationTimeScale = 0.75f;
        SecondaryItemView &item = Item(0, 7, 1, 4.0f, 3.0f);
        const float initialSpeed = 1.0f;
        memcpy(&item.unknown9bc, &initialSpeed, sizeof(initialSpeed));
        item.velocityZ = sign * 16777218.0f;
        item.position.z = sign * -12582914.0f;
        endingAnglePosition = &item.position;
        endingAngleReplacement = &replacement;
        assert(UpdateSecondaryItemPool(pool) == 1);
        assert(!endingAngleReplacement && item.position.z == 0.0f);
        assert(item.position.x == 4.75f && item.position.y == 3.0f);
        float speed;
        memcpy(&speed, &item.unknown9bc, sizeof(speed));
        assert(speed == static_cast<float>(1.0 + static_cast<double>(0.05f) + static_cast<double>(0.02f)));
        if (sign < 0)
        {
            assert(item.state == 7 && pool->unknown666fd4 == 1);
            Expect(NULL, 0);
        }
        else
        {
            assert(item.state == 0 && pool->unknown666fd4 == 0);
            const int pickedUp[] = {38, 70};
            Expect(pickedUp, 2);
        }
        g_SessionOwner4534 = &ending;
    }
    free(actor);
}

void ValueEffectsAndExpiry()
{
    Reset();
    SecondaryItemView &item = Item(9, 6, 13, 20, 10);
    ItemUpdateSettings[3] = 2;
    ItemUpdateSettings[4] = 3;
    SetStageTimer(&item.secondTime, 91);
    UpdateSecondaryItemPool(pool);
    assert(item.animationId == 72 && item.unknown9c4 == 1);
    assert(item.firstTime.current == 0 && item.secondTime.current == 90);
    const int begun[] = {63, 64, 110, 62};
    Expect(begun, 4);
    item.position.x = 100;
    SetStageTimer(&item.secondTime, 150);
    UpdateSecondaryItemPool(pool);
    assert(item.type == 14 && item.secondTime.current == 1 && item.animationId == 0);
    const int rotate[] = {65, 60, 53, 66, 66};
    Expect(rotate, 5);
    item.animationId = 72;
    item.position.x = 208;
    SetStageTimer(&item.firstTime, 1200);
    ItemUpdateSettings[0x8c / 4] = static_cast<unsigned int>(-1023);
    UpdateSecondaryItemPool(pool);
    assert(item.state == 0 && item.animationId == 0 && pool->unknown666fd4 == 0);
    assert(static_cast<int>(ItemUpdateSettings[0x8c / 4]) == -1024);
    const int expired[] = {66};
    Expect(expired, 1);
}

void EqualValueQueueEffects()
{
    // Both the base and rotating variants select the event for their value.
    for (int type = 10; type <= 15; ++type)
    {
        Reset();
        SecondaryItemView &item = Item(9, 6, type, 100, 100);
        SessionValueQueueView &queue = *reinterpret_cast<SessionValueQueueView *>(ItemUpdateSettings + 3);
        const int value = (type - 10) % 3 + 1;
        queue.values[0] = queue.values[1] = value;
        queue.count = 2;
        UpdateSecondaryItemPool(pool);
        assert(item.animationId == 72);
        const int begun[] = {64, 106 + value, 62};
        Expect(begun, 3);
        UpdateSecondaryItemPool(pool);
        const int retained[] = {62};
        Expect(retained, 1);
        queue.count = 3;
        UpdateSecondaryItemPool(pool);
        assert(!item.animationId);
        const int released[] = {66};
        Expect(released, 1);
    }
}

void ComplementaryValueQueueEffects()
{
    const int pair[3][2] = {{2, 3}, {1, 3}, {1, 2}};
    for (int group = 0; group < 3; ++group)
        for (int reverse = 0; reverse < 2; ++reverse)
        {
            Reset();
            SecondaryItemView &item = Item(9, 6, 10 + group + 3 * reverse, 100, 100);
            SessionValueQueueView &queue = *reinterpret_cast<SessionValueQueueView *>(ItemUpdateSettings + 3);
            queue.values[0] = pair[group][reverse];
            queue.values[1] = pair[group][1 - reverse];
            queue.count = 2;
            UpdateSecondaryItemPool(pool);
            assert(item.animationId == 72);
            const int begun[] = {64, 110, 62};
            Expect(begun, 3);
        }
}

void MismatchedValueQueueEffects()
{
    for (int type = 10; type <= 15; ++type)
    {
        const int value = (type - 10) % 3 + 1;
        const int other = value % 3 + 1;
        const int mismatches[][2] = {{value, other}, {other, value}, {0, other}};
        for (unsigned int p = 0; p < sizeof(mismatches) / sizeof(mismatches[0]); ++p)
            for (int live = 0; live < 2; ++live)
            {
                Reset();
                SecondaryItemView &item = Item(9, 6, type, 100, 100);
                const unsigned int id = live ? 72u : 0u;
                item.animationId = id;
                releaseCallbackItem = &item;
                SessionValueQueueView &queue = *reinterpret_cast<SessionValueQueueView *>(ItemUpdateSettings + 3);
                queue.values[0] = mismatches[p][0];
                queue.values[1] = mismatches[p][1];
                queue.count = 2;
                UpdateSecondaryItemPool(pool);
                assert(releasedEffectId == id && !item.animationId);
                assert(item.state == 6 && item.type == type && item.firstTime.current == 1);
                const int released[] = {66};
                Expect(released, 1);
            }
    }
}

void Collection()
{
    Reset();
    reference->state = 4;
    reference->position.y = 278.0f;
    SecondaryItemView &point = Item(0, 1, 2, 0, 0);
    point.animationId = 72;
    SecondaryItemView &bonus = Item(1, 8, 17, 0, 0);
    bonus.position.y = 0;
    bonus.animationId = 72;
    SecondaryEndingItemFields params = {1, 2, 3, 0.5f};
    memcpy(bonus.unknown9c8, &params, sizeof(params));
    UpdateSecondaryItemPool(pool);
    assert(point.state == 0 && bonus.state == 0 && pool->unknown666fd4 == 0);
    assert(ItemUpdateSettings[1] == 500 + 4000);
    assert(popupValue == 4000 && popupColor == 0xffffff00u);
    const int collected[] = {67, 68, 38, 101, 39, 69, 69, 67, 68, 38, 101};
    Expect(collected, sizeof(collected) / sizeof(*collected));

    Reset();
    SecondaryActorConstructionView *actor = static_cast<SecondaryActorConstructionView *>(calloc(1, sizeof(*actor)));
    assert(actor);
    ending.unknown02c = 1;
    ending.time.current = 60;
    ending.actor = actor;
    ending.mode = 1;
    SecondaryItemView &endingItem = Item(0, 1, 1, 4, 3);
    UpdateSecondaryItemPool(pool);
    assert(endingItem.state == 0 && pool->unknown666fd4 == 0);
    const int endingTrace[] = {38, 70};
    Expect(endingTrace, 2);
    free(actor);
}
}

// Observe provider boundaries; the worker, the callback, timer logic, the
// ending transition and reference homing math use the maintained sources.
void SceneAnimationVmView::Reset() {}
void SceneAnimationFileView::BindScript(SceneAnimationVmView *vm, int script)
{ assert(this == &file); vm->file = this; vm->scriptId = script; Record(60); }
int __stdcall ExecuteAnimationVm(AnimationVmView *vm)
{
    Record(61);
    if (effectCallbackItem && vm == reinterpret_cast<AnimationVmView *>(&effectCallbackItem->secondaryVm))
    {
        effectCallbackItem->animationId = effectCallbackId;
        g_RenderBatch = effectLookupRenderer;
    }
    return 0;
}
AnimationVmView *__stdcall FindAnimationVmById(RenderBatchView *renderer, AnimationVmId id)
{
    assert(renderer == effectLookupRenderer && id.value == 72);
    Record(62);
    return reinterpret_cast<AnimationVmView *>(effect);
}
AnimationVmId SceneAnimationFileView::CreateVmId(int script, const CameraVector *position, int layer, unsigned int flags)
{ assert(this == &file && script == 211 && layer == 23 && !position && !flags); Record(64); return 72; }
void __stdcall SignalSecondaryAnimationEvent(AnimationVmId id, short event)
{ assert(id.value == 72); Record(100 + event); }
void __stdcall ReleaseSecondaryAnimation(AnimationVmId id)
{
    Record(66);
    assert(id.value <= 72);
    releasedEffectId = id.value;
    if (releaseCallbackItem) releaseCallbackItem->animationId = 71;
}
void __stdcall NotifyAnimationVmOffsetEvent(AnimationEventVmView *, int selector) { assert(selector == 0); Record(63); }
void __stdcall NotifyAnimationVmEvent2(AnimationEventVmView *) { Record(65); }
void __stdcall NotifyAnimationVmEvent3(AnimationEventVmView *) { Record(75); }
void __stdcall QueuePositionedSound(int id, float) { Record(id); }
void __stdcall PublishActorInstructionPopup(int value, const CameraVector *, unsigned int color)
{ popupValue = value; popupColor = color; Record(67); }
void SessionScoreView::AddRawScore(int value) { score += value; Record(68); }
void SecondaryItemView::ApplyPowerPickup() { Record(69); }
float __stdcall SecondaryEndingItemAngle(const CameraVector *position)
{
    if (endingAngleReplacement)
    {
        assert(position == endingAnglePosition && g_SessionOwner4534 == &ending);
        g_SessionOwner4534 = endingAngleReplacement;
        endingAngleReplacement = 0;
    }
    return 0.0f;
}
void __stdcall CollectSecondaryEndingItem(int type) { assert(type == 1); Record(70); }
int __stdcall GetRoundedSessionGrazeValue(const SecondaryGrazeSettingsView *) { return 1000; }
int __stdcall ApplySecondaryItemValuePickup(SecondaryItemView *, int) { assert(false); return 0; }
void __stdcall AddSecondaryGrazeValue(SecondaryGrazeSettingsView *, float) { assert(false); }
int __stdcall AdjustSessionSettingValue(SessionSettingsPrefixView *, int) { assert(false); return 0; }
void __stdcall RefreshSecondaryReferenceEmitters(SecondaryActorReferencesView *) { assert(false); }
void GrantSessionLife(SessionSettingsPrefixView *) { assert(false); }
void AddSessionLifeFragments(SessionSettingsPrefixView *, int) { assert(false); }
void GrantSessionBomb(SessionSettingsPrefixView *) { assert(false); }
void AddSessionBombFragments(SessionSettingsPrefixView *) { assert(false); }

int main()
{
    pool = static_cast<SecondaryItemPoolView *>(calloc(1, sizeof(*pool)));
    reference = static_cast<SessionReferencesLifetimePrefixView *>(calloc(1, sizeof(*reference)));
    bounds = reinterpret_cast<SessionReferencesInitializationFields *>(reference);
    effect = static_cast<SceneAnimationVmView *>(calloc(1, sizeof(*effect)));
    g_SecondaryActorFiles = static_cast<SecondaryHostFilesView *>(calloc(1, sizeof(*g_SecondaryActorFiles)));
    g_SessionOwner43e4 = calloc(1, sizeof(SessionHostStorageView));
    g_SessionOwner4534 = &ending;
    assert(pool && reference && effect && g_SecondaryActorFiles && g_SessionOwner43e4);
    g_SecondaryActorFiles->file = reinterpret_cast<AnimationFileView *>(&file);
    g_SecondaryActorReferences = reinterpret_cast<SecondaryActorReferencesView *>(reference);
    WalkAndDelay();
    EffectLookupAfterEmbeddedUpdates();
    ReferenceTransitions();
    ReferenceHomingMotion();
    ReferenceHomingRoundsVelocity();
    EndingHomingUsesLiveController();
    ValueEffectsAndExpiry();
    EqualValueQueueEffects();
    ComplementaryValueQueueEffects();
    MismatchedValueQueueEffects();
    Collection();
    // The real callback uses the same worker when the dialogue gate is open.
    assert(SessionRetainedPoolUpdateCallback(pool) == 1);
    free(g_SessionOwner43e4);
    free(g_SecondaryActorFiles);
    free(effect);
    free(reference);
    free(pool);
    return 0;
}
