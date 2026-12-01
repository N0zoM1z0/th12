#include "SoundQueue.hpp"

namespace
{
// Tail of the existing 52A0h manager, beyond the public queue projection.
struct SoundManagerStopFields
{
    unsigned char unknown000[0x527c];
    HANDLE thread, auxiliaryThread;
    DWORD threadId;
    int stopRequested;
    HWND window;
    int finished;
    unsigned char unknown5294[0xc];
};
typedef char SoundManagerStopLayout[(
    offsetof(SoundManagerStopFields, thread) == 0x527c &&
    offsetof(SoundManagerStopFields, auxiliaryThread) == 0x5280 &&
    offsetof(SoundManagerStopFields, stopRequested) == 0x5288 &&
    sizeof(SoundManagerStopFields) == 0x52a0) ? 1 : -1];
}

int __cdecl StopSoundManager()
{
    SoundManagerStopFields &fields =
        *reinterpret_cast<SoundManagerStopFields *>(&g_SoundManagerQueue);
    if (fields.thread)
    {
        if (!fields.stopRequested)
            fields.stopRequested = 1;
        while (WaitForSingleObject(fields.thread, 100) == WAIT_TIMEOUT)
            Sleep(1);
        while (WaitForSingleObject(fields.auxiliaryThread, 100) == WAIT_TIMEOUT)
            Sleep(1);
        CloseHandle(fields.thread);
        CloseHandle(fields.auxiliaryThread);
        fields.thread = 0;
        fields.auxiliaryThread = 0;
    }
    return 0;
}
