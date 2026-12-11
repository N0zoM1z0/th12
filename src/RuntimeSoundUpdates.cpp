#include "RuntimeSceneStartup.hpp"
#include "SoundQueue.hpp"
#include "MainRuntimeShutdown.hpp"
#include "ResourceFile.hpp"
#include "ErrorLog.hpp"

extern const char *const g_SoundEffectFilenames[];
extern const char g_SoundEffectFailedFormat[];

void __cdecl LoadRuntimeSoundEffectResources()
{
    unsigned char **data = reinterpret_cast<unsigned char **>(reinterpret_cast<unsigned char *>(&g_SoundManagerQueue) + 0x1f28);
    for (int i = 0; i < 49; ++i)
    {
        if (g_RuntimeShutdownPhase == 2) return;
        data[i] = LoadResourceFile(g_SoundEffectFilenames[i], 0, 0);
        if (!data[i])
        {
            AppendLog(&g_RuntimeLog.buffer, g_SoundEffectFailedFormat, g_SoundEffectFilenames[i]);
            return;
        }
    }
    while (!g_RuntimeShutdownPhase) Sleep(1);
}

void __cdecl UpdateRuntimeMusicFade()
{
    MusicControllerView *controller = g_SoundManagerQueue.musicController;
    if (!controller) return;
    if (controller->fadeEnabled == 1)
    {
        --controller->fadeRemaining;
        if (controller->fadeRemaining <= 0)
        {
            controller->fadeEnabled = 0;
            controller->buffers[0]->Stop();
        }
        else SetMusicBufferVolume(controller, controller->fadeRemaining * 5000 / controller->fadeInitial - 5000);
        controller = g_SoundManagerQueue.musicController;
    }
    if (controller->fadeEnabled == 2)
    {
        --controller->fadeRemaining;
        if (controller->fadeRemaining <= 0) controller->fadeEnabled = 0;
        else SetMusicBufferVolume(controller, controller->fadeRemaining * -5000 / controller->fadeInitial);
        controller = g_SoundManagerQueue.musicController;
    }
    if (controller->fadeEnabled == 4)
    {
        --controller->fadeRemaining;
        if (controller->fadeRemaining <= 0) controller->fadeEnabled = 0;
        else SetMusicBufferVolume(controller, controller->fadeRemaining * 1000 / controller->fadeInitial - 1000);
        controller = g_SoundManagerQueue.musicController;
    }
    if (controller->fadeEnabled == 3)
    {
        --controller->fadeRemaining;
        if (controller->fadeRemaining <= 0) controller->fadeEnabled = 0;
        else SetMusicBufferVolume(controller, controller->fadeRemaining * -1000 / controller->fadeInitial);
    }
}
