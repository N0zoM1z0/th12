#pragma once
#include "RuntimeSessionStart.hpp"

// Independent operations on the established session settings projection.
void __stdcall SetSessionSettingsAdjustment(RuntimeSessionStartSettingsView *settings, int value);
void __stdcall ClampSessionSettingsPowerMinimum(RuntimeSessionStartSettingsView *settings);
void __stdcall SetSessionSettingsLives(RuntimeSessionStartSettingsView *settings, int value);
void __stdcall SetSessionSettingsLifeFragments(RuntimeSessionStartSettingsView *settings, int value);
void __stdcall SetSessionSettingsScaledValue38(RuntimeSessionStartSettingsView *settings, float value);
void __stdcall SetSessionSettingsBombFragments(RuntimeSessionStartSettingsView *settings, int value);
void __stdcall SetSessionSettingsScore(RuntimeSessionStartSettingsView *settings, int value);
void __stdcall SetSessionSettingsValue9c(RuntimeSessionStartSettingsView *settings, int value);
void __stdcall SetSessionSettingsContinueCount(RuntimeSessionStartSettingsView *settings, int value);
void __stdcall ClearSessionSettingsTransition(RuntimeSessionStartSettingsView *settings);

typedef char SessionSettingsControlsLayout[(
    offsetof(RuntimeSessionStartSettingsView,power)==8 &&
    offsetof(RuntimeSessionStartSettingsView,score)==4 &&
    offsetof(RuntimeSessionStartSettingsView,adjustment)==0x8c &&
    offsetof(RuntimeSessionStartSettingsView,step)==0x94 &&
    offsetof(RuntimeSessionStartSettingsView,lives)==0x58 &&
    offsetof(RuntimeSessionStartSettingsView,lifeFragments)==0x5c &&
    offsetof(RuntimeSessionStartSettingsView,bombFragments)==0x64 &&
    offsetof(RuntimeSessionStartSettingsView,continueCount)==0x84 &&
    offsetof(RuntimeSessionStartSettingsView,value9c)==0x9c &&
    offsetof(RuntimeSessionStartSettingsView,transition80)==0x80)?1:-1];
