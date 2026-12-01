#include "SoundQueue.hpp"
#include "MusicStream.hpp"
#include "MainRuntime.hpp"
#include <string.h>

void __stdcall ClosePreparedMusic(SoundManagerQueueView *);
extern const GUID g_PreparedMusicStreamAlgorithm;

int __stdcall InitializeFileMusicStream(SoundManagerQueueView *manager)
{
    strcpy(manager->archiveFilename, g_MusicArchiveFilename);
    if (!manager->enabled)
        return -1;
    if (!reinterpret_cast<SoundDeviceOwnerView *>(manager)->device)
        return -1;
    ClosePreparedMusic(manager);
    SoundTrackRecord *record = manager->records;
    unsigned int blockAlign = record->blockAlign;
    unsigned int notificationBytes = record->samplesPerSecond * blockAlign * 4U / 16U;
    manager->musicEvent = CreateEventA(0, FALSE, FALSE, 0);
    manager->thread = CreateThread(0, 0, MusicStreamingThread,
        *reinterpret_cast<void **>(reinterpret_cast<unsigned char *>(&g_MainRuntime) + 0x58),
        0, &manager->threadId);
    notificationBytes -= notificationBytes % blockAlign;
    HRESULT result = reinterpret_cast<SoundDeviceOwnerView *>(manager->enabled)->CreateFileMusicStream(&manager->musicController,
        g_PreparedMusicStreamAlgorithm, notificationBytes, manager->musicEvent, record);
    return result < 0 ? -1 : 0;
}
