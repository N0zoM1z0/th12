#include "SecondaryMotionControls.hpp"

extern "C" void __stdcall SecondaryMotionControlsProbe(int operation, SecondaryMotionView *self, float value)
{
    switch (operation)
    {
    case 0: SetSecondaryMotionRadialVelocity(self, value); break;
    case 1: SetSecondaryMotionRadius(self, value); break;
    case 2: EnableSecondaryMotionRadialMode(self); break;
    case 3: SetSecondaryMotionSpeed(self, value); break;
    default: AddSecondaryMotionRadius(self, value); break;
    }
}
