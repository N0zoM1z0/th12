#include "SessionReferencesDrawing.hpp"
#include "SessionReferenceShotSchedule.hpp"
#include "SecondaryShotUpdate.hpp"
#include "SecondaryReferenceState.hpp"
#include "SessionReferencesInitialization.hpp"
#include "SecondaryItemPowerPickup.hpp"
#include "SecondaryItemFactory.hpp"
#include "SessionActorRecordArea.hpp"
#include "SessionObjectListServices.hpp"
#include "SessionLowerCleanup.hpp"
#include "SessionHostLifetime.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "RuntimeSessionStart.hpp"
#include "ReplayResultMenu.hpp"
#include "ReplayEndMenu.hpp"
#include "StageTween.hpp"
#include "InputBackend.hpp"
#include "ReplayInputRepeat.hpp"
#include "AngleMath.hpp"
#include "AnimationVmEvents.hpp"

// Independently reviewed native dependency boundaries. Their actual bodies
// are not yet reconstructed; do not replace them with executable stubs.
void __cdecl BeginSessionBombAction(); // 406BF0
void __stdcall UpdateReferenceActiveState(SessionReferencesLifetimePrefixView *); // 4364F0
void __stdcall BeginReferenceDefeatState(SessionReferencesLifetimePrefixView *); // 4381E0
void __cdecl SpendSessionBomb();
void ResetSessionBombStock(SessionSettingsPrefixView *);
int __stdcall ReduceSessionSettingValue(int);

namespace
{
struct ReferenceTransitionFields
{
    unsigned char unknown000[0xa08];
    CameraVector savedPosition;
    unsigned char unknowna14[0xc];
    int actionDelay, actionValue;
};
typedef char ReferenceTransitionLayout[(offsetof(ReferenceTransitionFields, savedPosition) == 0xa08 &&
    offsetof(ReferenceTransitionFields, actionDelay) == 0xa20 &&
    offsetof(RuntimeSessionStartSettingsView, lives) == 0x58 &&
    offsetof(RuntimeSessionStartSettingsView, bombs) == 0x60 &&
    offsetof(RuntimeSessionStartSettingsView, adjustment) == 0x8c &&
    offsetof(RuntimeSessionStartSettingsView, step) == 0x94) ? 1 : -1];

__forceinline RuntimeSessionStartSettingsView &Settings()
{
    return *reinterpret_cast<RuntimeSessionStartSettingsView *>(&g_SessionSettings);
}
__forceinline SessionHostStorageView *Host()
{
    return static_cast<SessionHostStorageView *>(g_SessionOwner43e4);
}
__forceinline bool CanSpendBomb()
{
    SessionVmOwner43c4View *owner = static_cast<SessionVmOwner43c4View *>(g_SessionOwner43c4);
    return owner && !owner->selectionGate && Settings().bombs && (reinterpret_cast<ReplayInputRepeatView *>(&g_InputState)->current & 2);
}
__forceinline void SpendBomb(SessionReferencesLifetimePrefixView *self)
{
    BeginSessionBombAction();
    SpendSessionBomb();
    RefreshSecondaryReferenceEmitters(reinterpret_cast<SecondaryActorReferencesView *>(self));
}
__forceinline void DecreaseTime(StageTimerView &time)
{
    time.previous = time.current;
    if (*time.scale > static_cast<double>(0.99f) && *time.scale < 1.01f)
        time.fraction -= 1.0f;
    else
        time.fraction -= *time.scale;
    time.current = static_cast<int>(time.fraction);
}
__forceinline void IncreaseTime(StageTimerView &time)
{
    time.previous = time.current;
    if (*time.scale > static_cast<double>(0.99f) && *time.scale < 1.01f)
    {
        ++time.current;
        time.fraction = static_cast<float>(time.fraction + 1.0);
    }
    else
    {
        time.fraction = *time.scale + time.fraction;
        time.current = static_cast<int>(time.fraction);
    }
}
__forceinline CameraVector Add(const CameraVector &left, const CameraVector &right)
{
    CameraVector result = {left.x + right.x, left.y + right.y, left.z + right.z};
    return result;
}
__forceinline CameraVector Subtract(const CameraVector &left, const CameraVector &right)
{
    CameraVector result = {left.x - right.x, left.y - right.y, left.z - right.z};
    return result;
}
__forceinline void UpdateBounds(SessionReferencesLifetimePrefixView *self)
{
    SessionReferencesInitializationFields &fields =
        *reinterpret_cast<SessionReferencesInitializationFields *>(self);
    fields.lower = Subtract(self->position, fields.halfExtent0);
    fields.upper = Add(self->position, fields.halfExtent0);
    CameraVector half = {static_cast<float>(fields.halfExtent1.x * 0.5),
        static_cast<float>(fields.halfExtent1.y * 0.5),
        static_cast<float>(fields.halfExtent1.z * 0.5)};
    fields.lower1 = Subtract(self->position, half);
    fields.upper1 = Add(self->position, half);
    fields.lower2 = Subtract(self->position, fields.halfExtent2);
    fields.upper2 = Add(self->position, fields.halfExtent2);
    fields.retainedLower2 = Subtract(self->position, fields.halfExtent1);
    fields.retainedUpper2 = Add(self->position, fields.halfExtent1);
}
}

