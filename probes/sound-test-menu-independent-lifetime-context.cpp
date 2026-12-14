#include "SoundTestMenuIndependentLifetime.hpp"

// Independent lifetime caller; retain both real destruction paths.
extern "C" SoundTestMenuView *__stdcall SoundTestMenuIndependentLifetimeProbe(
    int operation, SoundTestMenuView *menu)
{
    if (operation)
        return DeleteSoundTestMenu(menu);
    ReleaseSoundTestMenu(menu);
    return 0;
}
