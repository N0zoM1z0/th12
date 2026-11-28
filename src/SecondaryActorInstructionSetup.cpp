#include "SecondaryActorInstructionSetup.hpp"
#include "AnimationVmExecutionState.hpp"
#include "AngleMath.hpp"

void __stdcall ResetActorPairControl1(SecondaryConstructionPairTween *self)
{
    memcpy(self->control1, &g_ActorInstructionExternalPair, sizeof(self->control1));
}

void __stdcall ResetActorPairControl2(SecondaryConstructionPairTween *self)
{
    memcpy(self->control2, &g_ActorInstructionExternalPair, sizeof(self->control2));
}

void __stdcall ResetActorPairTweenTime(SecondaryConstructionPairTween *self)
{
    self->time.ResetFrame(-1);
}

void __stdcall SetActorInstructionSetting(ActorInstructionSettingsView *self, int value)
{
    int previous = self->value;
    self->value = value;
    if (previous != value) self->progress = 0;
}

void ActorInstructionPair::SetPolar(float angle, float radius)
{
    // The paired x87 primitive retains one shared argument reduction and the
    // native extended-precision products before their independent float stores.
    __asm
    {
        mov eax, this
        fld angle
        fsincos
        fmul radius
        fstp dword ptr [eax]
        fmul radius
        fstp dword ptr [eax + 4]
    }
}

void __stdcall SetSecondaryMotionTilt(SecondaryMotionView *self, float angle)
{
    self->tilt = NormalizeAngle(angle);
}
