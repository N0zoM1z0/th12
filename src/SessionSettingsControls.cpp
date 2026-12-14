#include "SessionSettingsControls.hpp"

void RuntimeSessionStartSettingsView::AdjustmentValue(int value)
{
    adjustment = value;
}

void __stdcall SetSessionSettingsAdjustment(RuntimeSessionStartSettingsView *settings, int value)
{
    settings->AdjustmentValue(value);
}

void __stdcall ClampSessionSettingsPowerMinimum(RuntimeSessionStartSettingsView *settings)
{
    if (settings->power < settings->step)
        settings->power = settings->step;
}

void RuntimeSessionStartSettingsView::LivesValue(int value)
{
    lives = value;
}

void __stdcall SetSessionSettingsLives(RuntimeSessionStartSettingsView *settings, int value)
{
    settings->LivesValue(value);
}

void RuntimeSessionStartSettingsView::LifeFragmentsValue(int value)
{
    lifeFragments = value;
}

void __stdcall SetSessionSettingsLifeFragments(RuntimeSessionStartSettingsView *settings, int value)
{
    settings->LifeFragmentsValue(value);
}

void __stdcall SetSessionSettingsScaledValue38(RuntimeSessionStartSettingsView *settings, float value)
{
    settings->value38 = static_cast<int>(value * 100.0);
}

void RuntimeSessionStartSettingsView::BombFragmentsValue(int value)
{
    bombFragments = value;
}

void __stdcall SetSessionSettingsBombFragments(RuntimeSessionStartSettingsView *settings, int value)
{
    settings->BombFragmentsValue(value);
}

void RuntimeSessionStartSettingsView::ScoreValue(int value)
{
    score = value;
}

void __stdcall SetSessionSettingsScore(RuntimeSessionStartSettingsView *settings, int value)
{
    settings->ScoreValue(value);
}

void RuntimeSessionStartSettingsView::Value9cValue(int value)
{
    value9c = value;
}

void __stdcall SetSessionSettingsValue9c(RuntimeSessionStartSettingsView *settings, int value)
{
    settings->Value9cValue(value);
}

void RuntimeSessionStartSettingsView::ContinueCountValue(int value)
{
    continueCount = value;
}

void __stdcall SetSessionSettingsContinueCount(RuntimeSessionStartSettingsView *settings, int value)
{
    settings->ContinueCountValue(value);
}

void __stdcall ClearSessionSettingsTransition(RuntimeSessionStartSettingsView *settings)
{
    settings->transition7c = 0;
    settings->transition80 = 0;
}
