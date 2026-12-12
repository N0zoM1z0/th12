#pragma once
#include "SessionReferencesLifetime.hpp"

float __stdcall SessionReferenceAngleTo(SessionReferencesLifetimePrefixView *self,
    const CameraVector *target);
int __stdcall EmitScheduledSecondaryShots(SessionReferencesLifetimePrefixView *self, int frame);
int __stdcall UpdateSecondaryShotSchedule(SessionReferencesLifetimePrefixView *self);
