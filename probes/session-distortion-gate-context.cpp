#include "SessionDistortionGateLifetime.hpp"

// Independent dynamic lifetime inputs. This anchor image is never executed.
extern "C" unsigned int __stdcall SessionDistortionGateProbe(int operation,
    StageDistortionGateView *self)
{
    if (operation==0) return reinterpret_cast<unsigned int>(CreateSessionDistortionGate());
    if (operation==1) return InitializeSessionDistortionGate(self);
    DestroySessionDistortionGate(self);
    return 0;
}
