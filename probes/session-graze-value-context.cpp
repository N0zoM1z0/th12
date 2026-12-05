#include "SessionGrazeValue.hpp"
#include "SecondaryGraze.hpp"

// Independent settings input avoids binding the owner to a single address.
extern "C" int __stdcall SessionGrazeValueProbe(
    const SecondaryGrazeSettingsView *settings)
{
    return GetRoundedSessionGrazeValue(settings);
}