int __stdcall UpdateSessionReferences(SessionReferencesLifetimePrefixView *self)
{
    ReferenceTransitionFields &fields = *reinterpret_cast<ReferenceTransitionFields *>(self);
    SecondaryActorReferencesView *owner = reinterpret_cast<SecondaryActorReferencesView *>(self);
    switch (self->state)
    {
    case 0:
        self->quantizedY = 0xf000 - (self->contactTime.current * 0x2800) / 60;
        self->position.y = static_cast<float>(self->quantizedY * (1.0 / 128.0));
        SetSecondaryReferenceRefreshFlags(reinterpret_cast<SecondaryReferenceStateView *>(self));
        fields.actionDelay = 0;
        fields.actionValue = 0;
        if (self->contactTime.current < 30)
        {
            float radius = static_cast<float>(self->contactTime.current * 512.0 / 30.0 + 64.0);
            CleanupSessionActorRecordsInCircle(&fields.savedPosition, radius, 0, 1);
            float innerRadius = static_cast<float>(radius * 0.25);
            CleanupSessionActorRecordsInCircle(&fields.savedPosition, innerRadius, 0, 0);
            ApplyAreaToSessionObjects(&fields.savedPosition, radius, 0, 1);
            ApplyAreaToSessionObjects(&fields.savedPosition, innerRadius, 0, 0);
        }
        else
        {
            SweepSessionActorRecords(1);
            TransitionSessionObjects(0, 1);
        }
        if (self->contactTime.current < 60) break;
        self->state = 1;
        SetStageTimer(&self->contactTime, 0);
        // Native opening-to-active transition updates the active state immediately.
    case 1:
        if (Host() && !Host()->animations && g_SecondaryMaster &&
            g_SecondaryMaster->count && CanSpendBomb())
            SpendBomb(self);
        if (self->contactTime.current < 30)
        {
            SweepSessionActorRecords(1);
            TransitionSessionObjects(0, 1);
        }
        UpdateReferenceActiveState(self);
        break;
    case 4:
        if (self->contactTime.current >= 8)
        {
            BeginReferenceDefeatState(self);
            ++*reinterpret_cast<unsigned int *>(reinterpret_cast<unsigned char *>(g_SecondaryMaster) + 0x10);
            g_SecondaryMaster->value018 = 0;
        }
        else
        {
            if (CanSpendBomb())
            {
                SetStageTimer(&self->contactTime, 60);
                SpendBomb(self);
                self->state = 1;
            }
            break;
        }
        // The native delayed defeat branch enters the same state-2 work.
    case 2:
        if (self->contactTime.current == 3)
        {
            ReduceSessionSettingValue(Settings().step);
            CameraVector target = {0.0f, static_cast<float>(self->position.y - 224.0), 0.0f};
            float angle = SessionReferenceAngleTo(self, &target);
            int types[7] = {1, 1, 1, 1, 1, 1, 1};
            for (int item = 0; item < 7; ++item)
                CreateSecondaryItem(types[item], &self->position,
                    static_cast<float>(item * static_cast<double>(3.14159265358979323846f) /
                        28.0 + angle - static_cast<double>(0.39269908169872415481f)), 3.0f);
            RefreshSecondaryReferenceEmitters(owner);
        }
        if (self->contactTime.current >= 30)
        {
            if (Settings().lives < 0)
            {
                if (*reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(g_ReplaySession) + 0x10) == 1)
                    ShowReplayEndMenu();
                else
                    OpenReplayResultMenu();
            }
            else
            {
                self->state = 0;
                g_AnimationTimeScale = 1.0f;
                CreateSecondaryCircularDamage(owner, &self->position, 32.0f, 16.0f, 30, 150);
                if (Settings().bombs < 2)
                    ResetSessionBombStock(&g_SessionSettings);
                fields.savedPosition = self->position;
                self->position.x = 0.0f;
                self->position.y = 480.0f;
                self->quantizedX = 0;
                self->quantizedY = 0xf000;
                SetStageTimer(&self->graceTime, 280);
                SetStageTimer(&self->contactTime, 0);
            }
        }
        break;
    case 3:
        if (self->contactTime.current == 15)
        {
            SweepSessionActorRecords(0);
            TransitionSessionObjects(1, 0);
        }
        break;
    }

    *reinterpret_cast<float *>(self->emitters[0].unknown000 + 4) = 1.0f;
    SecondaryDamageAreaView *area = reinterpret_cast<SecondaryDamageAreaView *>(self->areas);
    for (int remaining = 128; remaining > 0; --remaining, ++area)
    {
        if (!(area->flags & 1)) continue;
        SecondaryMotionView &motion = area->motion;
        if (!(motion.flags & 1))
        {
            reinterpret_cast<SecondaryMotionPair *>(&motion.velocity)->SetPolar(motion.angle, motion.speed);
            motion.velocity.z = 0.0f;
        }
        else
        {
            motion.radius = motion.radialVelocity + motion.radius;
            motion.angle = NormalizeAngle(NormalizeAngle(motion.speed + motion.angle));
        }
        ComposeSecondaryMotion(&motion);
        area->radius = area->scalar + area->radius;
        area->scalar = area->angle + area->scalar;
        DecreaseTime(area->time);
        if (area->time.current < 1)
            area->flags &= ~1u;
    }
    if (self->graceTime.current > 0)
    {
        DecreaseTime(self->graceTime);
        if (self->contactTime.current != self->contactTime.previous &&
            self->contactTime.current % 3 == 0)
        {
            self->primaryVm.flags.value |= 0x10000u;
            self->primaryVm.alternateColor = 0xff0000ff;
        }
        else
            self->primaryVm.flags.value &= ~0x10000u;
    }
    else
        self->primaryVm.flags.value &= ~0x10000u;
    ExecuteAnimationVm(reinterpret_cast<AnimationVmView *>(&self->primaryVm));
    UpdateBounds(self);
    IncreaseTime(self->contactTime);
    IncreaseTime(self->secondaryTime);
    SessionHostStorageView *host = Host();
    SecondaryMasterView *master = g_SecondaryMaster;
    if (!host->animations && master && master->count && self->contactTime.current % 60 == 0)
    {
        ++Settings().adjustment;
        if (Settings().adjustment > 1024) Settings().adjustment = 1024;
        else if (Settings().adjustment < -1024) Settings().adjustment = -1024;
    }
    if (!host->animations && master && master->count && !(host->flags & 0x10u))
    {
        UpdateSecondaryShotSchedule(self);
        UpdateSecondaryShots(owner);
        return 1;
    }

    if (!(self->timeC420.flags & 1))
    {
        self->timeC420.fraction = 0;
        self->timeC420.current = 0;
        self->timeC420.previous = -999999;
        self->timeC420.scale = &g_AnimationTimeScale;
        self->timeC420.flags |= 1;
    }
    self->timeC420.current = -1;
    self->timeC420.fraction = -1.0f;
    self->timeC420.previous = -2;
    self->tracked = 0;
    self->trackingLocked = 0;
    UpdateSecondaryShots(owner);
    return 1;
}
