#include "SoundQueue.hpp"
#include <string.h>

// Complete 52A0h manager beyond the observed queue prefix.
struct SoundManagerStartupFieldsView
{
    unsigned char unknown0000[0x527c];
    HANDLE thread;
    unsigned int unknown5280;
    DWORD threadId;
    unsigned int unknown5288;
    HWND window;
    unsigned char unknown5290[0x10];
};
typedef char SoundManagerStartupLayout[(sizeof(SoundManagerStartupFieldsView) == 0x52a0 &&
    offsetof(SoundManagerStartupFieldsView, window) == 0x528c) ? 1 : -1];

// Manager thread procedure at 004530E0 (outside the provisional inventory).
DWORD WINAPI SoundManagerThread(void *manager);

int __stdcall StartSoundManager(HWND window)
{
    SoundManagerStartupFieldsView *fields =
        reinterpret_cast<SoundManagerStartupFieldsView *>(&g_SoundManagerQueue);
    memset(fields, 0, sizeof(*fields));
    fields->window = window;
    fields->thread = CreateThread(NULL, 0, SoundManagerThread, &g_SoundManagerQueue, 0,
        &fields->threadId);
    return 0;
}
