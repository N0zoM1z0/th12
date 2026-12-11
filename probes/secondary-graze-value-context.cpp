#include "SecondaryGrazeValue.hpp"

// The native caller uses the session settings value and distinct float inputs.
// Keep the receiver and both values independently live.
extern "C" int __stdcall SecondaryGrazeValueProbe(SecondaryGrazeSettingsView *settings,
    float first, float second)
{
    AddSecondaryGrazeValue(settings, first);
    AddSecondaryGrazeValue(settings, second);
    return settings->value;
}
