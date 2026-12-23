#include "SecondaryItemUpdate.hpp"
#include "SecondaryItemAnimation.hpp"
#include "SecondaryItemEndingTransition.hpp"
#include "SecondaryItemPowerPickup.hpp"
#include "SecondaryItemValuePickup.hpp"
#include "SecondaryEndingItemPickup.hpp"
#include "SecondaryEndingController.hpp"
#include "SecondaryActorGeometry.hpp"
#include "SecondaryGraze.hpp"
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
#include "StageSceneDrawing.hpp"
#include "StageTween.hpp"

// Native predicates load single-precision literals, which VC9 emits only in its
// fast model; the vector step below keeps the precise model and its temporaries.
#pragma float_control(precise, off)

void GrantSessionLife(SessionSettingsPrefixView *settings);
void AddSessionLifeFragments(SessionSettingsPrefixView *settings, int amount);
void GrantSessionBomb(SessionSettingsPrefixView *settings);
void AddSessionBombFragments(SessionSettingsPrefixView *settings);

namespace
{
struct ItemStockView
{
    unsigned char unknown000[0x5c];
    int lifeFragments;
};

template<class View> __forceinline View &Settings()
{
    return reinterpret_cast<View &>(g_SessionSettings);
}

__forceinline SessionReferencesLifetimePrefixView *References()
{
    return reinterpret_cast<SessionReferencesLifetimePrefixView *>(g_SecondaryActorReferences);
}

__forceinline SecondaryEndingControllerView *Ending()
{
    return static_cast<SecondaryEndingControllerView *>(g_SessionOwner4534);
}

__forceinline bool HostValueAnimationsActive()
{
    return static_cast<SessionHostStorageView *>(g_SessionOwner43e4)->animations != 0;
}

__forceinline SceneAnimationFileView *ItemFile()
{
    return reinterpret_cast<SceneAnimationFileView *>(g_SecondaryActorFiles->file);
}

__forceinline float &HomingSpeed(SecondaryItemView &item)
{
    return reinterpret_cast<float &>(item.unknown9bc);
}

__forceinline float ReferenceSpeed(const SessionReferencesLifetimePrefixView *reference)
{
    return static_cast<const SessionReferenceConfigurationValues *>(reference->data)->value08;
}

__forceinline AnimationEventVmView *EventVm(SecondaryItemView &item)
{
    return reinterpret_cast<AnimationEventVmView *>(&item.primaryVm);
}

// Every moving state shares one three-component step whose temporaries survive in
// native code. The planar velocity and its z component are adjacent.
#pragma float_control(precise, on, push)
struct ItemVector3
{
    float x, y, z;
    __forceinline ItemVector3 operator*(float scale) const { ItemVector3 r = {x * scale, y * scale, z * scale}; return r; }
    __forceinline ItemVector3 &operator+=(const ItemVector3 &o) { x = x + o.x; y = o.y + y; z = o.z + z; return *this; }
};

__forceinline void Move(SecondaryItemView &item)
{
    reinterpret_cast<ItemVector3 &>(item.position) +=
        reinterpret_cast<const ItemVector3 &>(item.velocity) * g_AnimationTimeScale;
}
#pragma float_control(pop)

__forceinline float SquaredDistance(const CameraVector &a, const CameraVector &b)
{
    double y = static_cast<double>(a.y) - b.y;
    double x = static_cast<double>(a.x) - b.x;
    return static_cast<float>(x * x + y * y);
}

__forceinline void ChangeAdjustment(int amount)
{
    int &adjustment = Settings<SecondaryItemPowerSettingsView>().adjustment;
    int value = adjustment + amount;
    adjustment = value;
    if (value > 1024) adjustment = 1024;
    else if (value < -1024) adjustment = -1024;
}

__forceinline void ReleaseItemEffect(SecondaryItemView &item)
{
    ReleaseSecondaryAnimation(reinterpret_cast<const AnimationVmId &>(item.animationId));
    item.animationId = 0;
}

__forceinline void ReleaseRejectedItemEffect(SecondaryItemView &item)
{
    ReleaseSecondaryAnimation(reinterpret_cast<const AnimationVmId &>(item.animationId));
    // Rejection clears the slot even if the release callback repopulates it.
    static_cast<volatile unsigned int &>(item.animationId) = 0;
}

__forceinline void StartItemEffect(SecondaryItemView &item, short event)
{
    if (!item.animationId)
    {
        AnimationVmId id = ItemFile()->CreateVmId(211, 0, 23, 0);
        item.animationId = id.value;
        SignalSecondaryAnimationEvent(id, event);
    }
}

__forceinline int RoundedScore()
{
    return GetRoundedSessionGrazeValue(&Settings<SecondaryGrazeSettingsView>());
}
}

