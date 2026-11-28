#include "SecondaryActorInstructionSetup.hpp"

// Independent logical inputs preserve the six complete owners. This linked
// address-anchor diagnostic is never executed.
extern "C" void __stdcall SecondaryActorSetupProbe(int operation,
    SecondaryConstructionPairTween *tween, ActorInstructionSettingsView *settings,
    ActorInstructionPair *pair, SecondaryMotionView *motion, int value,
    float angle, float radius)
{
    switch (operation)
    {
    case 0: ResetActorPairControl1(tween); break;
    case 1: ResetActorPairControl2(tween); break;
    case 2: ResetActorPairTweenTime(tween); break;
    case 3: SetActorInstructionSetting(settings, value); break;
    case 4: pair->SetPolar(angle, radius); break;
    case 5: SetSecondaryMotionTilt(motion, angle); break;
    }
}
