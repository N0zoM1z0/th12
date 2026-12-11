#include "RuntimeSceneStartup.hpp"
#include "SoundQueue.hpp"
#include "ResourceFile.hpp"
#include "ErrorLog.hpp"
extern "C" int __stdcall RuntimeSoundUpdatesProbe(int operation, const char *name, unsigned int *size,
    int fromDisk, MusicControllerView *controller, LogBufferView *log)
{
    switch (operation)
    {
    case 0: LoadRuntimeSoundEffectResources(); return 0;
    case 1: UpdateRuntimeMusicFade(); return 0;
    case 2: return reinterpret_cast<int>(LoadResourceFile(name, size, fromDisk));
    case 3: SetMusicBufferVolume(controller, fromDisk); return 0;
    default: AppendLog(log, name, fromDisk); return 0;
    }
}
