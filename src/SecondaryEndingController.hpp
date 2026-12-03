#pragma once
#include "SecondaryActorConstruction.hpp"
#include "SecondaryItemFactory.hpp"
#include "RuntimeSessionLifetime.hpp"
#include "StageScript.hpp"

// Overlays the existing canonical session owner, without a new allocation.
struct SecondaryEndingControllerView
{
    unsigned char unknown000[0x10];
    StageTimerView time;
    ChainElement *auxiliaryChain;
    int countdownEndFrame, unknown02c;
    int mode;
    SecondaryActorConstructionView *actor;
    unsigned int secondaryActorId, animationId, unknown040, notificationVmId;
    int firstCount, secondCount;
    float factor;
    CameraVector notificationPosition;
    float notificationFactor;
    int notificationDuration, notificationAmount;
};
struct SecondaryEndingControllerSettings
{
    unsigned char unknown000[8];
    int current;
    unsigned char unknown00c[8];
    int selection;
    unsigned char unknown018[0x20];
    int score;
    unsigned char unknown03c[0x54];
    int limit;
};
struct SecondaryEndingItemFields
{
    int mode, firstCount, secondCount;
    float factor;
};
typedef char SecondaryEndingControllerLayout[(
    offsetof(SecondaryEndingControllerView, time) == 0x10 &&
    offsetof(SecondaryEndingControllerView, auxiliaryChain) == 0x24 &&
    offsetof(SecondaryEndingControllerView, countdownEndFrame) == 0x28 &&
    offsetof(SecondaryEndingControllerView, mode) == 0x30 &&
    offsetof(SecondaryEndingControllerView, actor) == 0x34 &&
    offsetof(SecondaryEndingControllerView, secondaryActorId) == 0x38 &&
    offsetof(SecondaryEndingControllerView, animationId) == 0x3c &&
    offsetof(SecondaryEndingControllerView, notificationVmId) == 0x44 &&
    offsetof(SecondaryEndingControllerView, firstCount) == 0x48 &&
    offsetof(SecondaryEndingControllerView, secondCount) == 0x4c &&
    offsetof(SecondaryEndingControllerView, factor) == 0x50 &&
    offsetof(SecondaryEndingControllerView, notificationPosition) == 0x54 &&
    offsetof(SecondaryEndingControllerView, notificationFactor) == 0x60 &&
    offsetof(SecondaryEndingControllerView, notificationDuration) == 0x64 &&
    offsetof(SecondaryEndingControllerView, notificationAmount) == 0x68 &&
    sizeof(SecondaryEndingControllerView) == 0x6c &&
    offsetof(SecondaryEndingControllerSettings, selection) == 0x14 &&
    offsetof(SecondaryEndingControllerSettings, score) == 0x38 &&
    offsetof(SecondaryEndingControllerSettings, limit) == 0x90 &&
    sizeof(SecondaryEndingItemFields) == sizeof(((SecondaryItemView *)0)->unknown9c8)) ? 1 : -1];

extern const char g_SecondaryEndingBreakScript[];
void __cdecl RunSecondaryEndingController();
int __fastcall SecondaryActorEndingCallback(SecondaryActorConstructionView *actor);
