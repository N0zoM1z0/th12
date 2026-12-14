#include "SessionSettingsControls.hpp"

extern "C" void __stdcall SessionSettingsControlsProbe(
    int operation, int value, RuntimeSessionStartSettingsView *settings, float scaled)
{
    switch (operation)
    {
    case 0: settings->AdjustmentValue(value); break;
    case 1: ClampSessionSettingsPowerMinimum(settings); break;
    case 2: settings->LivesValue(value); break;
    case 3: settings->LifeFragmentsValue(value); break;
    case 4: SetSessionSettingsScaledValue38(settings, scaled); break;
    case 5: settings->BombFragmentsValue(value); break;
    case 6: settings->ScoreValue(value); break;
    case 7: settings->Value9cValue(value); break;
    case 8: settings->ContinueCountValue(value); break;
    default: ClearSessionSettingsTransition(settings); break;
    }
}
