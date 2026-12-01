#include "SoundManagerThread.hpp"
#include "SoundQueue.hpp"

int __stdcall SetupSoundManager(SoundManagerQueueView *, HWND);

namespace
{
struct SoundManagerThreadFields
{
    unsigned char unknown000[0x5288];
    int stopRequested;
    HWND window;
    int finished;
};
typedef char SoundManagerThreadLayout[(
    offsetof(SoundManagerThreadFields, stopRequested) == 0x5288 &&
    offsetof(SoundManagerThreadFields, window) == 0x528c &&
    offsetof(SoundManagerThreadFields, finished) == 0x5290) ? 1 : -1];
}

void WINAPI SoundManagerThread()
{
    SoundManagerThreadFields &fields =
        *reinterpret_cast<SoundManagerThreadFields *>(&g_SoundManagerQueue);
    SetupSoundManager(&g_SoundManagerQueue, fields.window);
    while (!fields.stopRequested)
        Sleep(1);
    fields.finished = 1;
}
