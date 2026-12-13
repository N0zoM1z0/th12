#include "SoundTestMenu.hpp"

int __fastcall SoundTestUpdateCallback(void *context)
{
    return UpdateSoundTestMenu(static_cast<SoundTestMenuView *>(context));
}

int __fastcall SoundTestDrawCallback(void *context)
{
    return DrawSoundTestMenu(static_cast<SoundTestMenuView *>(context));
}
