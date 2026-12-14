#pragma once
#include "LaserFamilyInitialization.hpp"
#include "RuntimeSessionLifetime.hpp"

// Physical input and owner cursor projections. The original nominal input
// declaration and external callers have not been established.
struct SessionLaserSteeringInputView
{
    unsigned char unknown000[0x24c];
    float angleDelta;
};
struct SessionLaserSteeringListView
{
    unsigned char unknown000[0x18];
    LaserDataInf *first;
    unsigned char unknown01c[0x48c - 0x1c];
    LaserDataInf *cursor;
};
struct SessionLaserStartupView
{
    unsigned char unknown000[0x484];
    int startup;
};
typedef char SessionLaserSteeringLayout[(
    offsetof(SessionLaserSteeringInputView, angleDelta) == 0x24c &&
    offsetof(SessionLaserSteeringListView, first) == 0x18 &&
    offsetof(SessionLaserSteeringListView, cursor) == 0x48c &&
    offsetof(SessionLaserStartupView, startup) == 0x484 &&
    offsetof(LaserDataInf, unknown010) == 0x10 &&
    offsetof(LaserDataInf, firstTime) + offsetof(StageTimerView, current) == 0x18 &&
    offsetof(LaserInfiniteInf, extension) + offsetof(LaserInfiniteInitialDataView, angle) == 0x46c &&
    offsetof(LaserInfiniteInf, unknown65c) == 0x65c &&
    offsetof(LaserInfiniteInf, firstVm) + offsetof(SceneAnimationVmView, alternateColor) == 0xa20 &&
    offsetof(LaserInfiniteInf, firstVm) + offsetof(SceneAnimationVmView, flags) == 0xadc) ? 1 : -1];

int __stdcall SteerStartupInfiniteLasers(const SessionLaserSteeringInputView *input);
