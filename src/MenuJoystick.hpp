#pragma once
#include "MenuSelection.hpp"
#include "StageScript.hpp"
#include "JoystickInput.hpp"
#include "AnimationVmId.hpp"

struct MenuJoystickView
{
    unsigned char unknown000[0x14];
    void *file;
    unsigned char unknown018[4];
    int page, previousPage, state;
    MenuSelectionView selection;
    unsigned char unknown100[0x1b4];
    StageTimerView time;
    unsigned char unknown2c8[8];
    unsigned int rootVmId;
    unsigned char unknown2d4[0x5a68 - 0x2d4];
    short joystickBindings[5];
};
typedef char JoystickMenuLayout[(offsetof(MenuJoystickView, state) == 0x24 &&
    offsetof(MenuJoystickView, selection) == 0x28 &&
    offsetof(MenuJoystickView, time) == 0x2b4 &&
    offsetof(MenuJoystickView, rootVmId) == 0x2d0 &&
    offsetof(MenuJoystickView, joystickBindings) == 0x5a68) ? 1 : -1];
void __stdcall SetConfigurationMenuPage(MenuJoystickView *, int page);
void __stdcall SetConfigurationMenuState(MenuJoystickView *, int state);
void __stdcall AssignMenuJoystickButton(MenuJoystickView *, int selection, int button);
int __stdcall UpdateMenuJoystickPage(MenuJoystickView *);

// Actual external call boundaries. Display/factory/sound bodies are still open.
void __stdcall ApplyMenuJoystickBindings(MenuJoystickView *);
void __stdcall HighlightMenuJoystickSelection(MenuJoystickView *);
void __stdcall QueueMenuSound(int sound);
