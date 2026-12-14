#include "SessionSettingsControls.hpp"

extern "C" void __stdcall SessionSettingsControlsProbe(
    int operation, int value, RuntimeSessionStartSettingsView *settings, float scaled)
{
    switch (operation)
    {
    case 0: SetSessionSettingsAdjustment(settings, value); break;
    case 1: ClampSessionSettingsPowerMinimum(settings); break;
    case 2: SetSessionSettingsLives(settings, value); break;
    case 3: SetSessionSettingsLifeFragments(settings, value); break;
    case 4: SetSessionSettingsScaledValue38(settings, scaled); break;
    case 5: SetSessionSettingsBombFragments(settings, value); break;
    case 6: SetSessionSettingsScore(settings, value); break;
    case 7: SetSessionSettingsValue9c(settings, value); break;
    case 8: SetSessionSettingsContinueCount(settings, value); break;
    default: ClearSessionSettingsTransition(settings); break;
    }
}
