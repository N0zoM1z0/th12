#include "SecondaryMotionControls.hpp"

extern "C" void __stdcall SecondaryMotionControlsProbe(int operation, SecondaryMotionView *self, float value, const CameraVector *vector)
{
    switch (operation)
    {
    case 0: SetSecondaryMotionRadialVelocity(self, value); break;
    case 1: SetSecondaryMotionRadius(self, value); break;
    case 2: EnableSecondaryMotionRadialMode(self); break;
    case 3: SetSecondaryMotionSpeed(self, value); break;
    case 4: AddSecondaryMotionRadius(self, value); break;
    case 5: SetSecondaryMotionVelocityVector(self, vector); break;
    default: ClearSecondaryMotionPolarFlags(self); break;
    }
}
