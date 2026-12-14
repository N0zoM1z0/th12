#include "SoundTestMenuIndependentLifetime.hpp"

SoundTestMenuView *__stdcall DeleteSoundTestMenu(SoundTestMenuView *menu)
{
    menu->~SoundTestMenuView();
    ::operator delete(menu);
    return menu;
}

void __stdcall ReleaseSoundTestMenu(SoundTestMenuView *menu)
{
    delete menu;
}
