#include "SessionReferenceShotSchedule.hpp"
#include "SecondaryShotConfiguration.hpp"
#include "SessionReferencesInitialization.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "InputBackend.hpp"
#include "ReplayInputRepeat.hpp"
#include "StageTween.hpp"
#include "StageSceneDrawing.hpp"
#include <math.h>

float __stdcall SessionReferenceAngleTo(SessionReferencesLifetimePrefixView *self,
    const CameraVector *target)
{
    float dx = target->x - self->position.x;
    float dy = target->y - self->position.y;
    if (dy == 0.0f && dx == 0.0f)
        return 1.57079632679489661923f;
    return static_cast<float>(atan2(static_cast<double>(dy), static_cast<double>(dx)));
}

int __stdcall EmitScheduledSecondaryShots(SessionReferencesLifetimePrefixView *self, int frame)
{
    SessionReferenceSettingsView &settings =
        *reinterpret_cast<SessionReferenceSettingsView *>(&g_SessionSettings);
    int group = settings.power / settings.step;
    SecondaryShotConfiguration *configuration = static_cast<SecondaryShotConfiguration *>(self->data);
    if (*reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(self) + 0xc598))
        group += reinterpret_cast<SessionReferenceConfigurationValues *>(configuration)->powerLevels + 1;
    SecondaryShotDescriptor *shot = configuration->groups[group].shots;
    for (; shot->interval >= 0; ++shot)
    {
        if (frame % shot->interval == static_cast<signed char>(shot->unknown001))
            CreateSecondaryShot(reinterpret_cast<SecondaryActorReferencesView *>(self),
                &self->position, shot, frame);
    }
    return 0;
}

int __stdcall UpdateSecondaryShotSchedule(SessionReferencesLifetimePrefixView *self)
{
    if (self->state == 1)
    {
        if (self->timeC420.current < 0)
        {
            if (*reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(self) + 0xa20) >= 99 ||
                !(reinterpret_cast<ReplayInputRepeatView *>(&g_InputState)->current & 1))
                return 0;
            SetStageTimer(&self->timeC420, 0);
        }
        if (self->timeC420.current != self->timeC420.previous)
            EmitScheduledSecondaryShots(self, self->timeC420.current);
        if (self->timeC420.current >= 14)
        {
            if (reinterpret_cast<ReplayInputRepeatView *>(&g_InputState)->current & 1)
                AddStageTimerOffset(&self->timeC420, -14.0f);
            else
                SetStageTimer(&self->timeC420, -1);
        }
        else
            AdvanceStageTimer(&self->timeC420);
    }
    else
    {
        self->tracked = 0;
        self->trackingLocked = 0;
    }
    return 0;
}
