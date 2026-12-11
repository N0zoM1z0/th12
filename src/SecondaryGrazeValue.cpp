#include "SecondaryGrazeValue.hpp"

void __stdcall AddSecondaryGrazeValue(SecondaryGrazeSettingsView *settings, float amount)
{
    int increment = static_cast<int>(static_cast<double>(amount) * 100.0);
    settings->value = static_cast<int>(static_cast<unsigned int>(settings->value) + increment);
    if (settings->value > settings->limit)
        settings->value = settings->limit;
}
