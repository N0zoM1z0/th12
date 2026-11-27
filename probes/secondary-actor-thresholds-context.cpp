#include "SecondaryActorThresholds.hpp"

// Actual independent actor input; this address-anchor image is never executed.
extern "C" const char *__stdcall SecondaryActorThresholdsProbe(SecondaryActorConstructionView *self)
{
    return SelectSecondaryActorThresholdScript(self);
}
