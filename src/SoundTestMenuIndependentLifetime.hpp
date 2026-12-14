#pragma once
#include "SoundTestMenuLifetime.hpp"

// Independent deleting entries, with distinct null and return contracts.
SoundTestMenuView *__stdcall DeleteSoundTestMenu(SoundTestMenuView *menu);
void __stdcall ReleaseSoundTestMenu(SoundTestMenuView *menu);
