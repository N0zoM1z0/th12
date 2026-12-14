#include "SessionSettingsControls.hpp"

void __stdcall SetSessionSettingsAdjustment(RuntimeSessionStartSettingsView *settings, int value)
{
    settings->adjustment = value;
}

void __stdcall ClampSessionSettingsPowerMinimum(RuntimeSessionStartSettingsView *settings)
{
    if (settings->power < settings->step)
        settings->power = settings->step;
}

void __stdcall SetSessionSettingsLives(RuntimeSessionStartSettingsView *settings, int value)
{
    settings->lives = value;
}

void __stdcall SetSessionSettingsLifeFragments(RuntimeSessionStartSettingsView *settings, int value)
{
    settings->lifeFragments = value;
}

void __stdcall SetSessionSettingsScaledValue38(RuntimeSessionStartSettingsView *settings, float value)
{
    settings->value38 = static_cast<int>(value * 100.0);
}

void __stdcall SetSessionSettingsBombFragments(RuntimeSessionStartSettingsView *settings, int value)
{
    settings->bombFragments = value;
}

void __stdcall SetSessionSettingsScore(RuntimeSessionStartSettingsView *settings, int value)
{
    settings->score = value;
}

void __stdcall SetSessionSettingsValue9c(RuntimeSessionStartSettingsView *settings, int value)
{
    settings->value9c = value;
}

void __stdcall SetSessionSettingsContinueCount(RuntimeSessionStartSettingsView *settings, int value)
{
    settings->continueCount = value;
}

void __stdcall ClearSessionSettingsTransition(RuntimeSessionStartSettingsView *settings)
{
    settings->transition7c = 0;
    settings->transition80 = 0;
}
