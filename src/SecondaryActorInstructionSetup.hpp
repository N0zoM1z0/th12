#pragma once
#include "SecondaryActorConstruction.hpp"
#include "SecondaryMotion.hpp"

void __stdcall ResetActorPairControl1(SecondaryConstructionPairTween *self);
void __stdcall ResetActorPairControl2(SecondaryConstructionPairTween *self);
void __stdcall ResetActorPairTweenTime(SecondaryConstructionPairTween *self);

// A projection of the existing session settings. The two roles have not been
// identified beyond their observed assignment/reset relationship.
struct ActorInstructionSettingsView
{
    unsigned char unknown000[0x78];
    int value;
    unsigned int unknown07c, progress;
};
void __stdcall SetActorInstructionSetting(ActorInstructionSettingsView *self, int value);

// Separate physical pair owner used by the actor instruction dispatcher.
struct ActorInstructionPair
{
    float x, y;
    void SetPolar(float angle, float radius);
};
extern ActorInstructionPair g_ActorInstructionExternalPair;
void __stdcall SetSecondaryMotionTilt(SecondaryMotionView *self, float angle);

typedef char ActorInstructionSetupLayout[
    (offsetof(SecondaryConstructionPairTween, control1) == 0x10 &&
     offsetof(SecondaryConstructionPairTween, control2) == 0x18 &&
     offsetof(SecondaryConstructionPairTween, time) == 0x20 &&
     offsetof(ActorInstructionSettingsView, progress) == 0x80 &&
     offsetof(SecondaryMotionView, tilt) == 0x28 &&
     sizeof(ActorInstructionPair) == 8) ? 1 : -1];