int __stdcall UpdateSecondaryItemPool(SecondaryItemPoolView *pool)
{
    SecondaryItemView *item = pool->records;
    pool->ringIssues = 0;
    pool->unknown666fd4 = 0;
    for (int index = 0; index < 2664; ++index, ++item)
    {
        int state = item->state;
        if (!state) continue;
        if (state == 5)
        {
            if (--item->variant < 0)
            {
                int script = item->type + 165;
                item->state = 2;
                SceneAnimationFileView *file = ItemFile();
                item->primaryVm.Reset();
                item->primaryVm.unknown498[4] = item->primaryVm.unknown498[5] = 0x10;
                file->BindScript(&item->primaryVm, script);
            }
            continue;
        }

        if (state == 1)
        {
            if (Ending()->unknown02c && TrySecondaryItemEndingTransition(item)) goto endingHoming;
            const SessionReferencesLifetimePrefixView *reference = References();
            if ((reference->state != 2 && reference->state != 4 &&
                 (item->firstTime.current >= 40 || reference->position.y < 128.0f) &&
                 reference->position.y < 128.0f) || HostValueAnimationsActive())
            {
                HomingSpeed(*item) = static_cast<const SessionReferenceConfigurationValues *>(reference->data)->value08;
                item->state = 3;
                goto referenceHoming;
            }
            Move(*item);
            item->velocity.y = static_cast<float>(item->velocity.y + g_AnimationTimeScale * static_cast<double>(0.03f));
            if (item->velocity.y >= 0.0f) item->velocity.x = 0.0f;
            if (item->velocity.y > 2.0f) item->velocity.y = 2.0f;
            if (item->position.y > 472.0)
            {
                item->state = 0;
                continue;
            }
        }
        else if (state == 2)
        {
            Move(*item);
            item->velocity.y = static_cast<float>(item->velocity.y + g_AnimationTimeScale * static_cast<double>(0.03f));
            if (item->velocity.y >= 0.0f)
            {
                item->state = 3;
                HomingSpeed(*item) = static_cast<const SessionReferenceConfigurationValues *>(References()->data)->value08;
                goto referenceHoming;
            }
            if (item->position.y > 472.0)
            {
                item->state = 0;
                ChangeAdjustment(-4);
                continue;
            }
        }
        else if (state == 3)
        {
referenceHoming:
            if (Ending()->unknown02c && TrySecondaryItemEndingTransition(item)) goto endingHoming;
            CameraVector &position = item->position;
            item->velocity.Set(SecondaryActorReferenceAngle(&position), HomingSpeed(*item));
            Move(*item);
            if (HomingSpeed(*item) < 12.0f)
                HomingSpeed(*item) = static_cast<float>(HomingSpeed(*item) + static_cast<double>(0.2f));
            if (References()->state == 4) goto cancelHoming;
        }
        else if (state == 4)
        {
            if (Ending()->unknown02c && TrySecondaryItemEndingTransition(item)) goto endingHoming;
            CameraVector &position = item->position;
            item->velocity.Set(SecondaryActorReferenceAngle(&position), HomingSpeed(*item));
            Move(*item);
            if (HomingSpeed(*item) < 12.0f)
                HomingSpeed(*item) = static_cast<float>(HomingSpeed(*item) + static_cast<double>(0.2f));
            if (References()->state == 4) goto cancelHoming;
        }
        else if (state == 8)
        {
            item->velocity.Set(SecondaryActorReferenceAngle(&item->position), item->unknown984);
            Move(*item);
            if (item->firstTime.current >= 60 && item->unknown984 < 12.0f)
                item->unknown984 = static_cast<float>(item->unknown984 + static_cast<double>(0.2f));
            if (References()->state == 4) goto cancelHoming;
        }
        else if (state == 6)
        {
            if (Ending()->unknown02c && TrySecondaryItemEndingTransition(item)) goto endingHoming;
            if (HostValueAnimationsActive()) SetStageTimer(&item->firstTime, 10000);
            if (item->type == 13 || item->type == 14 || item->type == 15)
            {
                if (SquaredDistance(item->position, References()->position) <= 3600.0)
                {
                    AddStageTimerOffset(&item->secondTime, -1.0f);
                    AddStageTimerOffset(&item->firstTime, -1.0f);
                    if (item->secondTime.current == 90) AddStageTimerOffset(&item->secondTime, -1.0f);
                    if (!item->unknown9c4)
                    {
                        NotifyAnimationVmOffsetEvent(EventVm(*item), 0);
                        item->unknown9c4 = 1;
                    }
                }
                else if (item->unknown9c4)
                {
                    if (item->secondTime.current >= 90) NotifyAnimationVmEvent2(EventVm(*item));
                    else NotifyAnimationVmEvent3(EventVm(*item));
                    item->unknown9c4 = 0;
                }
                if (item->secondTime.current == 90) NotifyAnimationVmEvent2(EventVm(*item));
                else if (item->secondTime.current >= 150)
                {
                    SetStageTimer(&item->secondTime, 0);
                    item->type = (item->type - 12) % 3 + 13;
                    BindSecondaryItemVm(&item->primaryVm, ItemFile(), item->type + 165);
                    QueuePositionedSound(53, item->position.x);
                    ReleaseItemEffect(*item);
                }
                AdvanceStageTimer(&item->secondTime);
            }
            Move(*item);
            if (item->firstTime.current < 1200)
            {
                if ((item->position.x <= -176.0f && item->velocity.x < 0.0f) ||
                    (item->position.x >= 176.0f && item->velocity.x > 0.0f))
                    item->velocity.x = static_cast<float>(item->velocity.x * -1.0);
                if ((item->position.y <= 160.0f && item->velocity.y < 0.0f) ||
                    (item->position.y >= 370.0f && item->velocity.y > 0.0f))
                    item->velocity.y = static_cast<float>(item->velocity.y * -1.0);
            }
            else if (item->position.x <= -208.0 || item->position.x >= 208.0 ||
                     item->position.y <= -16.0f || item->position.y >= 464.0)
            {
                item->state = 0;
                ChangeAdjustment(-4);
                ReleaseItemEffect(*item);
                continue;
            }
            {
                SessionValueQueueView &queue = *reinterpret_cast<SessionValueQueueView *>(
                    reinterpret_cast<unsigned char *>(&g_SessionSettings) + 0xc);
                if (queue.count >= 3) ReleaseItemEffect(*item);
                else
                {
                    switch (item->type)
                    {
                    case 10: case 13:
                    {
                        const int first = queue.values[0];
                        if (first == 1 && queue.values[1] == first) StartItemEffect(*item, 7);
                        else if ((first == 2 && queue.values[1] == 3) ||
                                 (first == 3 && queue.values[1] == 2)) StartItemEffect(*item, 10);
                        else ReleaseRejectedItemEffect(*item);
                        break;
                    }
                    case 11: case 14:
                    {
                        const int first = queue.values[0];
                        if (first == 2 && queue.values[1] == first) StartItemEffect(*item, 8);
                        else if ((first == 1 && queue.values[1] == 3) ||
                                 (first == 3 && queue.values[1] == 1)) StartItemEffect(*item, 10);
                        else ReleaseRejectedItemEffect(*item);
                        break;
                    }
                    case 12: case 15:
                    {
                        const int first = queue.values[0];
                        if (first == 3 && queue.values[1] == first) StartItemEffect(*item, 9);
                        else if ((first == 1 && queue.values[1] == 2) ||
                                 (first == 2 && queue.values[1] == 1)) StartItemEffect(*item, 10);
                        else ReleaseRejectedItemEffect(*item);
                        break;
                    }
                    }
                }
            }
        }
        else if (state == 7)
        {
endingHoming:
            const SecondaryEndingControllerView *controller = Ending();
            if (!controller->unknown02c) goto cancelHoming;
            CameraVector &position = item->position;
            item->velocity.Set(SecondaryEndingItemAngle(&position), HomingSpeed(*item));
            Move(*item);
            if (HomingSpeed(*item) < 6.0f)
            {
                HomingSpeed(*item) = static_cast<float>(Ending()->time.current / 600.0 *
                    static_cast<double>(0.05f) + static_cast<double>(0.02f) + HomingSpeed(*item));
            }
            // The range test samples the live ending controller separately from acceleration.
            const SecondaryEndingControllerView *targetController = static_cast<SecondaryEndingControllerView *>(
                static_cast<void *volatile &>(g_SessionOwner4534));
            if (SquaredDistance(targetController->actor->state.world.position, position) < 324.0f)
            {
                item->state = 0;
                QueuePositionedSound(38, position.x);
                CollectSecondaryEndingItem(item->type);
                continue;
            }
        }
        goto collectOrTick;
cancelHoming:
        item->velocity.x = 0.0f;
        item->velocity.y = 0.0f;
        item->state = 1;
collectOrTick:
        const SessionReferencesLifetimePrefixView *reference = References();
        if (reference->state != 2)
        {
            const SessionReferencesInitializationFields &bounds =
                reinterpret_cast<const SessionReferencesInitializationFields &>(*reference);
            CameraVector lower, upper;
            lower.x = static_cast<float>(item->position.x - 0.0);
            lower.y = static_cast<float>(item->position.y - 0.0);
            upper.x = static_cast<float>(item->position.x + 0.0);
            upper.y = static_cast<float>(item->position.y + 0.0);
            if (upper.x < bounds.lower1.x || upper.y < bounds.lower1.y ||
                lower.x > bounds.upper1.x || lower.y > bounds.upper1.y)
            {
                if (item->state != 4 && item->state != 3 && item->state != 6 &&
                    item->state != 7 && item->state != 8)
                {
                    const int focused = reinterpret_cast<ReplayInputRepeatView &>(g_InputState).current & 8;
                    if ((focused && !(upper.x < bounds.lower2.x || upper.y < bounds.lower2.y ||
                                      lower.x > bounds.upper2.x || lower.y > bounds.upper2.y)) ||
                        (!focused && !(upper.x < bounds.retainedLower2.x || upper.y < bounds.retainedLower2.y ||
                                       lower.x > bounds.retainedUpper2.x || lower.y > bounds.retainedUpper2.y)))
                    {
                        item->state = 4;
                        HomingSpeed(*item) = static_cast<float>(ReferenceSpeed(reference) / 3.0);
                    }
                }
            }
            else
            {
                int score;
                switch (item->type)
                {
                case 8:
                    if (Settings<SecondaryItemPowerSettingsView>().power >= Settings<SecondaryItemPowerSettingsView>().powerLimit)
                    {
                        AddSecondaryGrazeValue(&Settings<SecondaryGrazeSettingsView>(), 100.0f);
                        PublishActorInstructionPopup(100, &item->position, 0xff40ff40u);
                        QueuePositionedSound(13, item->position.x);
                    }
                    if (AdjustSessionSettingValue(&g_SessionSettings, Settings<SecondaryItemPowerSettingsView>().powerLimit))
                    {
                        RefreshSecondaryReferenceEmitters(g_SecondaryActorReferences);
                        PublishActorInstructionPopup(-1, &item->position, 0xffffff40u);
                        QueuePositionedSound(13, item->position.x);
                        ChangeAdjustment(12);
                    }
                    break;
                case 1:
                    item->ApplyPowerPickup();
                    break;
                case 3:
                    if (Settings<SecondaryItemPowerSettingsView>().power >= Settings<SecondaryItemPowerSettingsView>().powerLimit)
                    {
                        AddSecondaryGrazeValue(&Settings<SecondaryGrazeSettingsView>(), 200.0f);
                        PublishActorInstructionPopup(200, &item->position, 0xff40ff40u);
                        QueuePositionedSound(13, item->position.x);
                    }
                    if (AdjustSessionSettingValue(&g_SessionSettings, Settings<SecondaryItemPowerSettingsView>().step))
                    {
                        RefreshSecondaryReferenceEmitters(g_SecondaryActorReferences);
                        QueuePositionedSound(13, item->position.x);
                        PublishActorInstructionPopup(-1, &item->position, 0xffffff40u);
                        ChangeAdjustment(24);
                    }
                    break;
                case 2:
                {
                    float y = reference->position.y;
                    if (!(y <= 128.0f) && item->state != 3)
                    {
                        score = RoundedScore() * 3 / 4;
                        score -= ((static_cast<int>(y) - 128) * score) / 450;
                        score = score / 10 * 10;
                        if (score <= 0) score = 10;
                        PublishActorInstructionPopup(score, &item->position, 0xffffffffu);
                        goto addScore;
                    }
                    score = RoundedScore();
                    goto roundScore;
                }
                case 4:
                {
                    int amount = 2;
                    if (Settings<ItemStockView>().lifeFragments) amount = 1;
                    AddSessionLifeFragments(&g_SessionSettings, amount);
                }
                    ChangeAdjustment(256);
                    break;
                case 6:
                    GrantSessionLife(&g_SessionSettings);
                    ChangeAdjustment(256);
                    break;
                case 5:
                    AddSessionBombFragments(&g_SessionSettings);
                    ChangeAdjustment(256);
                    break;
                case 7:
                    GrantSessionBomb(&g_SessionSettings);
                    ChangeAdjustment(256);
                    break;
                case 9:
                    AddSecondaryGrazeValue(&Settings<SecondaryGrazeSettingsView>(), 0.1f);
                    Settings<SessionScoreView>().AddRawScore(10);
                    break;
                case 10: case 13:
                    ApplySecondaryItemValuePickup(item, 0);
                    break;
                case 11: case 14:
                    ApplySecondaryItemValuePickup(item, 1);
                    break;
                case 12: case 15:
                    ApplySecondaryItemValuePickup(item, 2);
                    break;
                case 16: case 17: case 18:
                {
                    QueuePositionedSound(39, item->position.x);
                    const SecondaryEndingItemFields &bonus = reinterpret_cast<const SecondaryEndingItemFields &>(item->unknown9c8);
                    switch (bonus.mode)
                    {
                    case -1:
                        for (int i = 0; i < bonus.firstCount; ++i) item->ApplyPowerPickup();
                        score = static_cast<int>(static_cast<double>(RoundedScore() * bonus.secondCount) * bonus.factor);
                        goto roundScore;
                    case 1:
                    {
                        for (int i = 0; i < bonus.firstCount; ++i) item->ApplyPowerPickup();
                        const int base = RoundedScore();
                        const int scaled = static_cast<int>(static_cast<double>(base * bonus.firstCount) * bonus.factor);
                        score = scaled + base * bonus.secondCount;
                        goto minimumScore;
                    }
                    case 2: case 3:
                        for (int i = 0; i < bonus.firstCount; ++i) item->ApplyPowerPickup();
                        score = static_cast<int>(static_cast<double>(RoundedScore() * bonus.secondCount) * bonus.factor);
                        goto roundScore;
                    }
                    break;
                }
roundScore:
                    score = score / 10 * 10;
minimumScore:
                    if (score <= 0) score = 10;
                    PublishActorInstructionPopup(score, &item->position, 0xffffff00u);
addScore:
                    Settings<SessionScoreView>().AddRawScore(score);
                }
                item->state = 0;
                QueuePositionedSound(38, item->position.x);
                SignalSecondaryAnimationEvent(item->animationId, 1);
                continue;
            }
        }

        if (item->primaryVm.flags.value & 1)
            ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&item->primaryVm));
        if (item->secondaryVm.flags.value & 1)
            ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&item->secondaryVm));
        const AnimationVmId id(item->animationId);
        if (id.value)
        {
            RenderBatchView *renderer = g_RenderBatch;
            SceneAnimationVmView *effect = reinterpret_cast<SceneAnimationVmView *>(
                FindAnimationVmById(renderer, id));
            if (effect)
            {
                effect->offset.x = static_cast<float>(item->position.x + 32.0 + 192.0);
                effect->offset.y = static_cast<float>(item->position.y + 16.0);
                effect->offset.z = item->position.z;
            }
        }
        AdvanceStageTimer(&item->firstTime);
        ++pool->unknown666fd4;
    }
    return 1;
}
