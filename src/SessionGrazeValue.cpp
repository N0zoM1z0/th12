#include "SessionGrazeValue.hpp"
#include "SecondaryGraze.hpp"

namespace
{
inline int TruncateToMultiple(int value, int step)
{
    return value - value % step;
}
}

int __stdcall GetRoundedSessionGrazeValue(
    const SecondaryGrazeSettingsView *settings)
{
    return TruncateToMultiple(settings->value / 100, 10);
}
